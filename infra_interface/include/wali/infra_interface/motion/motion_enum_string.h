#ifndef WALIINFRASTRUCTURE_MOTION_ENUM_STRING_H_
#define WALIINFRASTRUCTURE_MOTION_ENUM_STRING_H_

#include <cstdio>

#include "motion_data.h"
#include "motion_error_code.h"  

namespace wali {
namespace infra {
namespace motion {

inline const char* ToString(CardType enumCardType)
{
    switch (enumCardType)
    {
	case CardType::kGoogoGen:                    return "固高总线卡";
    case CardType::kInovanceGen:                 return "汇川总线卡";
    case CardType::kMock:                        return "模拟运控卡";
    default:                                    return "未知运控卡";
    }
}

inline const char* ToString(AxisStatus enumMotionStatus)
{
    switch (enumMotionStatus)
    {
    case AxisStatus::kAlarm:                    return "报警状态";
    case AxisStatus::kLimitP:                   return "正限位感应";
    case AxisStatus::kLimitN:                   return "负限位感应";
    case AxisStatus::kEnabled:                  return "使能状态";
    case AxisStatus::kRunning:                  return "运动状态";
    default:                                    return "未知状态";
    }
}

inline const char* ToString(MotionErrCode enumMotionErrorCode)
{
    switch (enumMotionErrorCode)
    {
    case MotionErrCode::kSuccess:                          return "运动控制执行成功";

    case MotionErrCode::kGgOrigin:                         return "Gg底层初始错误";
    case MotionErrCode::kGgFail:                           return "Gg底层执行失败";
    case MotionErrCode::kGgLicenseFail:                    return "Gg底层授权验证失败";
    case MotionErrCode::kGgParamErr:                       return "Gg底层参数配置错误";
    case MotionErrCode::kGgCommunicationFail:              return "Gg底层通讯失败(通用)";
    case MotionErrCode::kGgOpenCardFail:                   return "Gg底层运动板卡打开失败";
    case MotionErrCode::kGgNonRespone:                     return "Gg底层设备无响应";
    case MotionErrCode::kGgCommunicationFail2:             return "Gg底层通讯失败(类型2)";
    case MotionErrCode::kGgEncoderInitFail1:               return "Gg底层编码器初始化失败(类型1)";
    case MotionErrCode::kGgEncoderInitFail2:               return "Gg底层编码器初始化失败(类型2)";
    case MotionErrCode::kGgDllVersionError:                return "Gg底层DLL版本不兼容(类型1)";
    case MotionErrCode::kGgDllVersionError2:               return "Gg底层DLL版本不兼容(类型2)";
    case MotionErrCode::kGgFrimwareIsTooOld:               return "Gg底层板卡固件版本过旧";

    case MotionErrCode::kHcOrigin:                         return "汇川初始错误";
    case MotionErrCode::kMotorDisable:                     return "电机未使能";
    case MotionErrCode::kMotorDoesNotHome:                 return "电机未完成回零";
    case MotionErrCode::kOverOutSoftLimit:                 return "运动目标超出软限位范围";
    case MotionErrCode::kSmoothTimeOutOfRange:             return "平滑时间超出允许范围";
    case MotionErrCode::kMotorIsRunning:                   return "电机当前处于运动中";
    case MotionErrCode::kMotorNegLimitEffective:           return "电机负限位已触发";
    case MotionErrCode::kMotorPosLimitEffective:           return "电机正限位已触发";
    case MotionErrCode::kEmergencyStop:                    return "运动控制处于急停状态";

    case MotionErrCode::kCommunicationOverTime:            return "运动控制通讯超时";

    case MotionErrCode::kLoadCardCfgFail:                  return "加载板卡配置失败";
    case MotionErrCode::kLoadAxisCfgFail:                  return "加载轴配置失败";
    case MotionErrCode::kWriteCardCfgFail:                 return "写入板卡配置失败";
    case MotionErrCode::kWriteAxisCfgFail:                 return "写入轴配置失败";
    case MotionErrCode::kSaveMockDataFail:                 return "保存模拟数据失败";
    case MotionErrCode::kReadMockDataFail:                 return "读取模拟数据失败";

    case MotionErrCode::kCardNotBeInitialized:             return "运动控制卡未初始化";
    case MotionErrCode::kFuncInitializeFail:               return "调用 Initialize 失败";
    case MotionErrCode::kFuncEnableMotorFail:              return "调用 EnableMotor 失败";
    case MotionErrCode::kFuncDisableMotorFail:             return "调用 DisableMotor 失败";
    case MotionErrCode::kFuncAbsoluteMoveFail:             return "调用 AbsoluteMove 失败";
    case MotionErrCode::kFuncRelativeMoveFail:             return "调用 RelativeMove 失败";
    case MotionErrCode::kFuncJogMoveFail:                  return "调用 JogMove 失败";
    case MotionErrCode::kFuncStopMoveFail:                 return "调用 StopMove 失败";
    case MotionErrCode::kFuncHomeAxisFail:                 return "调用 HomeAxis 失败";
    case MotionErrCode::kFuncStopHomeFail:                 return "调用 StopHome 失败";
    case MotionErrCode::kFuncGetAxisHomeStateFail:         return "调用 GetAxisHomeState 失败";
    case MotionErrCode::kFuncGetCmdPosFail:                return "调用 GetCmdPos 失败";
    case MotionErrCode::kFuncGetEncPosFail:                return "调用 GetEncPos 失败";
    case MotionErrCode::kFuncSetCmdPosFail:                return "调用 SetCmdPos 失败";
    case MotionErrCode::kFuncSetEncPosFail:                return "调用 SetEncPos 失败";
    case MotionErrCode::kFuncSetZeroPosFail:               return "调用 SetZeroPos 失败";
    case MotionErrCode::kFuncGetAxisStateFail:             return "调用 GetAxisState 失败";
    case MotionErrCode::kFuncClearAxisStateFail:           return "调用 ClearAxisState 失败";
    case MotionErrCode::kFuncSynchAxisPosFail:             return "调用 SynchAxisPos 失败";
    case MotionErrCode::kFuncSetAxisSoftLimitFail:         return "调用 SetAxisSoftLimit 失败";
    case MotionErrCode::kFuncSetOutputIOFail:              return "调用 SetOutputIO 失败";
    case MotionErrCode::kFuncGetOutputIOFail:              return "调用 GetOutputIO 失败";
    case MotionErrCode::kFuncGetInputIOFail:               return "调用 GetInputIO 失败";
    case MotionErrCode::kFuncReverseEncoderDirFail:        return "调用 ReverseEncoderDir 失败";
    case MotionErrCode::kFuncShutDownFail:                 return "调用 ShutDown 失败";
    case MotionErrCode::kFuncGetCardIdFail:                return "调用 GetCardId 失败";
    case MotionErrCode::kFuncReadMockFileFail:             return "读取模拟文件失败";
    case MotionErrCode::kFuncWriteMockFileFail:            return "写入模拟文件失败";
    case MotionErrCode::kFuncReadEcatSdoFail:              return "调用 ReadEcatSdo 失败";

    default:
    {
        thread_local char buffer[128];
        int errCode = static_cast<int>(enumMotionErrorCode);
        std::snprintf(buffer, sizeof(buffer), "尚未添加注解的运动控制错误码：%d", errCode);
        return buffer;
    }
    }
}

}  // namespace motion
}  // namespace infra
}  // namespace wali


#endif // !WALIINFRASTRUCTURE_MOTION_ENUM_STRING_H_
 
