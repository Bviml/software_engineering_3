#pragma once

#include <string>

#include <userver/formats/json.hpp>

namespace fitness::events {

class NoopEventPublisher final {
 public:
  void Publish(const std::string&, const userver::formats::json::Value&) const {}
};

}  // namespace fitness::events

