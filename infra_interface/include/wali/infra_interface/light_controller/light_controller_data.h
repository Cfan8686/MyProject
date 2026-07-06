#ifndef WALI_INFRAINTERFACE_LIGHTCONTROLLERDATA_H_
#define WALI_INFRAINTERFACE_LIGHTCONTROLLERDATA_H_

namespace wali {
namespace infra {
namespace light_controller {

enum class LightControllerVendor {
  kMock = 0,
  kJQ_DV120_6TNS_22024RM_1,
  kJQ_D72_4T_220_24,
};

enum class LightErrorCode {
  kSuccess = 0,
  kOutOfChannel,
  kCommunicationError,
  kVectorLengthMismatch,
};
}  // namespace light_controller
}  // namespace infra
}  // namespace wali

#endif  // !WALI_INFRAINTERFACE_LIGHTCONTROLLERDATA_H_
