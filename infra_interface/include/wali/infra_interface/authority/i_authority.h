#ifndef WALI_INFRAINTERFACE_AUTHORITY_IAUTHORITY_H_
#define WALI_INFRAINTERFACE_AUTHORITY_IAUTHORITY_H_

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>
#include "wali/infra_interface/authority/config.h"
#include "wali/infra_interface/authority/dto.h"
#include "wali/infra_interface/authority/result.h"

namespace wali {
namespace infra {
namespace authority {

// 统一入口：接口层（实现层在 authority_impl）
class IAuthority {
 public:
  virtual ~IAuthority() = default;

  // ---- lifecycle ----
  virtual Status Initialize(const AuthorityConfig& cfg) = 0;
  virtual void Shutdown() noexcept = 0;
  virtual bool IsInitialized() const noexcept = 0;

  // ---- auth ----
  virtual Status Login(std::string_view username,
                       std::string_view password) = 0;
  virtual void Logout() noexcept = 0;
  virtual bool IsLoggedIn() const noexcept = 0;
  virtual std::optional<SessionInfo> CurrentSession() const = 0;

  // ---- user CRUD ----
  virtual StatusOr<User> CreateUser(const CreateUserReq& req) = 0;
  virtual StatusOr<User> GetUser(UserId id) = 0;
  virtual StatusOr<User> GetUserByName(std::string_view username) = 0;
  virtual Status UpdateUser(const UpdateUserReq& req) = 0;
  virtual Status DeleteUser(UserId id) = 0;
  virtual StatusOr<std::vector<User>> ListUsers() = 0;

  // ---- role CRUD ----
  virtual StatusOr<Role> CreateRole(const CreateRoleReq& req) = 0;
  virtual StatusOr<Role> GetRole(RoleId id) = 0;
  virtual StatusOr<Role> GetRoleByName(std::string_view name) = 0;
  virtual Status UpdateRole(const UpdateRoleReq& req) = 0;
  virtual Status DeleteRole(RoleId id) = 0;
  virtual StatusOr<std::vector<Role>> ListRoles() = 0;

  // ---- permission CRUD ----
  virtual StatusOr<Permission> CreatePermission(
      const CreatePermissionReq& req) = 0;
  virtual StatusOr<Permission> GetPermission(PermissionId id) = 0;
  virtual StatusOr<Permission> GetPermissionByKey(std::string_view key) = 0;
  virtual Status UpdatePermission(const UpdatePermissionReq& req) = 0;
  virtual Status DeletePermission(PermissionId id) = 0;
  virtual StatusOr<std::vector<Permission>> ListPermissions() = 0;

  // ---- user-role bindings ----
  virtual Status AssignRoleToUser(UserId user_id, RoleId role_id) = 0;
  virtual Status RevokeRoleFromUser(UserId user_id, RoleId role_id) = 0;
  virtual StatusOr<std::vector<Role>> ListRolesForUser(UserId user_id) = 0;

  // ---- role-permission bindings ----
  virtual Status GrantPermissionToRole(RoleId role_id,
                                       PermissionId perm_id) = 0;
  virtual Status RevokePermissionFromRole(RoleId role_id,
                                          PermissionId perm_id) = 0;
  virtual StatusOr<std::vector<Permission>> ListPermissionsForRole(
      RoleId role_id) = 0;

  // ---- permission check ----
  virtual StatusOr<bool> HasPermission(std::string_view perm_key) = 0;
};

}  // namespace authority
}  // namespace infra
}  // namespace wali

#endif  // WALI_INFRAINTERFACE_AUTHORITY_IAUTHORITY_H_  