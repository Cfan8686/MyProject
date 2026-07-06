#ifndef WALI_INFRAINTERFACE_CALIBRATION_INCALIBRATION_H_
#define WALI_INFRAINTERFACE_CALIBRATION_INCALIBRATION_H_

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

namespace wali {
namespace infra {
namespace calibration {

/// 九点标定固定点数
inline constexpr std::size_t kCalibrationPointCount = 9;

/// 标定算法类型
enum class CalibrationAlgorithmType : std::uint8_t {
  kSelf = 0,  // 自研实现
  kHalcon,    // HALCON 实现
};

/// 图像坐标点
/// 约定：
/// - row 表示图像行坐标
/// - col 表示图像列坐标
struct PixelPoint final {
  double row = 0.0;
  double col = 0.0;
};

/// 机械平面坐标点
/// 约定：
/// - x / y 的单位由外部统一约束，建议使用 mm
struct StagePoint final {
  double x = 0.0;
  double y = 0.0;
};

/// 单个标定样本点
/// 表示一组“图像坐标 <-> 机械坐标”的对应关系
struct CalibrationPoint final {
  PixelPoint pixel;  // 图像坐标
  StagePoint stage;  // 机械坐标
};

/// 九点标定输入点集合
using CalibrationPointArray =
    std::array<CalibrationPoint, kCalibrationPointCount>;

/// 标定状态码
enum class CalibrationStatus : std::uint8_t {
  kOk = 0,                    // 成功
  kInvalidArg,                // 输入参数非法
  kPointDistributionInvalid,  // 点分布不合理，如近似共线、退化
  kSolveFailed,               // 求解失败
  kModelInvalid,              // 标定结果无效
  kInternalError,             // 内部异常
};

/// 九点标定输出的内存态结果
///
/// 当前统一使用 2D 仿射 6 参数表达“图像坐标 -> 机械坐标”的映射：
///
/// stage.x = m0 * pixel.row + m1 * pixel.col + m2
/// stage.y = m3 * pixel.row + m4 * pixel.col + m5
///
/// 说明：
/// - 这里只保存算法计算结果，不负责持久化
/// - 外部调用者可自行保存到 JSON / 数据库 / Recipe
struct CalibrationData final {
  /// 标定状态
  CalibrationStatus status = CalibrationStatus::kOk;

  /// 标定结果描述信息
  std::string message;

  /// 图像坐标 -> 机械坐标 的 6 个仿射参数
  std::array<double, 6> pixel_to_stage{};

  /// 拟合均方根误差
  double rms_error = 0.0;

  /// 实际参与计算的样本点数量
  std::size_t point_count = 0;

  /// 标定结果是否成功
  [[nodiscard]] bool Ok() const noexcept {
    return status == CalibrationStatus::kOk;
  }
};

/// 坐标转换结果
struct TransformResult final {
  /// 转换状态
  CalibrationStatus status = CalibrationStatus::kOk;

  /// 转换结果描述信息
  std::string message;

  /// 转换后的机械坐标
  StagePoint stage_point{};

  /// 转换是否成功
  [[nodiscard]] bool Ok() const noexcept {
    return status == CalibrationStatus::kOk;
  }
};

/// 九点标定算法接口
///
/// 职责：
/// 1. 根据九点样本执行标定计算
/// 2. 基于标定结果执行图像坐标 -> 机械坐标转换
///
/// 非职责：
/// - 不负责图像采集
/// - 不负责 Mark 提取
/// - 不负责运动控制
/// - 不负责结果存储
///
/// 说明：
/// - 输入点合法性检查由具体实现内部完成
/// - 标定结果合法性检查由具体实现内部完成
/// - 该接口的具体实现可以是自研算法，也可以是 HALCON 实现
class INPointCalibration {
 public:
  virtual ~INPointCalibration() = default;

  /// 执行九点标定计算
  ///
  /// 输入：
  /// - points: 九点标定样本
  ///
  /// 输出：
  /// - 返回内存态标定结果 CalibrationData
  ///
  /// 说明：
  /// - 该函数内部应自行完成输入点检查
  /// - 若标定失败，返回的 status / message 应说明失败原因
  /// - 该函数不保存结果，返回结果由外部调用者自行管理
  [[nodiscard]] virtual CalibrationData Calibrate(
      const CalibrationPointArray& points) const = 0;

  /// 图像坐标 -> 机械坐标转换
  ///
  /// 输入：
  /// - data: 标定结果
  /// - pixel_point: 待转换的图像坐标
  ///
  /// 输出：
  /// - 返回坐标转换结果 TransformResult
  ///
  /// 说明：
  /// - 该函数内部应自行检查 CalibrationData 是否有效
  /// - 若转换失败，返回的 status / message 应说明失败原因
  [[nodiscard]] virtual TransformResult PixelToStage(
      const CalibrationData& data,
      const PixelPoint& pixel_point) const = 0;
};

}  // namespace calibration
}  // namespace infra
}  // namespace wali

#endif  // WALI_INFRAINTERFACE_CALIBRATION_INCALIBRATION_H_