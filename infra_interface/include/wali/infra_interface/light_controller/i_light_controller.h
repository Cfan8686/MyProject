#ifndef WALI_INFRAINTERFACE_ILIGHTCONTROLLER_H_
#define WALI_INFRAINTERFACE_ILIGHTCONTROLLER_H_

#include <string>
#include <vector>

#include "light_controller_data.h"

class IModbus;
namespace wali {
namespace infra {
namespace light_controller {
class ILightController {
 public:
  virtual ~ILightController() = default;
  virtual LightErrorCode Open(const std::string& port) = 0;
  virtual LightErrorCode Close() = 0;
  virtual LightErrorCode SetLightValue(int nChannel, int nValue) = 0;
  virtual LightErrorCode ReadLightValue(int nChannel, int& nValue) = 0;
};
}  // namespace light_controller
}  // namespace infra
}  // namespace wali

#endif  // !WALI_INFRAINTERFACE_ILIGHTCONTROLLER_H_
