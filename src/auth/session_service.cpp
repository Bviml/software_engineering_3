#include "auth/session_service.hpp"

#include <functional>
#include <random>
#include <sstream>

#include <userver/server/http/http_status.hpp>

#include "utils/http.hpp"

namespace fitness::auth {
namespace http = userver::server::http;

SessionService::SessionService(repositories::IFitnessRepository& repository) : repository_(repository) {}

AuthResult SessionService::Register(std::string login, std::string first_name, std::string last_name,
                                    std::string email, std::string password) {
  auto user = repository_.CreateUser(std::move(login), std::move(first_name), std::move(last_name),
                                     std::move(email), HashPassword(password));
  auto token = IssueToken(user.id);
  return {std::move(token), std::move(user)};
}

AuthResult SessionService::Login(const std::string& login, const std::string& password) {
  auto user = repository_.FindUserByLogin(login);
  if (!user || user->password_hash != HashPassword(password)) {
    throw utils::ApiError(http::HttpStatus::kUnauthorized, "invalid_credentials",
                          "login or password is invalid");
  }
  auto token = IssueToken(user->id);
  return {std::move(token), *user};
}

std::optional<int> SessionService::ValidateToken(const std::string& token) const {
  std::lock_guard lock(mutex_);
  const auto it = sessions_.find(token);
  if (it == sessions_.end()) return std::nullopt;
  return it->second;
}

std::string SessionService::HashPassword(const std::string& password) const {
  return std::to_string(std::hash<std::string>{}("lab2-salt:" + password));
}

std::string SessionService::IssueToken(int user_id) {
  static thread_local std::mt19937_64 random{std::random_device{}()};
  std::ostringstream token;
  token << "lab-token-" << user_id << '-' << std::hex << random();
  std::lock_guard lock(mutex_);
  sessions_[token.str()] = user_id;
  return token.str();
}

}  // namespace fitness::auth

