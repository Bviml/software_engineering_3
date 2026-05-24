#pragma once

#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

#include "models/models.hpp"
#include "repositories/fitness_repository.hpp"

namespace fitness::auth {

struct AuthResult {
  std::string token;
  models::User user;
};

class SessionService final {
 public:
  explicit SessionService(repositories::IFitnessRepository& repository);

  AuthResult Register(std::string login, std::string first_name, std::string last_name,
                      std::string email, std::string password);
  AuthResult Login(const std::string& login, const std::string& password);
  std::optional<int> ValidateToken(const std::string& token) const;

 private:
  std::string HashPassword(const std::string& password) const;
  std::string IssueToken(int user_id);

  repositories::IFitnessRepository& repository_;
  mutable std::mutex mutex_;
  std::unordered_map<std::string, int> sessions_;
};

}  // namespace fitness::auth

