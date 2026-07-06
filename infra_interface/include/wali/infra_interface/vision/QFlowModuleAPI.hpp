 #ifndef HEAD_QFLOWMODULEAPI_HPP_
#define HEAD_QFLOWMODULEAPI_HPP_
#include <memory>
#include "QHalconTypeDef.hpp"
#include<string>

namespace QF
{
	class QFlowModuleAPI;
	using LPQFlowModuleAPI = std::unique_ptr<QFlowModuleAPI>;
	using PQFlowModuleAPI = QFlowModuleAPI*;


	class WALI_VISION_API QFlowModuleAPI
	{
	public:
		virtual ~QFlowModuleAPI() = default;

		/// @brief 获得当前模块名
		/// @return 模块名
		virtual const std::string GetModuleName()const noexcept=0;
		/// @brief 给当前模块设置名字
		/// @param name 要设置的名字
		virtual void SetModuleName(std::string_view name)=0;
		/// @brief 获得模块类名
		/// @return 类型名
		virtual std::string_view GetModuleClassName()const noexcept=0;
		/// @brief 克隆
		/// @return 获得一个克隆对像
		virtual LPQFlowModuleAPI Clone()const = 0;

		/// @brief 处理来自别的模块的信息
		/// @param lp 低参数
		/// @param hp 高参数
		/// @return 返回的参数
		virtual QF::QLPARAM MessageProcess(QLPARAM lp, QLPARAM hp)=0;
		/// @brief 运行此模块
		/// @return 是否运行成功
		virtual QF::QBOOL Run() = 0;

		/// @brief 保存本模块到文件
		/// @return 是否保存成功
		virtual QF::QBOOL Sava2File(std::string_view path) = 0;

		/// @brief 从文件加载
		/// @param dir_path 加载的路径（文件夹）
		virtual QF::QBOOL LoadFormFile(std::string_view dir_path) = 0;
		/// @brief 获取id
		/// @return 
		virtual QF::QULLONG GetID()const =0;


	};



}


#endif