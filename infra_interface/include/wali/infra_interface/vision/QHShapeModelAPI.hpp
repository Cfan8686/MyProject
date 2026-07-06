#ifndef HEAD_QHSHAPEMODELAPI_HPP_
#define HEAD_QHSHAPEMODELAPI_HPP_
#include <vector>

#include "QHImageAPI.hpp"
#include "QHROI.hpp"
#include "QHRegionAPI.hpp"
#include "QHXLDAPI.hpp"
#include "QHalconParameters.hpp"
#include "QHalconTypeDef.hpp"

namespace QF {
class QHShapeModelAPI;
using LPQHShapeModelAPI = std::unique_ptr<QF::QHShapeModelAPI>;
using PQHShapeModelAPI = QF::QHShapeModelAPI*;

class WALI_VISION_API QHShapeModelAPI {
 public:
  virtual ~QHShapeModelAPI() = default;
  /****************************************************************************/
  /// @brief 获取轮廓
  /// @param Level xld的金字塔等级，1级没有放缩过的
  /// @param shapeRoi 做模板的ROI对象，进行放射变换
  /// @return 返回模板的轮廓
  ///****************************************************************************/
  virtual QF::LPQHXLDAPI GetShapeModelContours(QF::QLONG Level,
      const QF::LPQHROIAPI& shapeRoi) const = 0;

  /****************************************************************************/
  /// @brief 获取轮廓
  /// @param Level xld的金字塔等级，1级没有放缩过的
  /// @param shapeRoi 做模板的ROI对象，进行放射变换
  /// @return 返回模板的轮廓
  ///****************************************************************************/
  virtual QF::LPQHXLDAPI GetShapeModelContours(QF::QLONG Level,
      const QF::LPQHRegionAPI& shapeRegion) const = 0;

  /****************************************************************************/
  /// @brief 获取轮廓(使用创建模板的区域)
  /// @param Level xld的金字塔等级，1级没有放缩过的
  /// @return 返回模板的轮廓
  ///****************************************************************************/
  virtual QF::LPQHXLDAPI GetShapeModelContours(QF::QLONG Level) const = 0;

  /// @brief 设置模板区域
  /// @param region 要设置的区域
  virtual void SetModelRegion(QF::LPQHRegionAPI& region) = 0;
  /// @brief 获得模板区域
  /// @return 模板区域
  virtual const QF::LPQHRegionAPI GetModelRegion() const = 0;

  /// @brief 更新模板的ROI记录
  /// @param searchRoi 搜索区域的ROI
  /// @param shapeRoi 制作模板的ROI
  virtual void UpdateRoi(const QF::LPQHROIAPI& searchRoi,
      const QF::LPQHROIAPI& shapeRoi) = 0;
  /// @brief 更新掩膜区域
  /// @param region 掩膜区域
  virtual void UpdateMaskRegion(const QF::LPQHRegionAPI& region) = 0;
  /// @brief 获得掩膜区域
  /// @return 返回掩膜的引用
  virtual QF::LPQHRegionAPI GetMaskRegion() noexcept = 0;
  /// @brief 获取当前模板的搜索框ROI创建参数
  /// @return
  virtual QF::LPQHROI_Obj_Param GetSearchRoiParam() = 0;
  /// @brief 获取当前模板的形状框ROI创建参数
  /// @return
  virtual QF::LPQHROI_Obj_Param GetShapeRoiParam() = 0;

  /// @brief 克隆一个对像
  /// @return
  virtual QF::LPQHShapeModelAPI Clone() = 0;

  /// @brief 保存到文件
  /// @param path 保存的路径（文件夹）
  virtual QF::QBOOL Sava2File(std::string_view dir_path) = 0;
  /// @brief 从文件加载
  /// @param dir_path 加载的路径（文件夹）
  virtual QF::QBOOL LoadFormFile(std::string_view dir_path) = 0;
  /// @brief 匹配模板
  /// @param iImage 输入图像
  /// @param region 搜索区域
  /// @param param 匹配参数
  /// @return 匹配结果数组
  virtual std::vector<QF::QFindModelResult> FindShapeModel(
      QF::LPQHImageAPI& iImage,
      const QF::LPQHRegionAPI& region,
      const QF::QHCFindModelParam& param) = 0;
  /// @brief 匹配模板(使用模板内部的搜索roi为区域)
  /// @param iImage 输入图像
  /// @param param 匹配参数
  /// @return 匹配结果数组
  virtual std::vector<QF::QFindModelResult> FindShapeModel(
      QF::LPQHImageAPI& iImage,
      const QF::QHCFindModelParam& param) = 0;

  /// @brief 设置创建模板时的图像（用于下次编辑模板时显示）
  /// @param image
  virtual void SetCreateImage(const QF::LPQHImageAPI& image) = 0;
  /// @brief 获取创建模板时的图像（用于下次编辑模板时显示）
  virtual QF::LPQHImageAPI GetCreateImage() = 0;
};

}  // namespace QF

#endif  // !HEAD_QHSHAPEMODULEAPI_HPP_
