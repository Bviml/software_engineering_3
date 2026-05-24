#include "dto/json.hpp"

#include <userver/formats/common/type.hpp>
#include <userver/formats/json/value_builder.hpp>

namespace fitness::dto {
namespace json = userver::formats::json;

json::Value ToJson(const models::User& user) {
  json::ValueBuilder builder;
  builder["id"] = user.id;
  builder["login"] = user.login;
  builder["first_name"] = user.first_name;
  builder["last_name"] = user.last_name;
  builder["email"] = user.email;
  builder["created_at"] = user.created_at;
  builder["updated_at"] = user.updated_at;
  return builder.ExtractValue();
}

json::Value ToJson(const models::Exercise& exercise) {
  json::ValueBuilder builder;
  builder["id"] = exercise.id;
  builder["name"] = exercise.name;
  builder["muscle_group"] = exercise.muscle_group;
  builder["calories_per_hour"] = exercise.calories_per_hour;
  builder["created_at"] = exercise.created_at;
  builder["updated_at"] = exercise.updated_at;
  return builder.ExtractValue();
}

json::Value ToJson(const models::WorkoutExercise& exercise) {
  json::ValueBuilder builder;
  builder["exercise_id"] = exercise.exercise_id;
  builder["exercise_name"] = exercise.exercise_name;
  builder["duration_minutes"] = exercise.duration_minutes;
  builder["sets"] = exercise.sets;
  builder["reps"] = exercise.reps;
  builder["weight_kg"] = exercise.weight_kg;
  builder["distance_km"] = exercise.distance_km;
  builder["calories"] = exercise.calories;
  return builder.ExtractValue();
}

json::Value ToJson(const models::Workout& workout) {
  json::ValueBuilder builder;
  builder["id"] = workout.id;
  builder["user_id"] = workout.user_id;
  builder["title"] = workout.title;
  builder["started_at"] = workout.started_at;
  builder["notes"] = workout.notes;
  json::ValueBuilder exercises(userver::formats::common::Type::kArray);
  for (const auto& item : workout.exercises) {
    exercises.PushBack(ToJson(item));
  }
  builder["exercises"] = exercises.ExtractValue();
  builder["created_at"] = workout.created_at;
  builder["updated_at"] = workout.updated_at;
  return builder.ExtractValue();
}

json::Value ToJson(const models::WorkoutStats& stats) {
  json::ValueBuilder builder;
  builder["user_id"] = stats.user_id;
  builder["date_from"] = stats.date_from;
  builder["date_to"] = stats.date_to;
  builder["workouts_count"] = stats.workouts_count;
  builder["exercises_count"] = stats.exercises_count;
  builder["total_duration_minutes"] = stats.total_duration_minutes;
  builder["total_sets"] = stats.total_sets;
  builder["total_reps"] = stats.total_reps;
  builder["total_weight_kg"] = stats.total_weight_kg;
  builder["total_distance_km"] = stats.total_distance_km;
  builder["total_calories"] = stats.total_calories;
  return builder.ExtractValue();
}

json::Value ToJson(const std::vector<models::User>& users) {
  json::ValueBuilder builder(userver::formats::common::Type::kArray);
  for (const auto& item : users) builder.PushBack(ToJson(item));
  return builder.ExtractValue();
}

json::Value ToJson(const std::vector<models::Exercise>& exercises) {
  json::ValueBuilder builder(userver::formats::common::Type::kArray);
  for (const auto& item : exercises) builder.PushBack(ToJson(item));
  return builder.ExtractValue();
}

json::Value ToJson(const std::vector<models::Workout>& workouts) {
  json::ValueBuilder builder(userver::formats::common::Type::kArray);
  for (const auto& item : workouts) builder.PushBack(ToJson(item));
  return builder.ExtractValue();
}

}  // namespace fitness::dto

