#pragma once

#include <userver/storages/postgres/cluster.hpp>

#include "repositories/fitness_repository.hpp"

namespace fitness::repositories {

class PostgresFitnessRepository final : public IFitnessRepository {
 public:
  explicit PostgresFitnessRepository(userver::storages::postgres::ClusterPtr cluster);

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
  models::Workout LoadWorkoutWithExercises(int workout_id) const;
  static models::User RowToUser(const userver::storages::postgres::Row& row);
  static models::Exercise RowToExercise(const userver::storages::postgres::Row& row);
  static models::Workout RowToWorkout(const userver::storages::postgres::Row& row);
  static models::WorkoutExercise RowToWorkoutExercise(const userver::storages::postgres::Row& row);

  userver::storages::postgres::ClusterPtr cluster_;
};

}  // namespace fitness::repositories

