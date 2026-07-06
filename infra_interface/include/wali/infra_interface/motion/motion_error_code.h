#ifndef WALIINFRASTRUCTURE_MOTION_ERROR_CODE_H_
#define WALIINFRASTRUCTURE_MOTION_ERROR_CODE_H_

#include <string>

enum class MotionErrCode
{
	kSuccess = 0,

	// ********************固高卡内部错误码********************
	kGgOrigin = 1000000,
	kGgFail = 1000001,
	kGgLicenseFail = 1000002,
	kGgParamErr = 1000007,
	kGgCommunicationFail = 999999,
	kGgOpenCardFail = 999994,
	kGgNonRespone = 999993,
	kGgCommunicationFail2 = 999990,
	kGgEncoderInitFail1 = 999987,
	kGgEncoderInitFail2 = 999986,
	kGgDllVersionError = 999985,
	kGgDllVersionError2 = 1000015,
	kGgFrimwareIsTooOld = 1000016,

	// ********************汇川卡内部错误码********************
	kHcOrigin = 2000000,


	kMotorDisable,
	kMotorDoesNotHome,
	kOverOutSoftLimit,
	kSmoothTimeOutOfRange,
	kMotorIsRunning,
	kMotorNegLimitEffective,
	kMotorPosLimitEffective,
	kEmergencyStop,

	kCommunicationOverTime = 10240101,

	kLoadCardCfgFail = 10240401,
	kLoadAxisCfgFail,
	kWriteCardCfgFail,
	kWriteAxisCfgFail,
	kSaveMockDataFail,
	kReadMockDataFail,

	kCardNotBeInitialized = 10240501,
	kFuncInitializeFail,
	kFuncEnableMotorFail,
	kFuncDisableMotorFail,
	kFuncAbsoluteMoveFail,
	kFuncRelativeMoveFail,
	kFuncJogMoveFail,
	kFuncStopMoveFail,
	kFuncHomeAxisFail,
	kFuncStopHomeFail,
	kFuncGetAxisHomeStateFail,
	kFuncGetCmdPosFail,
	kFuncGetEncPosFail,
	kFuncSetCmdPosFail,
	kFuncSetEncPosFail,
	kFuncSetZeroPosFail,
	kFuncGetAxisStateFail,
	kFuncClearAxisStateFail,
	kFuncSynchAxisPosFail,
	kFuncSetAxisSoftLimitFail,
	kFuncSetOutputIOFail,
	kFuncGetOutputIOFail,
	kFuncGetInputIOFail,
	kFuncReverseEncoderDirFail,
	kFuncShutDownFail,
	kFuncGetCardIdFail,
	kFuncReadMockFileFail,
	kFuncWriteMockFileFail,
	kFuncReadEcatSdoFail
};

#endif // !WALIINFRASTRUCTURE_MOTION_ERROR_CODE_H_
