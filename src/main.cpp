#include <userver/clients/dns/component.hpp>
#include <userver/components/minimal_server_component_list.hpp>
#include <userver/server/handlers/ping.hpp>
#include <userver/storages/postgres/component.hpp>
#include <userver/testsuite/testsuite_support.hpp>
#include <userver/utils/daemon_run.hpp>

#include "components/fitness_component.hpp"
#include "handlers/api_handlers.hpp"

int main(int argc, char* argv[]) {
  auto component_list = userver::components::MinimalServerComponentList()
                            .Append<userver::server::handlers::Ping>()
                            .Append<userver::components::TestsuiteSupport>()
                            .Append<userver::clients::dns::Component>()
                            .Append<userver::components::Postgres>("postgres-db")
                            .Append<fitness::components::FitnessComponent>()
                            .Append<fitness::handlers::AuthRegisterHandler>("handler-auth-register")
                            .Append<fitness::handlers::AuthLoginHandler>("handler-auth-login")
                            .Append<fitness::handlers::UserCreateHandler>("handler-user-create")
                            .Append<fitness::handlers::UserByLoginHandler>("handler-user-by-login")
                            .Append<fitness::handlers::UserSearchHandler>("handler-user-search")
                            .Append<fitness::handlers::ExerciseCreateHandler>("handler-exercise-create")
                            .Append<fitness::handlers::ExerciseListHandler>("handler-exercise-list")
                            .Append<fitness::handlers::WorkoutCreateHandler>("handler-workout-create")
                            .Append<fitness::handlers::WorkoutAddExerciseHandler>("handler-workout-add-exercise")
                            .Append<fitness::handlers::UserWorkoutsHandler>("handler-user-workouts")
                            .Append<fitness::handlers::UserWorkoutStatsHandler>("handler-user-workout-stats");

  return userver::utils::DaemonMain(argc, argv, component_list);
}
