#ifndef HEAD_QHWINDOWAPI_HPP_
#define HEAD_QHWINDOWAPI_HPP_

#include <tuple>

#include "QFlowAPI.hpp"
#include "QHROI.hpp"
#include "QHalconTypeDef.hpp"
namespace QF {

class QHWindowAPI;
using LPQHWindowAPI = std::unique_ptr<QF::QHWindowAPI>;
using PQHWindowAPI = QF::QHWindowAPI*;

class WALI_VISION_API QHWindowAPI {
 public:
  virtual ~QHWindowAPI() = default;
  /// @brief 执行流程
  /// @param  流程指针
  /// @return 是否有错误，返回QSUCCESS为成功执行且无错误，否则为错误id
  virtual QF::QERRID RunFlow(std::unique_ptr<QF::QFlowAPI>& flow) = 0;

  /// @brief 显示指定的查找模块的轮廓到本控件
  /// @param model 模块
  /// @param mIndex 模板索引
  /// @return 错误id，0为成功，其余为错误ID
  virtual QF::QERRID ShowModelXLD(QF::PQFlowModuleAPI model,
      int mIndex = 0) = 0;
  /// @brief 获得错误信息
  /// @param id 错误的id
  /// @return 错误信息
  virtual std::string_view GetErrorMsg(QF::QERRID id) = 0;
  /// @brief 显示指定的查找模块的图像到本控件
  /// @param model 模块
  /// @param mIndex 模板索引
  /// @return 错误id，0为成功，其余为错误ID
  virtual QF::QERRID ShowModelImage(QF::PQFlowModuleAPI model,
      int mIndex = 0) = 0;
  /// @brief 显示指定的查找模块的ROI到本控件
  /// @param model 模块
  /// @param mIndex 模板索引
  /// @return 错误id，0为成功，其余为错误ID
  virtual QF::QERRID ShowModelROI(QF::PQFlowModuleAPI model,
      QF::LPQHROIAPI& fROI,
      QF::LPQHROIAPI& sROI,
      int mIndex = 0) = 0;

  /// @brief 获得鼠标当前在图像的位置
  /// @return 鼠标当前在图像的位置
  virtual std::tuple<QF::QERRID, double, double> GetMousePointFromImage() = 0;
};

}  // namespace QF

#endif  // HEAD_QHWINDOWAPI_HPP_