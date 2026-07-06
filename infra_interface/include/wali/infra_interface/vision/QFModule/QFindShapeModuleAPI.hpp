#ifndef HEAD_QFINDSHAPEMODULEAPI_HPP_
#define HEAD_QFINDSHAPEMODULEAPI_HPP_
#include <memory>
#include "QHalconTypeDef.hpp"
#include "QFModuleClassName.hpp"
#include "../QHalconParameters.hpp"
#include "../QHShapeModelAPI.hpp"

namespace QF
{
	/// @brief 显示控制
	union QFSM_DisplayCtrl
	{
		/// @brief 开关数据
		QF::QULLONG RegData = 0;

		struct Switch
		{
			/// @brief 是否显示OK或者NG
			QF::QULLONG Result : 1;
			/// @brief 是否显示模板索引（匹配成功时有效）
			QF::QULLONG Index : 1;
			/// @brief 是否显示分值（匹配成功时有效）
			QF::QULLONG Score : 1;
			/// @brief 是否显示坐标、角度（匹配成功时有效）
			QF::QULLONG Point : 1;
			/// @brief 是否显示放缩量（匹配成功时有效）
			QF::QULLONG Scale : 1;
	
		};
		/// @brief 开关
		Switch sw;

	};


	/// @brief 匹配结果
	struct QFSModuleResult
	{
		/// @brief 匹配出来的row
		double row = 0;
		/// @brief 匹配出来的column
		double column = 0;
		/// @brief 角度
		double angle = 0;
		/// @brief 行放缩量
		double scale_row = 0;
		/// @brief 列放缩量
		double scale_column = 0;
		/// @brief 分值
		double score = 0;
	};

	class QFindShapeModuleAPI;
	using LPQFindShapeModuleAPI = std::unique_ptr<QFindShapeModuleAPI>;
	using PQFindShapeModuleAPI = QFindShapeModuleAPI*;


	/*
	* =================================================================================================
	* 查找轮廓模板模块
	*	+使用方法：
	*		*初次使用要 SetImageSourceModuleName 设置图像源，就是图像源的名字
	*		*增加模板 AddTemplate
	*		*设置匹配参数 UpdateFindParam
	*		*把当前模块推入 流程中（使用QFlowAPI::PushModule）
	* 
	* =================================================================================================
	* */
	class WALI_VISION_API QFindShapeModuleAPI
	{

	public:
		/// @brief 获得本模块的类名
		/// @return 
		static std::string_view ClassName()noexcept
		{
			return QF::QFindShapeMCN;
		}


	public:
		virtual ~QFindShapeModuleAPI() = default;

		/// @brief 设置图像来源模块名称
		/// @param mdName 模块名称
		virtual void SetImageSourceModuleName(const std::string& mdName) = 0;
		/// @brief 增加一个模板(线程不安全)
		/// @param temp 模板
		virtual void AddTemplate(QF::QHShapeModelAPI& temp)=0;
		/// @brief 移除一个模板(线程不安全)
		/// @param index 模板的索引
		/// @return 移除成功返回 QTURE，否则返回QFALSE
		virtual QF::QBOOL RemoveTemplate(QF::QINT index) =0;
		/// @brief 交换两个模板的位置
		/// @param index1 模板1的索引
		/// @param index2 模板2的索引
		/// @return 是否交换成功
		virtual QF::QBOOL Swap(QF::QINT index1, QF::QINT index2)=0;

		/// @brief 获得模板数量
		/// @return 数量
		virtual size_t TemplateCount()const=0;

		/// @brief 获得模板
		/// @param index 模板索引（索引不在范围会异常）
		/// @return 模板引用
		virtual QF::QHShapeModelAPI& GetTemplate(int index)=0;
		/// @brief 更新匹配参数
		/// @param param1 更新的参数
		virtual void UpdateFindParam(const QF::QHCFindModelParam& param1)=0;
		/// @brief 获得匹配测试
		/// @return 
		virtual QF::QHCFindModelParam& GetFindParam() noexcept =0;

		/// @brief 获得图像源模块的名字
		/// @return 模块名字
		virtual std::string_view GetImageSource()=0;
		/// @brief 清空模板
		virtual void ClearTemplate()=0;
		/// @brief 获得模板数量
		/// @return 模板数
		virtual size_t GetTemplateCount()=0;
		/// @brief 是否显示轮廓
		virtual QF::QBOOL IsShowContour() const noexcept = 0;
		/// @brief 是否显示轮廓
		virtual void IsShowContour(QF::QBOOL isShow) noexcept = 0 ;
		/// @brief 获取匹配结果
		/// @return 
		virtual std::vector<QF::QFSModuleResult> GetMatchResult()const=0;

		/// @brief 渲染开关
		/// @param sw 开关信息，建议使用QFSM_DisplayCtrl进行配置
		/// @return 上一次的开关信息
		virtual QF::QULLONG RenderSwitch(QF::QULLONG sw) = 0;

		/// @brief 渲染字体大小
		/// @param size 设置的字体大小
		/// @return 旧的字体大小
		virtual QF::QINT RenderTextFontSize(QF::QINT size) = 0;

	};



}
#endif//HEAD_QFINDSHAPEMODULEAPI_HPP_
