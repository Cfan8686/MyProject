#ifndef WALIINFRASTRUCTURE_MOTION_DATA_H_
#define WALIINFRASTRUCTURE_MOTION_DATA_H_

#include <string>
#include <vector>

namespace wali {
namespace infra {
namespace motion {

struct SpeedParams {
	double acc;  // 加速度，单位：mm/s²
	double dec;  // 减速度，单位：mm/s²
	double vel;  // 速度，单位：mm/s
	int smooth_time{0}; // 平滑时间，单位：ms
};

struct HomeParams
{
	double velocity_1st;      // 回零一段速度， 单位：毫米/秒
	double velocity_2nd;      // 回零二段速度，单位：毫米/秒
	double acceleration;      // 回零加速度，单位：毫米/秒²
	double home_offset;       // 回零偏移，单位：毫米
};

struct LimitParams
{
	double neg_limit;	// 负限位，单位：mm
	double pos_limit;	// 正限位，单位：mm
};

struct EcatSdoReadParams {
	int slave_position = 0;
	int index = 0;
	int subindex = 0;
	int target_size = 0;
};

struct EcatSdoReadResult {
	std::vector<unsigned char> data;
	unsigned int abort_code = 0;
};

enum class CardType {
	kGoogoGen = 0,
	kInovanceGen,
	kMock,
	kUnknown
};

enum class AxisStatus {
	kAlarm = 0,		// 报警
	kOverLimit,		// 跟随误差越限
	kLimitP,		// 正限位
	kLimitN,		// 负限位
	kEnabled,		// 使能
	kSmoothStop,	// 平滑停止
	kEmgStop,		// 急停
	kRunning,		// 运动中
	kArrive,		// 到位
};

enum class AxisHomeMode
{
	k1 = 1,
	k2,
	k3,
	k4,
	k5,
	k6,
	k7,
	k8,
	k9,
	k10,
	k11,
	k12,
	k13,
	k14,
	k15,
	k16,
	k17,
	k18,
	k19,
	k20,
	k21,
	k22,
	k23,
	k24,
	k25,
	k26,
	k27,
	k28,
	k29,
	k30,
	k31,
	k32,
	k33,
	k34,
	k35,
};

}  // namespace motion
}  // namespace infra
}  // namespace wali

#endif // !WALIINFRASTRUCTURE_MOTION_DATA_H_
