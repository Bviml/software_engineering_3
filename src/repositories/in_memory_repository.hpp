#pragma once

#include <mutex>
#include <unordered_map>

#include "repositories/fitness_repository.hpp"

namespace fitness::repositories {

class InMemoryFitnessRepository final : public IFitnessRepository {
 public:
  models::User CreateUser(std::string login, std::string first_name, std::string last_name,
                          std::string email, std::string password_hash) override;
  std::optional<models::User> FindUserById(int user_id) const override;
  std::optional<models::User> FindUserByLogin(const std::string& login) const override;
  std::vector<models::User> SearchUsers(const std::string& first_name_mask,
                                        const std::string& last_name_mask) const override;

  models::Exercise CreateExercise(std::string name, std::string muscle_group,
                                  int calories_per_hour) override;
  std::optional<models::Exercise> FindExerciseById(int exercise_id) const override;
  std::vector<models::Exercise> ListExercises() const override;

  models::Workout CreateWorkout(int user_id, std::string title, std::string started_at,
                                std::string notes) override;
  std::optional<models::Workout> FindWorkoutById(int workout_id) const override;
  models::Workout AddExerciseToWorkout(int workout_id, int exercise_id, int duration_minutes,
                                       int sets, int reps, double weight_kg,
                                       double distance_km) override;
  std::vector<models::Workout> GetWorkoutHistory(int user_id) const override;
  models::WorkoutStats GetWorkoutStats(int user_id, const std::string& date_from,
                                       const std::string& date_to) const override;

 private:
  mutable std::mutex mutex_;
  int next_user_id_{1};
  int next_exercise_id_{1};
  int next_workout_id_{1};
  std::unordered_map<int, models::User> users_;
  std::unordered_map<std::string, int> login_index_;
  std::unordered_map<int, models::Exercise> exercises_;
  std::unordered_map<int, models::Workout> workouts_;
};

}  // namespace fitness::repositories

