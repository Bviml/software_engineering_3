#include "services/fitness_service.hpp"

#include <userver/server/http/http_status.hpp>

#include "utils/http.hpp"

namespace fitness::services {
namespace http = userver::server::http;

FitnessService::FitnessService(repositories::IFitnessRepository& repository) : repository_(repository) {}

models::User FitnessService::CreateUser(std::string login, std::string first_name, std::string last_name,
                                        std::string email, std::string password_hash) {
  return repository_.CreateUser(std::move(login), std::move(first_name), std::move(last_name),
                                std::move(email), std::move(password_hash));
}

models::User FitnessService::FindUserByLogin(const std::string& login) const {
  auto user = repository_.FindUserByLogin(login);
  if (!user) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "user_not_found", "user not found");
  }
  return *user;
}

std::vector<models::User> FitnessService::SearchUsers(const std::string& first_name_mask,
                                                      const std::string& last_name_mask) const {
  return repository_.SearchUsers(first_name_mask, last_name_mask);
}

models::Exercise FitnessService::CreateExercise(std::string name, std::string muscle_group,
                                                int calories_per_hour) {
  return repository_.CreateExercise(std::move(name), std::move(muscle_group), calories_per_hour);
}

std::vector<models::Exercise> FitnessService::ListExercises() const { return repository_.ListExercises(); }

models::Workout FitnessService::CreateWorkout(int auth_user_id, int user_id, std::string title,
                                              std::string started_at, std::string notes) {
  EnsureSameUser(auth_user_id, user_id);
  return repository_.CreateWorkout(user_id, std::move(title), std::move(started_at), std::move(notes));
}

models::Workout FitnessService::AddExerciseToWorkout(int auth_user_id, int workout_id, int exercise_id,
                                                     int duration_minutes, int sets, int reps,
                                                     double weight_kg, double distance_km) {
  auto workout = repository_.FindWorkoutById(workout_id);
  if (!workout) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "workout_not_found", "workout not found");
  }
  EnsureSameUser(auth_user_id, workout->user_id);
  return repository_.AddExerciseToWorkout(workout_id, exercise_id, duration_minutes, sets, reps,
                                          weight_kg, distance_km);
}

std::vector<models::Workout> FitnessService::GetWorkoutHistory(int auth_user_id, int user_id) const {
  EnsureSameUser(auth_user_id, user_id);
  return repository_.GetWorkoutHistory(user_id);
}

models::WorkoutStats FitnessService::GetWorkoutStats(int auth_user_id, int user_id,
                                                     const std::string& date_from,
                                                     const std::string& date_to) const {
  EnsureSameUser(auth_user_id, user_id);
  if (date_from.empty() || date_to.empty() || date_from > date_to) {
    throw utils::ApiError(http::HttpStatus::kBadRequest, "validation_error",
                          "date_from and date_to must be valid YYYY-MM-DD range");
  }
  return repository_.GetWorkoutStats(user_id, date_from, date_to);
}

void FitnessService::EnsureSameUser(int auth_user_id, int target_user_id) const {
  if (auth_user_id != target_user_id) {
    throw utils::ApiError(http::HttpStatus::kUnauthorized, "invalid_token_subject",
                          "token does not belong to requested user");
  }
}

}  // namespace fitness::services

