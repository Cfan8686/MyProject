#ifndef WALI_INFRAINTERFACE_CAMERA_ICAMERA_H_
#define WALI_INFRAINTERFACE_CAMERA_ICAMERA_H_

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace wali {
namespace infra {
namespace camera {

/***********************************************************
 * 数据结构定义 (Data Structures)
 * 这些是纯数据对象 (POD)，不包含业务逻辑，仅用于接口传参
 ***********************************************************/
enum class CameraVendor {
  kHikrobot = 0,  // 海康
  kHuaray = 1,    // 华睿
  kMock = 100     // Mock
};

/**
 * @brief 图像帧
 */
struct ImageFrame {
  std::vector<std::uint8_t> data;  // 图像数据，按行连续存储
  int width = 0;                   // 图像宽度（像素）
  int height = 0;                  // 图像高度（像素）
  int pixel_format = -1;           // 像素格式
};

/**
 * @brief 异常回调结构体
 */
struct CameraExceptionInfo {
  enum class ExceptionType : std::uint32_t {
    kUnknown = 0,  // 未知异常
    kConnected,    // 连接成功
    kDisconnected  // 连接中断
  };
  ExceptionType type{ExceptionType::kUnknown};
  int vendor_code = 0;         // 厂商原始事件码/错误码
  std::string vendor_message;  // 厂商描述/你拼的可读信息
};

/***********************************************************
 * 纯虚接口类 (Pure Interface)
 * 不包含任何成员变量，不包含任何非虚函数
 ***********************************************************/
class ICamera {
 public:
  virtual ~ICamera() = default;

  /**
   * @brief 打开相机
   * @param 相机的唯一标识符（例如序列号或设备ID）
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int Open(const std::string& id) = 0;

  /**
   * @brief 关闭相机
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int Close() = 0;

  /**
   * @brief 获取相机连接状态
   * @return 设备处于连接状态，返回true；没连接或失去连接，返回false
   */
  virtual bool IsDeviceConnected() = 0;

  /**
   * @brief 开始取流
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int StartGrabbing() = 0;

  /**
   * @brief 停止取流
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int StopGrabbing() = 0;

  /**
   * @brief 设置触发模式
   * @param true 为打开触发模式  false 为关闭触发模式
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int SetTriggerMode(bool open) = 0;

  /**
   * @brief 设置为软触发
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int SetSoftware() = 0;

  /**
   * @brief 抓取一帧图像
   * @param frame 输出参数，抓取到的图像帧
   * @param timeoutMs 超时时间，单位毫秒
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int GrabFrame(ImageFrame& frame, int timeoutMs) = 0;

  /**
   * @brief 执行一次软触发
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int ExecuteSoftware() = 0;

  /**
   * @brief 获取曝光时间
   * @param mTime 返回设备曝光时间值(毫秒)
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int GetExposureTime(double& mTime) = 0;

  /**
   * @brief 设置曝光时间
   * @param mTime 曝光时间值(毫秒)
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int SetExposureTime(double mTime) = 0;

  /**
   * @brief 获取增益
   * @param gain 返回增益值
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int GetGain(double& gain) = 0;

  /**
   * @brief 设置增益
   * @param gain 增益值
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int SetGain(double gain) = 0;

  /**
   * @brief 获取伽马值
   * @param gamma 返回的伽马值
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int GetGamma(double& gamma) = 0;

  /**
   * @brief 设置伽马值
   * @param gamma 伽马值
   * @return 成功返回0，失败返回非零错误码
   */
  virtual int SetGamma(double gamma) = 0;

  /**
   * @brief 注册相机连接/异常事件回调函数
   * @param cb 事件回调函数对象
   * @return 成功返回0，失败返回非零错误码
   * @remarks
   * 大华（华睿）相机SDK注册此回调，在相机断联一次后会不断触发此回调（不管相机此时是否已经重新连接）
   */
  virtual int RegisterConnectEventCallback(
      std::function<void(const CameraExceptionInfo&)> cb) = 0;
};

}  // namespace camera
}  // namespace infra
}  // namespace wali

#endif  // WALI_INFRAINTERFACE_CAMERA_ICAMERA_H_