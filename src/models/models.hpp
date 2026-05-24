#pragma once

#include <string>
#include <vector>

namespace fitness::models {

struct User {
  int id{};
  std::string login;
  std::string first_name;
  std::string last_name;
  std::string email;
  std::string password_hash;
  std::string created_at;
  std::string updated_at;
};

struct Exercise {
  int id{};
  std::string name;
  std::string muscle_group;
  int calories_per_hour{};
  std::string created_at;
  std::string updated_at;
};

struct WorkoutExercise {
  int exercise_id{};
  std::string exercise_name;
  int duration_minutes{};
  int sets{};
  int reps{};
  double weight_kg{};
  double distance_km{};
  int calories{};
};

struct Workout {
  int id{};
  int user_id{};
  std::string title;
  std::string started_at;
  std::string notes;
  std::vector<WorkoutExercise> exercises;
  std::string created_at;
  std::string updated_at;
};

struct WorkoutStats {
  int user_id{};
  std::string date_from;
  std::string date_to;
  int workouts_count{};
  int exercises_count{};
  int total_duration_minutes{};
  int total_sets{};
  int total_reps{};
  double total_weight_kg{};
  double total_distance_km{};
  int total_calories{};
};

}  // namespace fitness::models

