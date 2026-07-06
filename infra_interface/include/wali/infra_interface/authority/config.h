#ifndef WALI_INFRAINTERFACE_AUTHORITY_CONFIG_H_
#define WALI_INFRAINTERFACE_AUTHORITY_CONFIG_H_

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "wali/infra_interface/authority/dto.h"

namespace wali {
namespace infra {
namespace authority {

struct BootstrapAdmin final {
  bool enable{true};
  std::string username{"dev"};
  std::string password{"dev@123456"};
  std::string display_name{"Developer"};
  bool is_builtin{true};
};

struct AuthorityConfig final {
  std::optional<std::string> db_path;
  bool create_if_missing{true};
  bool enable_wal{true};
  int busy_timeout_ms{2000};
  bool auto_migrate{true};
  BootstrapAdmin bootstrap_admin{};
};

// 登录上下文（当前阶段只保留最小信息）
struct SessionInfo final {
  UserId user_id{0};
  std::string username;
};

}  // namespace authority
}  // namespace infra
}  // namespace wali

#endif  // WALI_INFRAINTERFACE_AUTHORITY_CONFIG_H_