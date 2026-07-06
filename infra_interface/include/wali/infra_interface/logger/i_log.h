#ifndef WALIINFRASTRUCTURE_I_LOG_H_
#define WALIINFRASTRUCTURE_I_LOG_H_

#include <string>
#include <functional>
#include <format>
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#endif

enum class LogLevel { kINFO, kWARN, kERROR, kDEBUG };
using RunLogCb = std::function<void(LogLevel level, const std::string& message)>;
using ErrLogCb = std::function<void(const std::string& message)>;
using OpLogCb = std::function<void(LogLevel level, const std::string& message)>;
using UdtLogCb = std::function<void(LogLevel level, const std::string& moduleName, const std::string& message)>;

namespace wali {
	namespace infra {
		namespace log {
			/// <summary>
			/// 日志API【CSV格式】
			/// </summary>
			class ILog
			{
			public:
				virtual ~ILog() = default;

				/// <summary>
				/// 打印运行日志。比如工位，流水线......
				/// </summary>
				/// <typeparam name="...Args"></typeparam>
				/// <param name="level">日志等级</param>
				/// <param name="format">日志信息</param>
				/// <param name="...args">追加到日志信息的参数。 eg:  RunLog(LogLevel::kERROR, "日志错误代码: {}", "-1")	=> [运行日志][ERROR] 日志错误代码: -1</param>
				template<typename... Args>
				void RunLog(LogLevel level, const char* format, Args&&... args);

				/// <summary>
				/// 打印错误日志。记录系统的所有错误信息
				/// </summary>
				/// <param name="format">日志信息</param>
				/// <param name="...args">追加到日志信息的参数。 eg:  ErrLog("日志错误代码: {}", "-1")	=> [错误日志][ERROR] 日志错误代码: -1</param>
				template<typename... Args>
				void ErrLog(const char* format, Args&&... args);

				/// <summary>
				/// 打印操作日志。记录用户界面操作行为
				/// </summary>
				/// <param name="level">日志等级</param>
				/// <param name="format">日志信息</param>
				/// <param name="...args">追加到日志信息的参数。 eg:  OpLog(LogLevel::kERROR, "日志错误代码: {}", "-1")	=> [操作日志][ERROR] 日志错误代码: -1</param>
				template<typename... Args>
				void OpLog(LogLevel level, const char* format, Args&&... args);

				/// <summary>
				/// 打印自定义日志。如MES、SCADA等收发通讯日志
				/// </summary>
				/// <param name="level">日志等级</param>
				/// <param name="moduleName">模块名。方便日志文件归类</param>
				/// <param name="format">日志信息</param>
				/// <param name="...args">追加到日志信息的参数。 eg:  UdtLog("MES日志", LogLevel::kERROR, "日志错误代码: {}", "-1")	=> [MES日志][ERROR] 日志错误代码: -1</param>
				template<typename... Args>
				void UdtLog(LogLevel level, const char* moduleName, const char* format, Args&&... args);

				/// <summary>
				/// 读取日志配置信息。比如:存储路径、日志最大容量....
				/// </summary>
				virtual void Initialize() = 0;

				/// <summary>
				/// 注册运行日志回调
				/// </summary>
				/// <param name="callback">运行日志回调函数</param>
				virtual void RegRunLogCallBack(RunLogCb callback) = 0;

				/// <summary>
				/// 注册错误日志回调函数
				/// </summary>
				/// <param name="callback">错误日志回调函数</param>
				virtual void RegErrLogCallBack(ErrLogCb callback) = 0;

				/// <summary>
				/// 注册操作日志回调函数
				/// </summary>
				/// <param name="callback">操作日志回调函数</param>
				virtual void RegOpLogCallBack(OpLogCb callback) = 0;

				/// <summary>
				/// 注册自定义日志回调函数
				/// </summary>
				/// <param name="callback">自定义回调函数</param>
				virtual void RegUdtLogCallBack(UdtLogCb callback) = 0;

				/// <summary>
				/// 清除运行日志回调
				/// </summary>
				virtual void RemoveRunLogCallBacks() = 0;

				/// <summary>
				/// 清除操作日志回调
				/// </summary>
				virtual void RemoveOpLogCallBacks() = 0;

				/// <summary>
				/// 清除错误日志回调
				/// </summary>
				virtual void RemoveErrLogCallBacks() = 0;

				/// <summary>
				/// 清楚自定义日志回调
				/// </summary>
				virtual void RemoveUdtLogCallBacks() = 0;

				/// <summary>
				/// 设置日志保存目录。在此目录下面存储不同模块的日志文件
				/// </summary>
				/// <param name="dir"></param>
				virtual void SetLogDir(const std::string& dir) = 0;

				/// <summary>
				/// 设置单个日志文件最大容量。超出范围创建新文件
				/// </summary>
				/// <param name="MB"></param>
				virtual void SetLogMaxCapacity(int MB = 20) = 0;

				/// <summary>
				/// 设置日志的最大保存天数
				/// </summary>
				/// <param name="day"></param>
				virtual void SetLogMaxDays(int day= 7) = 0;

				/// <summary>
				/// 保存日志存储信息
				/// </summary>
				virtual void SaveLogConfig() = 0;

			protected:
				/// <summary>
				/// 日志实现类打印日志函数
				/// </summary>
				/// <param name="moduleName">模块名</param>
				/// <param name="enumLevel">日志等级</param>
				/// <param name="msg">日志信息</param>
				virtual void Log(const std::string& moduleName, LogLevel enumLevel, const std::string& msg) = 0;

				static constexpr const char* RUN_LOG_MODULE_NAME_ = "运行日志";
				static constexpr const char* ERR_LOG_MODULE_NAME_ = "错误日志";
				static constexpr const char* OP_LOG_MODULE_NAME_  = "操作日志";


				//static constexpr const char* RUN_LOG_MODULE_NAME_ = "RunningLog";
				//static constexpr const char* ERR_LOG_MODULE_NAME_ = "ErrorLog";
				//static constexpr const char* OP_LOG_MODULE_NAME_ = "OperateLog";

				static constexpr const char* LOG_INI_SECTION_ = "日志配置";
				static constexpr const char* LOG_INI_STORE_DAY_ = "日志文件保留天数";
				static constexpr const char* LOG_INI_FILE_CAPACITY_ = "单个文件最大容量(MB)";
				static constexpr const char* LOG_INI_FILE_COUNT_ = "单日最多存储文件数量";
				static constexpr const char* LOG_INI_SAVE_DIR_ = "日志保存目录";

			private:
				template<typename ...Args>
				static std::string FormatMessage(const char* format, Args && ...args)
				{
					return std::format(format, std::forward<Args>(args)...);
				}
			};
			template<typename ...Args>
			inline void ILog::RunLog(LogLevel level, const char* format, Args && ...args)
			{
				if (!format)
				{
					return;
				}
				std::string msg(std::vformat(format, std::make_format_args(args...)));

				Log(RUN_LOG_MODULE_NAME_, level, msg);
			} 

			template<typename ...Args>
			inline void ILog::ErrLog(const char* format, Args && ...args)
			{
				if (!format)
				{
					return;
				}
				std::string msg(std::vformat(format, std::make_format_args(args...)));

				Log(ERR_LOG_MODULE_NAME_, LogLevel::kERROR, msg);
			}

			template<typename ...Args>
			inline void ILog::OpLog(LogLevel level, const char* format, Args && ...args)
			{
				if (!format)
				{
					return;
				}
				std::string msg(std::vformat(format, std::make_format_args(args...)));

				Log(OP_LOG_MODULE_NAME_, level, msg);
			}

			template<typename ...Args>
			inline void ILog::UdtLog(LogLevel level, const char* moduleName, const char* format, Args && ...args)
			{
				if (!moduleName || !format)
				{
					return;
				}
				std::string msg(std::vformat(format, std::make_format_args(args...)));

				Log(moduleName, level, msg);
			}
		}
	}
}

#endif // !WALIINFRASTRUCTURE_I_LOG_H_

