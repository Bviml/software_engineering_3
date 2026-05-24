#pragma once

#include <vector>

#include <userver/formats/json.hpp>

#include "models/models.hpp"

namespace fitness::dto {

userver::formats::json::Value ToJson(const models::User& user);
userver::formats::json::Value ToJson(const models::Exercise& exercise);
userver::formats::json::Value ToJson(const models::WorkoutExercise& exercise);
userver::formats::json::Value ToJson(const models::Workout& workout);
userver::formats::json::Value ToJson(const models::WorkoutStats& stats);
userver::formats::json::Value ToJson(const std::vector<models::User>& users);
userver::formats::json::Value ToJson(const std::vector<models::Exercise>& exercises);
userver::formats::json::Value ToJson(const std::vector<models::Workout>& workouts);

}  // namespace fitness::dto

