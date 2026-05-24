#pragma once

#include <string>
#include <vector>

#include "models/models.hpp"
#include "repositories/fitness_repository.hpp"

namespace fitness::services {

class FitnessService final {
 public:
  explicit FitnessService(repositories::IFitnessRepository& repository);

  models::User CreateUser(std::string login, std::string first_name, std::string last_name,
                          std::string email, std::string password_hash);
  models::User FindUserByLogin(const std::string& login) const;
  std::vector<models::User> SearchUsers(const std::string& first_name_mask,
                                        const std::string& last_name_mask) const;
  models::Exercise CreateExercise(std::string name, std::string muscle_group, int calories_per_hour);
  std::vector<models::Exercise> ListExercises() const;
  models::Workout CreateWorkout(int auth_user_id, int user_id, std::string title,
                                std::string started_at, std::string notes);
  models::Workout AddExerciseToWorkout(int auth_user_id, int workout_id, int exercise_id,
                                       int duration_minutes, int sets, int reps,
                                       double weight_kg, double distance_km);
  std::vector<models::Workout> GetWorkoutHistory(int auth_user_id, int user_id) const;
  models::WorkoutStats GetWorkoutStats(int auth_user_id, int user_id, const std::string& date_from,
                                       const std::string& date_to) const;

 private:
  void EnsureSameUser(int auth_user_id, int target_user_id) const;

  repositories::IFitnessRepository& repository_;
};

}  // namespace fitness::services

