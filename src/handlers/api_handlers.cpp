#include "handlers/api_handlers.hpp"

#include <userver/formats/json/value_builder.hpp>
#include <userver/server/http/http_status.hpp>

#include "dto/json.hpp"
#include "utils/http.hpp"

namespace fitness::handlers {
namespace http = userver::server::http;
namespace json = userver::formats::json;

namespace {

std::string JsonToString(const json::Value& value) { return json::ToString(value); }

json::Value AuthResponse(const auth::AuthResult& result) {
  json::ValueBuilder builder;
  builder["token"] = result.token;
  builder["token_type"] = "Bearer";
  builder["user"] = dto::ToJson(result.user);
  return builder.ExtractValue();
}

std::string BearerToken(const http::HttpRequest& request) {
  auto header = std::string{request.GetHeader("Authorization")};
  const std::string prefix = "Bearer ";
  if (header.rfind(prefix, 0) != 0 || header.size() <= prefix.size()) {
    throw utils::ApiError(http::HttpStatus::kUnauthorized, "missing_token",
                          "Authorization: Bearer <token> header is required");
  }
  return header.substr(prefix.size());
}

}  // namespace

FitnessHandlerBase::FitnessHandlerBase(const userver::components::ComponentConfig& config,
                                       const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context),
      app_(context.FindComponent<components::FitnessComponent>()) {}

int FitnessHandlerBase::RequireUserId(const http::HttpRequest& request) const {
  const auto token = BearerToken(request);
  const auto user_id = app_.Auth().ValidateToken(token);
  if (!user_id) {
    throw utils::ApiError(http::HttpStatus::kUnauthorized, "invalid_token", "token is invalid");
  }
  return *user_id;
}

std::string AuthRegisterHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                    userver::server::request::RequestContext&) const {
  try {
    const auto body = utils::ParseJsonBody(request);
    auto result = app_.Auth().Register(utils::RequiredString(body, "login"),
                                       utils::RequiredString(body, "first_name"),
                                       utils::RequiredString(body, "last_name"),
                                       utils::OptionalString(body, "email"),
                                       utils::RequiredString(body, "password"));
    request.SetResponseStatus(http::HttpStatus::kCreated);
    return JsonToString(AuthResponse(result));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string AuthLoginHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                 userver::server::request::RequestContext&) const {
  try {
    const auto body = utils::ParseJsonBody(request);
    return JsonToString(AuthResponse(app_.Auth().Login(utils::RequiredString(body, "login"),
                                                   utils::RequiredString(body, "password"))));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string UserCreateHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                  userver::server::request::RequestContext&) const {
  try {
    const auto body = utils::ParseJsonBody(request);
    const auto password = utils::OptionalString(body, "password", "change-me");
    auto result = app_.Auth().Register(utils::RequiredString(body, "login"),
                                       utils::RequiredString(body, "first_name"),
                                       utils::RequiredString(body, "last_name"),
                                       utils::OptionalString(body, "email"),
                                       password);
    request.SetResponseStatus(http::HttpStatus::kCreated);
    return JsonToString(dto::ToJson(result.user));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string UserByLoginHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                   userver::server::request::RequestContext&) const {
  try {
    return JsonToString(dto::ToJson(app_.Service().FindUserByLogin(std::string{request.GetPathArg("login")})));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string UserSearchHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                  userver::server::request::RequestContext&) const {
  try {
    return JsonToString(dto::ToJson(app_.Service().SearchUsers(std::string{request.GetArg("first_name")},
                                                           std::string{request.GetArg("last_name")})));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string ExerciseCreateHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                      userver::server::request::RequestContext&) const {
  try {
    const auto body = utils::ParseJsonBody(request);
    auto exercise = app_.Service().CreateExercise(utils::RequiredString(body, "name"),
                                                  utils::OptionalString(body, "muscle_group"),
                                                  utils::OptionalInt(body, "calories_per_hour"));
    request.SetResponseStatus(http::HttpStatus::kCreated);
    return JsonToString(dto::ToJson(exercise));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string ExerciseListHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                    userver::server::request::RequestContext&) const {
  try {
    return JsonToString(dto::ToJson(app_.Service().ListExercises()));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string WorkoutCreateHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                     userver::server::request::RequestContext&) const {
  try {
    const auto auth_user_id = RequireUserId(request);
    const auto body = utils::ParseJsonBody(request);
    const auto user_id = utils::OptionalInt(body, "user_id");
    if (user_id <= 0) {
      throw utils::ApiError(http::HttpStatus::kBadRequest, "validation_error", "user_id must be positive");
    }
    auto workout = app_.Service().CreateWorkout(auth_user_id, user_id,
                                                utils::RequiredString(body, "title"),
                                                utils::RequiredString(body, "started_at"),
                                                utils::OptionalString(body, "notes"));
    request.SetResponseStatus(http::HttpStatus::kCreated);
    return JsonToString(dto::ToJson(workout));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string WorkoutAddExerciseHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                          userver::server::request::RequestContext&) const {
  try {
    const auto auth_user_id = RequireUserId(request);
    const auto workout_id = utils::PositiveIntPath(request, "workout_id");
    const auto body = utils::ParseJsonBody(request);
    const auto exercise_id = utils::OptionalInt(body, "exercise_id");
    if (exercise_id <= 0) {
      throw utils::ApiError(http::HttpStatus::kBadRequest, "validation_error", "exercise_id must be positive");
    }
    auto workout = app_.Service().AddExerciseToWorkout(auth_user_id, workout_id,
                                                       exercise_id,
                                                       utils::OptionalInt(body, "duration_minutes"),
                                                       utils::OptionalInt(body, "sets"),
                                                       utils::OptionalInt(body, "reps"),
                                                       utils::OptionalDouble(body, "weight_kg"),
                                                       utils::OptionalDouble(body, "distance_km"));
    return JsonToString(dto::ToJson(workout));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string UserWorkoutsHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                    userver::server::request::RequestContext&) const {
  try {
    const auto auth_user_id = RequireUserId(request);
    const auto user_id = utils::PositiveIntPath(request, "user_id");
    return JsonToString(dto::ToJson(app_.Service().GetWorkoutHistory(auth_user_id, user_id)));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

std::string UserWorkoutStatsHandler::HandleRequestThrow(const http::HttpRequest& request,
                                                        userver::server::request::RequestContext&) const {
  try {
    const auto auth_user_id = RequireUserId(request);
    const auto user_id = utils::PositiveIntPath(request, "user_id");
    return JsonToString(dto::ToJson(app_.Service().GetWorkoutStats(auth_user_id, user_id,
                                                              std::string{request.GetArg("date_from")},
                                                              std::string{request.GetArg("date_to")})));
  } catch (const std::exception& ex) {
    return utils::HandleException(request, ex);
  }
}

}  // namespace fitness::handlers
