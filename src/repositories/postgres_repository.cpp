#include "repositories/postgres_repository.hpp"

#include <userver/server/http/http_status.hpp>
#include <userver/storages/postgres/cluster.hpp>
#include <userver/storages/postgres/exceptions.hpp>
#include <userver/storages/postgres/result_set.hpp>

#include "utils/http.hpp"

namespace fitness::repositories {
namespace pg = userver::storages::postgres;
namespace http = userver::server::http;

PostgresFitnessRepository::PostgresFitnessRepository(pg::ClusterPtr cluster) : cluster_(std::move(cluster)) {}

models::User PostgresFitnessRepository::RowToUser(const pg::Row& row) {
  return {row["id"].As<int>(),
          row["login"].As<std::string>(),
          row["first_name"].As<std::string>(),
          row["last_name"].As<std::string>(),
          row["email"].As<std::string>(),
          row["password_hash"].As<std::string>(),
          row["created_at"].As<std::string>(),
          row["updated_at"].As<std::string>()};
}

models::Exercise PostgresFitnessRepository::RowToExercise(const pg::Row& row) {
  return {row["id"].As<int>(),
          row["name"].As<std::string>(),
          row["muscle_group"].As<std::string>(),
          row["calories_per_hour"].As<int>(),
          row["created_at"].As<std::string>(),
          row["updated_at"].As<std::string>()};
}

models::Workout PostgresFitnessRepository::RowToWorkout(const pg::Row& row) {
  return {row["id"].As<int>(),
          row["user_id"].As<int>(),
          row["title"].As<std::string>(),
          row["started_at"].As<std::string>(),
          row["notes"].As<std::string>(),
          {},
          row["created_at"].As<std::string>(),
          row["updated_at"].As<std::string>()};
}

models::WorkoutExercise PostgresFitnessRepository::RowToWorkoutExercise(const pg::Row& row) {
  return {row["exercise_id"].As<int>(),
          row["exercise_name"].As<std::string>(),
          row["duration_minutes"].As<int>(),
          row["sets"].As<int>(),
          row["reps"].As<int>(),
          row["weight_kg"].As<double>(),
          row["distance_km"].As<double>(),
          row["calories"].As<int>()};
}

models::User PostgresFitnessRepository::CreateUser(std::string login, std::string first_name,
                                                   std::string last_name, std::string email,
                                                   std::string password_hash) {
  try {
    const auto result = cluster_->Execute(pg::ClusterHostType::kMaster,
        "INSERT INTO users(login, first_name, last_name, email, password_hash) "
        "VALUES($1, $2, $3, $4, $5) "
        "RETURNING id, login, first_name, last_name, email, password_hash, "
        "created_at::text, updated_at::text",
        login, first_name, last_name, email, password_hash);
    return RowToUser(result[0]);
  } catch (const pg::UniqueViolation&) {
    throw utils::ApiError(http::HttpStatus::kConflict, "login_already_exists", "login already exists");
  }
}

std::optional<models::User> PostgresFitnessRepository::FindUserById(int user_id) const {
  const auto result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT id, login, first_name, last_name, email, password_hash, created_at::text, updated_at::text "
      "FROM users WHERE id = $1",
      user_id);
  if (result.IsEmpty()) return std::nullopt;
  return RowToUser(result[0]);
}

std::optional<models::User> PostgresFitnessRepository::FindUserByLogin(const std::string& login) const {
  const auto result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT id, login, first_name, last_name, email, password_hash, created_at::text, updated_at::text "
      "FROM users WHERE login = $1",
      login);
  if (result.IsEmpty()) return std::nullopt;
  return RowToUser(result[0]);
}

std::vector<models::User> PostgresFitnessRepository::SearchUsers(const std::string& first_name_mask,
                                                                 const std::string& last_name_mask) const {
  const auto result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT id, login, first_name, last_name, email, password_hash, created_at::text, updated_at::text "
      "FROM users "
      "WHERE first_name ILIKE '%' || $1 || '%' AND last_name ILIKE '%' || $2 || '%' "
      "ORDER BY id",
      first_name_mask, last_name_mask);
  std::vector<models::User> users;
  for (const auto& row : result) users.push_back(RowToUser(row));
  return users;
}

models::Exercise PostgresFitnessRepository::CreateExercise(std::string name, std::string muscle_group,
                                                           int calories_per_hour) {
  const auto result = cluster_->Execute(pg::ClusterHostType::kMaster,
      "INSERT INTO exercises(name, muscle_group, calories_per_hour) VALUES($1, $2, $3) "
      "RETURNING id, name, muscle_group, calories_per_hour, created_at::text, updated_at::text",
      name, muscle_group, calories_per_hour);
  return RowToExercise(result[0]);
}

std::optional<models::Exercise> PostgresFitnessRepository::FindExerciseById(int exercise_id) const {
  const auto result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT id, name, muscle_group, calories_per_hour, created_at::text, updated_at::text "
      "FROM exercises WHERE id = $1",
      exercise_id);
  if (result.IsEmpty()) return std::nullopt;
  return RowToExercise(result[0]);
}

std::vector<models::Exercise> PostgresFitnessRepository::ListExercises() const {
  const auto result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT id, name, muscle_group, calories_per_hour, created_at::text, updated_at::text "
      "FROM exercises ORDER BY id");
  std::vector<models::Exercise> exercises;
  for (const auto& row : result) exercises.push_back(RowToExercise(row));
  return exercises;
}

models::Workout PostgresFitnessRepository::CreateWorkout(int user_id, std::string title,
                                                         std::string started_at, std::string notes) {
  const auto result = cluster_->Execute(pg::ClusterHostType::kMaster,
      "INSERT INTO workouts(user_id, title, started_at, notes) VALUES($1, $2, $3::timestamptz, $4) "
      "RETURNING id, user_id, title, started_at::text, notes, created_at::text, updated_at::text",
      user_id, title, started_at, notes);
  return RowToWorkout(result[0]);
}

std::optional<models::Workout> PostgresFitnessRepository::FindWorkoutById(int workout_id) const {
  const auto result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT id, user_id, title, started_at::text, notes, created_at::text, updated_at::text "
      "FROM workouts WHERE id = $1",
      workout_id);
  if (result.IsEmpty()) return std::nullopt;
  return LoadWorkoutWithExercises(workout_id);
}

models::Workout PostgresFitnessRepository::AddExerciseToWorkout(int workout_id, int exercise_id,
                                                               int duration_minutes, int sets, int reps,
                                                               double weight_kg, double distance_km) {
  const auto exercise = FindExerciseById(exercise_id);
  if (!exercise) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "exercise_not_found", "exercise not found");
  }
  const auto calories = static_cast<int>(exercise->calories_per_hour * duration_minutes / 60.0);
  cluster_->Execute(pg::ClusterHostType::kMaster,
      "INSERT INTO workout_exercises(workout_id, exercise_id, exercise_name, duration_minutes, sets, reps, "
      "weight_kg, distance_km, calories) VALUES($1, $2, $3, $4, $5, $6, $7, $8, $9)",
      workout_id, exercise_id, exercise->name, duration_minutes, sets, reps, weight_kg, distance_km, calories);
  cluster_->Execute(pg::ClusterHostType::kMaster, "UPDATE workouts SET updated_at = now() WHERE id = $1", workout_id);
  return LoadWorkoutWithExercises(workout_id);
}

std::vector<models::Workout> PostgresFitnessRepository::GetWorkoutHistory(int user_id) const {
  if (!FindUserById(user_id)) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "user_not_found", "user not found");
  }
  const auto result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT id FROM workouts WHERE user_id = $1 ORDER BY started_at", user_id);
  std::vector<models::Workout> workouts;
  for (const auto& row : result) workouts.push_back(LoadWorkoutWithExercises(row["id"].As<int>()));
  return workouts;
}

models::WorkoutStats PostgresFitnessRepository::GetWorkoutStats(int user_id, const std::string& date_from,
                                                                const std::string& date_to) const {
  if (!FindUserById(user_id)) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "user_not_found", "user not found");
  }
  const auto result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT COUNT(DISTINCT w.id)::int AS workouts_count, "
      "COUNT(we.id)::int AS exercises_count, "
      "COALESCE(SUM(we.duration_minutes),0)::int AS total_duration_minutes, "
      "COALESCE(SUM(we.sets),0)::int AS total_sets, "
      "COALESCE(SUM(we.reps),0)::int AS total_reps, "
      "COALESCE(SUM(we.weight_kg),0)::double precision AS total_weight_kg, "
      "COALESCE(SUM(we.distance_km),0)::double precision AS total_distance_km, "
      "COALESCE(SUM(we.calories),0)::int AS total_calories "
      "FROM workouts w LEFT JOIN workout_exercises we ON we.workout_id = w.id "
      "WHERE w.user_id = $1 AND w.started_at::date BETWEEN $2::date AND $3::date",
      user_id, date_from, date_to);
  models::WorkoutStats stats;
  stats.user_id = user_id;
  stats.date_from = date_from;
  stats.date_to = date_to;
  if (!result.IsEmpty()) {
    stats.workouts_count = result[0]["workouts_count"].As<int>();
    stats.exercises_count = result[0]["exercises_count"].As<int>();
    stats.total_duration_minutes = result[0]["total_duration_minutes"].As<int>();
    stats.total_sets = result[0]["total_sets"].As<int>();
    stats.total_reps = result[0]["total_reps"].As<int>();
    stats.total_weight_kg = result[0]["total_weight_kg"].As<double>();
    stats.total_distance_km = result[0]["total_distance_km"].As<double>();
    stats.total_calories = result[0]["total_calories"].As<int>();
  }
  return stats;
}

models::Workout PostgresFitnessRepository::LoadWorkoutWithExercises(int workout_id) const {
  const auto workout_result = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT id, user_id, title, started_at::text, notes, created_at::text, updated_at::text "
      "FROM workouts WHERE id = $1",
      workout_id);
  if (workout_result.IsEmpty()) {
    throw utils::ApiError(http::HttpStatus::kNotFound, "workout_not_found", "workout not found");
  }
  auto workout = RowToWorkout(workout_result[0]);
  const auto exercises = cluster_->Execute(pg::ClusterHostType::kSlave,
      "SELECT exercise_id, exercise_name, duration_minutes, sets, reps, weight_kg::double precision, "
      "distance_km::double precision, calories FROM workout_exercises "
      "WHERE workout_id = $1 ORDER BY id",
      workout_id);
  for (const auto& row : exercises) workout.exercises.push_back(RowToWorkoutExercise(row));
  return workout;
}

}  // namespace fitness::repositories
