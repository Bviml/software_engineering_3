#include "utils/http.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

#include <userver/formats/json/value_builder.hpp>

namespace fitness::utils {
namespace http = userver::server::http;
namespace json = userver::formats::json;

ApiError::ApiError(http::HttpStatus status, std::string code, std::string message)
    : std::runtime_error(std::move(message)), status_(status), code_(std::move(code)) {}

http::HttpStatus ApiError::Status() const { return status_; }
const std::string& ApiError::Code() const { return code_; }

json::Value ParseJsonBody(const http::HttpRequest& request) {
  try {
    return json::FromString(std::string{request.RequestBody()});
  } catch (const std::exception& ex) {
    throw ApiError(http::HttpStatus::kBadRequest, "invalid_json", ex.what());
  }
}

std::string ErrorResponse(const http::HttpRequest& request,
                          http::HttpStatus status,
                          const std::string& code,
                          const std::string& message) {
  request.SetResponseStatus(status);
  json::ValueBuilder builder;
  builder["code"] = code;
  builder["message"] = message;
  return json::ToString(builder.ExtractValue());
}

std::string HandleException(const http::HttpRequest& request, const std::exception& ex) {
  if (const auto* api_error = dynamic_cast<const ApiError*>(&ex)) {
    return ErrorResponse(request, api_error->Status(), api_error->Code(), api_error->what());
  }
  return ErrorResponse(request, http::HttpStatus::kInternalServerError, "internal_error", ex.what());
}

std::string RequiredString(const json::Value& value, const std::string& field) {
  try {
    auto result = value[field].As<std::string>();
    if (result.empty()) {
      throw ApiError(http::HttpStatus::kBadRequest, "validation_error", field + " must not be empty");
    }
    return result;
  } catch (const ApiError&) {
    throw;
  } catch (const std::exception&) {
    throw ApiError(http::HttpStatus::kBadRequest, "validation_error", field + " is required");
  }
}

std::string OptionalString(const json::Value& value, const std::string& field, std::string fallback) {
  try {
    return value[field].As<std::string>();
  } catch (const std::exception&) {
    return fallback;
  }
}

int OptionalInt(const json::Value& value, const std::string& field, int fallback) {
  try {
    return value[field].As<int>();
  } catch (const std::exception&) {
    return fallback;
  }
}

double OptionalDouble(const json::Value& value, const std::string& field, double fallback) {
  try {
    return value[field].As<double>();
  } catch (const std::exception&) {
    return fallback;
  }
}

int PositiveIntPath(const http::HttpRequest& request, const std::string& name) {
  try {
    auto value = std::stoi(std::string{request.GetPathArg(name)});
    if (value <= 0) throw std::invalid_argument("non-positive id");
    return value;
  } catch (const std::exception&) {
    throw ApiError(http::HttpStatus::kBadRequest, "validation_error", name + " must be a positive integer");
  }
}

std::string TodayIsoDateTime() {
  const auto now = std::chrono::system_clock::now();
  const std::time_t time = std::chrono::system_clock::to_time_t(now);
  std::ostringstream out;
  out << std::put_time(std::gmtime(&time), "%FT%TZ");
  return out.str();
}

}  // namespace fitness::utils

