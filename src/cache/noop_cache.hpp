#pragma once

#include <optional>
#include <string>

namespace fitness::cache {

class NoopCache final {
 public:
  std::optional<std::string> Get(const std::string&) const { return std::nullopt; }
  void Set(const std::string&, const std::string&, int) {}
  void Delete(const std::string&) {}
};

}  // namespace fitness::cache

