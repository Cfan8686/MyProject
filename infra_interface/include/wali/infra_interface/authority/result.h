#ifndef WALI_INFRAINTERFACE_AUTHORITY_RESULT_H_
#define WALI_INFRAINTERFACE_AUTHORITY_RESULT_H_
#include <string>
#include <utility>
#include <variant>

namespace wali {
namespace infra {
namespace authority {
// ---------------------------
// Error codes
// ---------------------------
enum class ErrorCode : int {
  Ok = 0,

  // Common
  InvalidArg,
  NotFound,
  AlreadyExists,
  NotInitialized,
  NotLoggedIn,
  Forbidden,

  // Auth
  LoginFailed,
  UserDisabled,
  UserLocked,

  // Storage / Internal
  DbError,
  IoError,
  InternalError,

  // Placeholder for skeleton stage
  NotImplemented,
};

// ---------------------------
// Status / StatusOr<T>
// ---------------------------
struct Status final {
  ErrorCode code{ErrorCode::Ok};
  std::string message;

  constexpr bool ok() const noexcept { return code == ErrorCode::Ok; }

  static Status Ok() { return {}; }
  static Status Error(ErrorCode c, std::string msg = {}) {
    return Status{c, std::move(msg)};
  }
};

template <class T>
class StatusOr final {
 public:
  StatusOr(Status s) : v_(std::move(s)) {}
  StatusOr(T value) : v_(std::move(value)) {}

  bool ok() const noexcept { return std::holds_alternative<T>(v_); }
  const Status& status() const {
    if (ok()) return ok_status_;
    return std::get<Status>(v_);
  }

  T& value() & { return std::get<T>(v_); }
  const T& value() const& { return std::get<T>(v_); }
  T&& value() && { return std::move(std::get<T>(v_)); }

 private:
  static inline const Status ok_status_{Status::Ok()};
  std::variant<Status, T> v_;
};

}  // namespace authority
}  // namespace infra
}  // namespace wali
#endif  // WALI_INFRAINTERFACE_AUTHORITY_RESULT_H_