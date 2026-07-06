#ifndef HEAD_QIMAGESOURCEMODULEAPI_HPP_
#define HEAD_QIMAGESOURCEMODULEAPI_HPP_
#include <memory>

#include "../QBitmap.hpp"
#include "../QHImageAPI.hpp"
#include "QHalconTypeDef.hpp"
#include "QFModuleClassName.hpp"
#ifdef __TEST_FLOW_MODULE
#include "QFlowTestHead.hpp"

#endif  // __TEST_FLOW_MODULE
namespace QF {
class WALI_VISION_API QImageSourceModuleAPI {
 public:
  /// @brief 获得本模块的类名
  /// @return
  static std::string_view ClassName() noexcept {
    return QF::QImageSourceMCN;
  }

 public:
  virtual ~QImageSourceModuleAPI() = default;

  /// @brief 设置图像
  /// @param bitmap 图像数据
  virtual void SetImage(const LPQHImageAPI& bitmap) = 0;
  /// @brief 设置图像源指定位置的图像
  /// @param bitmap 图像数据
  /// @param index 位置索引
  /// @return 是否设置成功
  virtual bool SetImage(const LPQHImageAPI& bitmap, int index) = 0;

  /// @brief 设置图像
  /// @param bitmap 图像数据
  virtual void SetImage(const QF::QBitmap& bitmap) = 0;
  /// @brief 设置图像源指定位置的图像
  /// @param bitmap 图像数据
  /// @param index 位置索引
  /// @return 是否设置成功
  virtual bool SetImage(const QF::QBitmap& bitmap, int index) = 0;
  /// @brief 获得图像
  /// @return 返回图像数据
  virtual QF::QBitmap GetImage() = 0;
  /// @brief 获得指定位置的图像
  /// @param bitmap 保存图像数据的引用
  /// @param index 位置索引
  /// @return 是否获取成功
  virtual bool GetImage(QF::QBitmap& bitmap, int index) = 0;
  /// @brief 获取当前图像数
  /// @return
  virtual QF::QINT GetImageCount() const noexcept = 0;
  /// @brief 清空当前所有的图像
  virtual void ClearImage() noexcept = 0;

  /// @brief 设置渲染图像的索引，负数为不渲染
  /// @param index 索引
  virtual void SetRenderImageIndex(QF::QINT index) = 0;

#ifdef __TEST_FLOW_MODULE

  /// @brief 设置图像
  /// @param bitmap 图像数据
  QIMAGESOURCE_SETIMAGE_VIRTUAL;

#endif  // __TEST_FLOW_MODULE
};

}  // namespace QF
#endif  // HEAD_QIMAGESOURCEMODULEAPI_HPP_
