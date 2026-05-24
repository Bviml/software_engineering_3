#pragma once

#include <optional>
#include <stdexcept>
#include <string>

#include <userver/formats/json.hpp>
#include <userver/server/http/http_request.hpp>
#include <userver/server/http/http_status.hpp>

namespace fitness::utils {

class ApiError final : public std::runtime_error {
 public:
  ApiError(userver::server::http::HttpStatus status, std::string code, std::string message);

  userver::server::http::HttpStatus Status() const;
  const std::string& Code() const;

 private:
  userver::server::http::HttpStatus status_;
  std::string code_;
};

userver::formats::json::Value ParseJsonBody(const userver::server::http::HttpRequest& request);
std::string ErrorResponse(const userver::server::http::HttpRequest& request,
                          userver::server::http::HttpStatus status,
                          const std::string& code,
                          const std::string& message);
std::string HandleException(const userver::server::http::HttpRequest& request, const std::exception& ex);

std::string RequiredString(const userver::formats::json::Value& json, const std::string& field);
std::string OptionalString(const userver::formats::json::Value& json, const std::string& field,
                           std::string fallback = {});
int OptionalInt(const userver::formats::json::Value& json, const std::string& field, int fallback = 0);
double OptionalDouble(const userver::formats::json::Value& json, const std::string& field, double fallback = 0.0);
int PositiveIntPath(const userver::server::http::HttpRequest& request, const std::string& name);
std::string TodayIsoDateTime();

}  // namespace fitness::utils

