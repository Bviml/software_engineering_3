#pragma once

#include <optional>
#include <string>
#include <vector>

#include "models/models.hpp"

namespace fitness::repositories {

class IFitnessRepository {
 public:
  virtual ~IFitnessRepository() = default;

  virtual models::User CreateUser(std::string login, std::string first_name, std::string last_name,
                                  std::string email, std::string password_hash) = 0;
  virtual std::optional<models::User> FindUserById(int user_id) const = 0;
  virtual std::optional<models::User> FindUserByLogin(const std::string& login) const = 0;
  virtual std::vector<models::User> SearchUsers(const std::string& first_name_mask,
                                                const std::string& last_name_mask) const = 0;

  virtual models::Exercise CreateExercise(std::string name, std::string muscle_group,
                                          int calories_per_hour) = 0;
  virtual std::optional<models::Exercise> FindExerciseById(int exercise_id) const = 0;
  virtual std::vector<models::Exercise> ListExercises() const = 0;

  virtual models::Workout CreateWorkout(int user_id, std::string title, std::string started_at,
                                        std::string notes) = 0;
  virtual std::optional<models::Workout> FindWorkoutById(int workout_id) const = 0;
  virtual models::Workout AddExerciseToWorkout(int workout_id, int exercise_id, int duration_minutes,
                                               int sets, int reps, double weight_kg,
                                               double distance_km) = 0;
  virtual std::vector<models::Workout> GetWorkoutHistory(int user_id) const = 0;
  virtual models::WorkoutStats GetWorkoutStats(int user_id, const std::string& date_from,
                                               const std::string& date_to) const = 0;
};

}  // namespace fitness::repositories

