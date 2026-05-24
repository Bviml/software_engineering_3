#pragma once

#include <memory>

#include <userver/components/component_base.hpp>
#include <userver/yaml_config/schema.hpp>

#include "auth/session_service.hpp"
#include "cache/noop_cache.hpp"
#include "events/noop_event_publisher.hpp"
#include "repositories/fitness_repository.hpp"
#include "services/fitness_service.hpp"

namespace fitness::components {

class FitnessComponent final : public userver::components::ComponentBase {
 public:
  static constexpr std::string_view kName = "fitness-component";
  static userver::yaml_config::Schema GetStaticConfigSchema();

  FitnessComponent(const userver::components::ComponentConfig& config,
                   const userver::components::ComponentContext& context);

  auth::SessionService& Auth();
  services::FitnessService& Service();
  cache::NoopCache& Cache();
  events::NoopEventPublisher& Events();

 private:
  std::unique_ptr<repositories::IFitnessRepository> repository_;
  auth::SessionService auth_;
  services::FitnessService service_;
  cache::NoopCache cache_;
  events::NoopEventPublisher events_;
};

}  // namespace fitness::components
