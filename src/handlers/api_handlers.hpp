#pragma once

#include <string>

#include <userver/components/component_context.hpp>
#include <userver/server/handlers/http_handler_base.hpp>

#include "components/fitness_component.hpp"

namespace fitness::handlers {

class FitnessHandlerBase : public userver::server::handlers::HttpHandlerBase {
 public:
  FitnessHandlerBase(const userver::components::ComponentConfig& config,
                     const userver::components::ComponentContext& context);

 protected:
  int RequireUserId(const userver::server::http::HttpRequest& request) const;

  components::FitnessComponent& app_;
};

#define DECLARE_FITNESS_HANDLER(name) \
class name final : public FitnessHandlerBase { \
 public: \
  static constexpr std::string_view kName = #name; \
  name(const userver::components::ComponentConfig& config, \
       const userver::components::ComponentContext& context) \
      : FitnessHandlerBase(config, context) {} \
  std::string HandleRequestThrow(const userver::server::http::HttpRequest& request, \
                                 userver::server::request::RequestContext& context) const override; \
}

DECLARE_FITNESS_HANDLER(AuthRegisterHandler);
DECLARE_FITNESS_HANDLER(AuthLoginHandler);
DECLARE_FITNESS_HANDLER(UserCreateHandler);
DECLARE_FITNESS_HANDLER(UserByLoginHandler);
DECLARE_FITNESS_HANDLER(UserSearchHandler);
DECLARE_FITNESS_HANDLER(ExerciseCreateHandler);
DECLARE_FITNESS_HANDLER(ExerciseListHandler);
DECLARE_FITNESS_HANDLER(WorkoutCreateHandler);
DECLARE_FITNESS_HANDLER(WorkoutAddExerciseHandler);
DECLARE_FITNESS_HANDLER(UserWorkoutsHandler);
DECLARE_FITNESS_HANDLER(UserWorkoutStatsHandler);

#undef DECLARE_FITNESS_HANDLER

}  // namespace fitness::handlers

