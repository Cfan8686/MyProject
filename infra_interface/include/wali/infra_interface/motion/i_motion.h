#ifndef WALIINFRASTRUCTRUE_I_MOTION_H_
#define WALIINFRASTRUCTRUE_I_MOTION_H_


#include <vector>
#include <memory>
#include <string>
#include "motion_enum_string.h"

namespace wali { 
    namespace infra {
        namespace motion {
            class IMotion { 
            public:
                virtual ~IMotion() = default;

                /** 
                 * @brief 初始化运控卡 
                 * @param card_id 卡id
                 * @param config_file 配置基路径，允许传入不带后缀的基路径，
                 * 或 .xml/.cfg 中任一实际文件路径，具体解析规则由实现类定义
                 * @param over_time 通讯超时时间，单位ms，默认为8000
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                 * @note 
                 *   1. 配置文件包含卡的基本信息、轴的参数等，具体格式由各自实现类定义
                 *   2. 该函数需要在调用其他函数前调用，且只需调用一次，重复调用可能会导致资源泄漏或其他问题
                */
                virtual MotionErrCode Initialize(int card_id, const std::string& config_file, int over_time = 10000) = 0;

                /** 
                 * @brief 使能电机
                 * @param axis_id 轴id
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                 * @note 
                 * 1. 该函数需要在调用移动函数前调用，且只需调用一次，重复调用可能会导致资源泄漏或其他问题
                */
                virtual MotionErrCode EnableMotor(int axis_id) = 0;

                /** 
                 * @brief 禁能电机
                 * @param axis_id 轴id
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                 * @note 
                 * 1. 该函数需要在调用移动函数前调用，且只需调用一次，重复调用可能会导致资源泄漏或其他问题
                */
                virtual MotionErrCode DisableMotor(int axis_id) = 0;

                /**
                 * @brief 绝对移动
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param target_position_mm 目标位置 单位 mm
                 * @param speed_params 速度参数（包含速度、加速度、减速度、平滑时间等）
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode AbsoluteMove(int axis_id, double gear_ratio, double target_position_mm, const SpeedParams& speed_params) = 0;

                /** 
                 * @brief 相对移动
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param target_position_mm 目标位置 单位 mm
                 * @param speed_params 速度参数（包含速度、加速度、减速度、平滑时间等）
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode RelativeMove(int axis_id, double gear_ratio, double target_position_mm, const SpeedParams& speed_params) = 0;

                /**
                 * @brief 点动移动
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param speed_params 速度参数（包含速度、加速度、减速度、平滑时间等）
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode JogMove(int axis_id, double gear_ratio, const SpeedParams& speed_params) = 0;

                /** 
                 * @brief 停止移动
                 * @param axis_id 轴id
                 * @param emgc_stop 是否紧急停止，默认为true
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                 * @note 
                 * 1. 紧急停止会立即切断电机电源，可能会导致机械损伤或安全风险，除非必要，否则建议使用非紧急停止
                */
                virtual MotionErrCode StopMove(int axis_id, bool emgc_stop = false) = 0;

                /** 
                 * @brief 回零
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param home_mode 回零模式，回零模式由协议定义
                 * @param home_params 回零参数，包含回零速度、加速度、偏移等
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode HomeAxis(int axis_id, double gear_ratio, AxisHomeMode home_mode, const HomeParams& home_params) = 0;

   
                /** 
                 * @brief 停止回零
                 * @param axis_id 轴id
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode StopHome(int axis_id) = 0;

                /** 
                 * @brief 获取轴回零状态
                 * @param axis_id 轴id
                 * @param homed 输出参数，true 已回零 false 未回零
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode GetAxisHomeState(int axis_id, bool& homed) = 0;

                /** 
                 * @brief 获取轴指令位置
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param position 输出参数，轴指令位置 单位 mm
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode GetCmdPos(int axis_id, double gear_ratio, double& cmd_position_mm) = 0;

                /** 
                 * @brief 获取轴编码位置
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param position 输出参数，轴编码位置 单位 mm
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode GetEncPos(int axis_id, double gear_ratio, double& enc_position_mm) = 0;


                /** 
                 * @brief 设置轴指令位置
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param position 轴指令位置 单位 mm
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode SetCmdPos(int axis_id, double gear_ratio, double cmd_position_mm) = 0;

                /** 
                 * @brief 设置轴编码位置
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param position 轴编码位置 单位 mm
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode SetEncPos(int axis_id, double gear_ratio, double enc_position_mm) = 0;

                /** 
                 * @brief 设置轴零点位置
                 * @param axis_id 轴id
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode SetZeroPos(int axis_id) = 0;

                /** 
                 * @brief 获取轴状态
                 * @param axis_id 轴id
                 * @param state 轴对应状态
                 * @param effective 输出参数，true 有效 false 无效
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode GetAxisState(int axis_id, AxisStatus state,
                    bool& effective) = 0;


                /** 
                 * @brief 清除轴状态
                 * @param axis_id 轴id
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                 */
                virtual MotionErrCode ClearAxisState(int axis_id) = 0;

                /**
                 * @brief 同步轴位置
                 * @param axis_id 轴id
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                 */
                virtual MotionErrCode SynchAxisPos(int axis_id) = 0;

                /** 
                 * @brief 设置轴软限位
                 * @param axis_id 轴id
                 * @param gear_ratio 驱动器传动比
                 * @param limit_params 软限位参数，包含正负限位位置 单位 mm
                 * @param write_to_card 是否写入控制卡，默认为false，若为true则调用厂商接口写卡，可能会有较大延时
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode SetAxisSoftLimit(int axis_id, double gear_ratio, const LimitParams& limit_params,
                    bool write_to_card = false) = 0;

                /** 
                 * @brief 单个设置输出IO状态
                 * @param slave_id 从站ID
                 * @param module_id 模块ID 如果模块ID不固定，则索引ID在新模块从0开始，如果模块ID固定，则索引ID在整个系统内唯一
                 * @param index_id 索引ID 模块内IO的索引，如果固定模块ID, 则该值可以作为IO的唯一标识
                 * @param state IO状态
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */  
                virtual MotionErrCode SetOutputIO(int slave_id, int module_id, int index_id, bool state) = 0;

                /** 
                 * @brief 批量顺序设置输出IO状态, 从某个模块开始，设置连续的一段输出IO，要注意不能超出真实硬件IO个数
                 * @param slave_id 从站ID
                 * @param module_id 模块ID 
                 * @param states 包含所有IO状态的向量，顺序对应IO id递增的顺序
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode SetMultipleOutputIO(int slave_id, int module_id, const std::vector<bool>& states) = 0;
          
                /** 
                 * @brief 单个获取输出IO状态
                 * @param slave_id 从站ID
                 * @param module_id 模块ID
                 * @param index_id 索引ID
                 * @param state IO状态
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode GetOutputIO(int slave_id, int module_id, int index_id, bool& state) = 0;

                /** 
                 * @brief 批量顺序获取输出IO状态
                 * @param slave_id 从站ID
                 * @param module_id 模块ID
                 * @param states 输出参数，包含所有IO状态，顺序对应IO id递增的顺序
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode GetMultipleOutputIO(int slave_id, int module_id, std::vector<bool>& states) = 0;

                /** 
                 * @brief 单个获取输入IO状态
                 * @param slave_id 从站ID
                 * @param module_id 模块ID
                 * @param index_id 索引ID
                 * @param state 输出参数，true 有效 false 无效
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode GetInputIO(int slave_id, int module_id, int index_id, bool& state) = 0;

                /** 
                 * @brief 批量顺序获取输入IO状态
                 * @param slave_id 从站ID
                 * @param module_id 模块ID
                 * @param states 输出参数，包含所有IO状态，顺序对应IO id递增的顺序
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode GetMultipleInputIO(int slave_id, int module_id, std::vector<bool>& states) = 0;

                /**
                 * @brief 读取 EtherCAT SDO 数据
                 * @param params SDO 读取参数
                 * @param result 输出参数，包含实际读取数据和 SDO abort code
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode ReadEcatSdo(
                    const EcatSdoReadParams& params,
                    EcatSdoReadResult& result) = 0;

                /** 
                 * @brief 关闭运控卡通信
                 * @return kSuccess 成功 其他 失败(通过.toString()可以获取枚举的错误信息)
                */
                virtual MotionErrCode ShutDown() = 0;
            };
        }
    }
}

#endif // !WALIINFRASTRUCTRUE_I_MOTION_H_
