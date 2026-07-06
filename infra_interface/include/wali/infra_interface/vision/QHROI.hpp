#ifndef WALI_QHROI_HPP_
#define WALI_QHROI_HPP_
#include <string>
#include <memory>
#include "QHalconTypeDef.hpp"
#include "QHRegionAPI.hpp"
#include <functional>

namespace QF
{

	enum class QROITYPE
	{
		NONE,
		CIRCLE,
		RECT,
		RECT2,
		CIRCLESECTOR,
		ELLIPSESECTOR,
		LINE,
		ELLIPSE

	};

	/// @brief ROI参数
	class WALI_VISION_API QHROI_Obj_Param
	{
	protected:
		QROITYPE roiType = QROITYPE::NONE;
		
	public:
	
		QHROI_Obj_Param(std::string_view roiType);
		/// @brief 获得ROI类型
		/// @return 返回ROI类型（string）
		const std::string_view GetType()const;

		/// @brief 获得ROI类型
		/// @return 返回ROI类型（QROITYPE）
		constexpr QROITYPE GetTypeI()const noexcept;

		/// @brief 设置类型 
		/// @param type 设置的类型
		void SetType(std::string_view type);
		/// @brief 设置类型 
		/// @param type 设置的类型
		void SetType(QF::QROITYPE type);

		virtual ~QHROI_Obj_Param();

		template<class Archive>
		void serialize(Archive& archive) // 序列化函数
		{
			archive(roiType);
		

		}
		/// @brief 把ROI的创建内容保存到文件
		/// @param path 文件路径
		/// @return 是否保存成功
		virtual QF::QBOOL Sava(std::string_view path);

		/// @brief 从文件中读取ROI的创建内容
		/// @param path 文件路径（Sava保存的文件路径）
		/// @return 是否加载成功
		virtual QF::QBOOL Load(std::string_view path);

		/// @brief 从文件创建一个ROI
		/// @param path 文件路径
		/// @return 创建完成的ROI对像指针
		static std::optional<std::unique_ptr<QF::QHROI_Obj_Param>>  CreaterRoiFormFile(std::string_view path);


		/// @brief 克隆对像
		/// @return 
		virtual std::unique_ptr<QF::QHROI_Obj_Param> Clone();
	};
	using LPQHROI_Obj_Param = std::unique_ptr<QF::QHROI_Obj_Param>;
	using PQHROI_Obj_Param = QF::QHROI_Obj_Param*;







	/// @brief ROI的操作回调类型
	enum  class QHROIOperatorFun
	{
		None	//无效值，不可用
		,OnSelect//被选中
		, OnMove//移动
		, OnAttach//关联到窗口
		, OnDetach//从窗口分离
		, OnResize//大小发生改变
	};
	using ROICALLBACK = std::function<QF::QULONG()>;

	class  QHROIAPI;
	using LPQHROIAPI = std::unique_ptr<QF::QHROIAPI>;
	using PQHROIAPI = QF::QHROIAPI*;

	class WALI_VISION_API QHROIAPI
	{
	public:
		virtual ~QHROIAPI();
		/// @brief 创建ROI
		/// @param cObj 从别的对像GetCreateParam获得
		/// @return 区域指针
		static QF::LPQHROIAPI CreateROI(const LPQHROI_Obj_Param& cObj);



		/// @brief 创建拷贝ROI对像
		/// @param cObj 从别的对像GetCreateParam获得
		/// @return 返回0位失败，非0位成功
		virtual QF::QBOOL CreateDrawingObject(const QHROI_Obj_Param& cObj)=0;

		/// @brief 创建ROI的区域
		/// @param cObj 从别的对像GetCreateParam获得
		/// @return 区域指针
		static LPQHRegionAPI CreateDrawingObjectRegion(const QHROI_Obj_Param& cObj);

		/// @brief 创建拷贝ROI对像
		/// @param cObj 从别的对像GetCreateParam获得
		/// @return 返回0位失败，非0位成功
		virtual QF::QBOOL CreateDrawingObject(const LPQHROI_Obj_Param& cObj) = 0;
		/// @brief 创建ROI的区域
		/// @param cObj 从别的对像GetCreateParam获得
		/// @return 区域指针
		static LPQHRegionAPI CreateDrawingObjectRegion(const LPQHROI_Obj_Param& cObj);
		/// @brief 设置ROI选中的颜色
		/// @param color ：颜色如：0xaabbccdd(格式0xRRGGBBAA)
		virtual void SetSelectColor(QF::QCOLOR color)=0;
		/// @brief 设置ROI未选中的颜色
		/// @param color ：颜色如：0xaabbccdd(格式0xRRGGBBAA)
		virtual void SetUNSelectColor(QF::QCOLOR color)=0;

		/// @brief 设置操作回调
		/// @param funType 回调类型
		/// @return 当前回调函数的地址
		virtual QF::ROICALLBACK& operator[](QHROIOperatorFun funType)const = 0;

		/// @brief 获得当前ROI的区域
		/// @return 返回区域
		virtual std::unique_ptr<QF::QHRegionAPI> GetRoiRegion()const =0;
		/// @brief 获得ROI的创建参数
		/// @return 返回创建参数，可能为空
		virtual std::optional<std::unique_ptr<QF::QHROI_Obj_Param>> GetCreateParam()const=0;
		/// @brief 设置ROI操作的回调函数
		/// @param funType 回调类型
		/// @param fun 函数
		/// @return 返回旧的回调函数
		virtual QF::ROICALLBACK SetOperatorCallBack(QHROIOperatorFun funType, QF::ROICALLBACK fun)=0;
		/// @brief 获得ROI操作的回调函数
		/// @param funType 回调类型
		/// @return 回调函数
		virtual QF::ROICALLBACK GetOperatorCallBack(QHROIOperatorFun funType)const =0;

		/// @brief 创建圆扇形ROI
		/// @param Row 圆心y
		/// @param Column 圆心x
		/// @param Radius 半径
		/// @param StartAngle 开始角度（弧度制）
		/// @param EndAngle 结束角度（弧度制）
		virtual void CreateCircleSector(double Row, double Column, double Radius, double StartAngle, double EndAngle)=0;

		/// @brief 创建椭扇形ROI
		/// @param Row 中心y
		/// @param Column 中心x
		/// @param Phi 方向角度（弧度制）
		/// @param Radius1 长半轴
		/// @param Radius2 短半轴
		/// @param StartAngle 开始角度（弧度制）
		/// @param EndAngle 结束角度（弧度制）
		virtual void CreateEllipseSector(double Row, double Column, double Phi, double Radius1, double Radius2, double StartAngle, double EndAngle) = 0;

		/// @brief 创建直线ROI
		/// @param Row1 第一个点y
		/// @param Column1 第一个点x
		/// @param Row2 第二个点y
		/// @param Column2 第二个点x
		virtual void CreateLine(double Row1, double Column1, double Row2, double Column2) = 0;

		/// @brief 创建圆形ROI
		/// @param Row 圆心y
		/// @param Column 圆心x
		/// @param Radius 半径
		virtual void CreateCircle(double Row, double Column, double Radius) = 0;

		/// @brief 创建椭圆ROI
		/// @param Row 中心y
		/// @param Column 中心x
		/// @param Phi 方向角度（弧度制）
		/// @param Radius1 长半轴
		/// @param Radius2 短半轴
		virtual void CreateEllipse(double Row, double Column, double Phi, double Radius1, double Radius2) = 0;

		/// @brief 创建方向矩形ROI
		/// @param Row 中心y
		/// @param Column 中心x
		/// @param Phi 角度方向
		/// @param Length1 长半边
		/// @param Length2 短半边
		virtual void CreateRectangle2(double Row, double Column, double Phi, double Length1, double Length2) = 0;

		/// @brief 创建矩形ROI
		/// @param Row1 点1y
		/// @param Column1 点1x
		/// @param Row2 点2y
		/// @param Column2 点2x
		virtual void CreateRectangle1(double Row1, double Column1, double Row2, double Column2) = 0;


	};

	

	



}
#endif // !WALI_QHROI_HPP_

