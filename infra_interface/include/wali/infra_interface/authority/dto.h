#ifndef WALI_INFRAINTERFACE_AUTHORITY_DTO_H_
#define WALI_INFRAINTERFACE_AUTHORITY_DTO_H_

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace wali {
namespace infra {
namespace authority {

using UserId = std::int64_t;
using RoleId = std::int64_t;
using PermissionId = std::int64_t;

enum class UserState : std::uint8_t {
  Enabled = 0,
  Disabled = 1,
  Locked = 2,
};

struct User final {
  UserId id{0};
  std::string username;      // unique
  std::string display_name;  // optional
  UserState state{UserState::Enabled};
  std::int64_t created_at{0};  // timestamp
  std::int64_t updated_at{0};  // timestamp
};

struct Role final {
  RoleId id{0};
  std::string name;  // unique
  std::string description;
  std::int64_t created_at{0};  // timestamp
  std::int64_t updated_at{0};  // timestamp
};

struct Permission final {
  PermissionId id{0};
  std::string key;  // unique, e.g. "ui.button.start", "recipe.edit"
  std::string description;
  std::int64_t created_at{0};  // timestamp
  std::int64_t updated_at{0};  // timestamp
};

// ---------- Requests ----------
struct CreateUserReq final {
  std::string username;
  std::string display_name;
  std::string password;  // 下一步确认：明文仅用于传入，存储采用 hash+salt
  bool is_builtin{false};
  UserState state{UserState::Enabled};
};

struct UpdateUserReq final {
  UserId id{0};
  std::optional<std::string> display_name;
  std::optional<UserState> state;
  // 下一步确认：是否允许改密码 / 是否要求旧密码校验
  std::optional<std::string> new_password;
};

struct CreateRoleReq final {
  std::string name;
  std::string description;
};

struct UpdateRoleReq final {
  RoleId id{0};
  std::optional<std::string> name;
  std::optional<std::string> description;
};

struct CreatePermissionReq final {
  std::string key;
  std::string description;
};

struct UpdatePermissionReq final {
  PermissionId id{0};
  std::optional<std::string> key;
  std::optional<std::string> description;
};

}  // namespace authority
}  // namespace infra
}  // namespace wali

#endif  // WALI_INFRAINTERFACE_AUTHORITY_DTO_H_