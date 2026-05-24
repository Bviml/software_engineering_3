#include "repositories/in_memory_repository.hpp"

#include <algorithm>
#include <cctype>

#include <userver/server/http/http_status.hpp>

#include "utils/http.hpp"

namespace fitness::repositories {
namespace http = userver::server::http;

namespace {

std::string Lower(std::string value) {
  std::transform(value.begin(), value.end(), value.begin(),
                 [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
  return value;
}

bool ContainsMask(const std::string& value, const std::string& mask) {
  if (mask.empty()) return true;
  return Lower(value).find(Lower(mask)) != std::string::npos;
}

std::string DatePart(const std::string& iso) {
  return iso.size() >= 10 ? iso.substr(0, 10) : iso;
}

}  // namespace

models::User InMemoryFitnessRepository::CreateUser(std::string login, std::string first_name,
                                                   std::string last_name, std::string email,
                                                   std::string password_hash) {
  std::lock_guard lock(mutex_);
  if (login_index_.count(login)) {
    throw utils::ApiError(http::HttpStatus::kConflict, "login_already_exists", "login already exists");
  }
  const auto now = utils::TodayIsoDateTime();
  models::User user{next_user_id_++, std::move(login), std::move(first_name), std::move(last_name),
                    std::move(email), std::move(password_hash), now, now};
  login_index_[user.login] = user.id;
  users_[user.id] = user;
  return user;
}

std::optional<models::User> InMemoryFitnessRepository::FindUserById(int user_id) const {
  std::lock_guard lock(mutex_);
  const auto it = users_.find(user_id);
  if (it == users_.end()) return std::nullopt;
  return it->second;
}

std::optional<models::User> InMemoryFitnessRepository::FindUserByLogin(const std::string& login) const {
  std::lock_guard lock(mutex_);
  const auto index = login_index_.find(login);
  if (index == login_index_.end()) return std::nullopt;
  return users_.at(index->second);
}

std::vector<models::User> InMemoryFitnessRepository::SearchUsers(const std::string& first_name_mask,
                                                                 const std::string& last_name_mask) const {
  std::lock_guard lock(mutex_);
  std::vector<models::User> result;
  for (const auto& [_, user] : users_) {
    if (ContainsMask(user.first_name, first_name_mask) && ContainsMask(user.last_name, last_name_mask)) {
      result.push_back(user);
    }
  }
  std::sort(result.begin(), result.end(), [](const auto& left, const auto& right) {
    return left.id < right.id;
  });
  return result;
}

models::Exercise InMemoryFitnessRepository::CreateExercise(std::string name, std::string muscle_group,
                                                           int calories_per_hour) {
  if (calories_per_hour <= 0) {
    throw utils::ApiError(http::HttpStatus::kBadRequest, "validation_error",
                          "calories_per_hour must be positive");
  }
  std::lock_guard lock(mutex_);
  const auto now = utils::TodayIsoDateTime();
  models::Exercise exercise{next_exercise_id_++, std::move(name), std::move(muscle_group),
                            calories_per_hour, now, now};
  exercises_[exercise.id] = exercise;
  return exercise;
}

std::optional<models::Exercise> InMemoryFitnessRepository::FindExerciseById(int exercise_id) const {
  std::lock_guard lock(mutex_);
  const auto it = exercises_.find(exercise_id);
  if (it == exercises_.end()) return std::nullopt;
  return it->second;
}

std::vector<models::Exercise> InMemoryFitnessRepository::ListExercises() const {
  std::lock_guard lock(mutex_);
  std::vector<models::Exercise> result;
  for (const auto& [_, exercise] : exercises_) result.push_back(exercise);
  std::sort(result.begin(), result.end(), [](const auto& left, const auto& right) {
    return left.id < right.id;
  });
  return result;
}

models::Workout InMemoryFitnessRepository::CreateWorkout(int user_id, std::string title,
                                                         std::string started_at, std::string notes) {
  std::lock_guard lock(mutex_);
  if (!users_.count(user_id)) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "user_not_found", "user not found");
  }
  const auto now = utils::TodayIsoDateTime();
  models::Workout workout{next_workout_id_++, user_id, std::move(title), std::move(started_at),
                          std::move(notes), {}, now, now};
  workouts_[workout.id] = workout;
  return workout;
}

std::optional<models::Workout> InMemoryFitnessRepository::FindWorkoutById(int workout_id) const {
  std::lock_guard lock(mutex_);
  const auto it = workouts_.find(workout_id);
  if (it == workouts_.end()) return std::nullopt;
  return it->second;
}

models::Workout InMemoryFitnessRepository::AddExerciseToWorkout(int workout_id, int exercise_id,
                                                               int duration_minutes, int sets, int reps,
                                                               double weight_kg, double distance_km) {
  if (duration_minutes <= 0 || sets < 0 || reps < 0 || weight_kg < 0 || distance_km < 0) {
    throw utils::ApiError(http::HttpStatus::kBadRequest, "validation_error",
                          "duration must be positive and metrics must be non-negative");
  }
  std::lock_guard lock(mutex_);
  auto workout_it = workouts_.find(workout_id);
  if (workout_it == workouts_.end()) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "workout_not_found", "workout not found");
  }
  const auto exercise_it = exercises_.find(exercise_id);
  if (exercise_it == exercises_.end()) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "exercise_not_found", "exercise not found");
  }
  const auto calories = static_cast<int>(exercise_it->second.calories_per_hour * duration_minutes / 60.0);
  workout_it->second.exercises.push_back({exercise_id, exercise_it->second.name, duration_minutes,
                                          sets, reps, weight_kg, distance_km, calories});
  workout_it->second.updated_at = utils::TodayIsoDateTime();
  return workout_it->second;
}

std::vector<models::Workout> InMemoryFitnessRepository::GetWorkoutHistory(int user_id) const {
  std::lock_guard lock(mutex_);
  if (!users_.count(user_id)) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "user_not_found", "user not found");
  }
  std::vector<models::Workout> result;
  for (const auto& [_, workout] : workouts_) {
    if (workout.user_id == user_id) result.push_back(workout);
  }
  std::sort(result.begin(), result.end(), [](const auto& left, const auto& right) {
    return left.started_at < right.started_at;
  });
  return result;
}

models::WorkoutStats InMemoryFitnessRepository::GetWorkoutStats(int user_id, const std::string& date_from,
                                                                const std::string& date_to) const {
  std::lock_guard lock(mutex_);
  if (!users_.count(user_id)) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "user_not_found", "user not found");
  }
  models::WorkoutStats stats;
  stats.user_id = user_id;
  stats.date_from = date_from;
  stats.date_to = date_to;
  for (const auto& [_, workout] : workouts_) {
    const auto date = DatePart(workout.started_at);
    if (workout.user_id != user_id || date < date_from || date > date_to) continue;
    ++stats.workouts_count;
    for (const auto& item : workout.exercises) {
      ++stats.exercises_count;
      stats.total_duration_minutes += item.duration_minutes;
      stats.total_sets += item.sets;
      stats.total_reps += item.reps;
      stats.total_weight_kg += item.weight_kg;
      stats.total_distance_km += item.distance_km;
      stats.total_calories += item.calories;
    }
  }
  return stats;
}

}  // namespace fitness::repositories

