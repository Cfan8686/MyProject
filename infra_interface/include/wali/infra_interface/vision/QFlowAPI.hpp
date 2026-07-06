#ifndef HEAD_QFLOWAPI_HPP_
#define HEAD_QFLOWAPI_HPP_
#include <memory>
#include "QHalconTypeDef.hpp"
#include "QFlowModuleAPI.hpp"
#include <optional>
#include <memory>
#include <vector>
namespace QF
{
	class QFlowAPI;
	using LPQFlowAPI = std::unique_ptr<QF::QFlowAPI>;
	using PQFlowAPI = QF::QFlowAPI*;



	class WALI_VISION_API QFlowAPI
	{
	public:
		virtual ~QFlowAPI() = default;
		/// @brief 压入一个模块
		/// @param md 模块的引用 
		/// @return 返回模块的ID
		virtual QF::QID PushModule(QF::QFlowModuleAPI& md)=0;
		/// @brief 跟模块通信
		/// @param id 模块id
		/// @param lp 低参数
		/// @param hp 高参数
		/// @return 返回的参数
		virtual std::optional<QF::QLPARAM> ModuleInteract(QF::QULLONG id, QLPARAM lp, QLPARAM hp)const=0;
		/// @brief 同流程的模块间通信
		/// @param name 模块名
		/// @param lp 低参数
		/// @param hp 高参数
		/// @return 返回的参数
		virtual std::optional<QF::QLPARAM> ModuleInteract(const std::string& name, QLPARAM lp, QLPARAM hp)const=0;
		/// @brief 运行流程
		/// @return 是否运行成功 
		virtual QF::QBOOL Run()=0;

		/// @brief 移除一个模块（请注意需改对应的模块依赖）
		/// @param name 模块名（多个系统名字，删除第一个找到的）
		/// @return 是否出错，无错误返回0
		virtual QF::QERRID RemoveModule(std::string_view name)=0;
		/// @brief 移除一个模块（请注意需改对应的模块依赖）
		/// @param id 模块id
		/// @return 是否出错，无错误返回0
		virtual QF::QERRID RemoveModule(QF::QULLONG id)=0;
		/// @brief 清空模块
		/// @return 是否出错，无错误返回0
		virtual QF::QERRID Clear() =0;

		/// @brief 获得模块指针（不要进行生命周期管理，否则导致流程运行异常）
		/// @param id 模块id，给流程推入模块的时候返回的id
		/// @return 模块指针盒子
		virtual QF::QFlowModuleAPI* GetModule(QF::QID id)=0;

		/// @brief 保存本模块到文件
		/// @return 是否保存成功
		virtual QF::QBOOL Sava2File(std::string_view path) = 0;

		/// @brief 从文件加载(注意：如果使用非空的流程加载，原有流程内容将会被覆盖)
		/// @param dir_path 加载的路径（文件夹）
		virtual QF::QBOOL LoadFormFile(std::string_view dir_path) = 0;
		/// @brief 获得全部模块id
		/// @return 
		virtual const std::vector<QF::QULLONG>& GetModuleAll()const =0;
	};

	using LPQFLOW = std::unique_ptr<QF::QFlowAPI>;
	using PQFLOW = QF::QFlowAPI*;

}


#endif // !HEAD_QFLOWAPI_HPP_
