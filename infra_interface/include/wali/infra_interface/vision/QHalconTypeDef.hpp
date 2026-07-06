#ifndef WALI_QHALCONTYPEDEF_HPP_

#define WALI_QHALCONTYPEDEF_HPP_

#include <wtypes.h>
#include <optional>
#include <array>
#define _QPOUT //输出类型参数
#define _QPIN //输入类型参数
namespace QF
{


	/// @brief 一个整形
	using QINT = int;
	struct _QRECT
	{
		QINT x;
		QINT y;
		QINT width;
		QINT height;
	};
	/// @brief 控件矩形
	using QRECT = _QRECT;

    typedef union _KeyLParamUnion {
        LPARAM lParamValue;  // 原始 lParam 值（32 位），与位段结构体共享内存

        // 位段结构体：严格对应 lParam 的 32 位段分布（Bit 0 ~ Bit 31）
        struct {
            // Bit 0 ~ 15：按键重复次数（Repeat Count）
            UINT16 repeatCount : 16;

            // Bit 16 ~ 23：硬件扫描码（Scan Code）
            UINT8 scanCode : 8;

            // Bit 24：扩展键标识（Extended Key Flag）
            UINT8 isExtendedKey : 1;

            // Bit 25 ~ 28：保留位（Reserved），无有效信息，占用 4 位
            UINT8 reserved : 4;

            // Bit 29：上下文代码（Context Code），仅对 WM_SYSKEY* 消息有效
            UINT8 contextCode : 1;

            // Bit 30：按键先前状态（Previous Key State）
            UINT8 previousKeyState : 1;

            // Bit 31：按键转换状态（Transition State）
            UINT8 transitionState : 1;
        } bits;
    } ;
    /// @brief 按键的附加参数解析结构
    using QKEYMSGLP = _KeyLParamUnion;

    class __QWMSGHandleFunc
    {
    public:
        /// @brief 鼠标按下和弹起的事件函数参数
        class ONBTNDUParam
        {
        public:
            HWND hwnd = 0;

            QINT x=0;
            QINT y=0;
            
        };
        /// @brief 鼠标左键按下事件
        /// @param param 按下或者弹起的参数
        virtual void OnLButtonDown(ONBTNDUParam param) = 0;
        /// @brief  鼠标左键弹起事件
        /// @param param 按下或者弹起的参数
        virtual void OnLButtonUp(ONBTNDUParam param) = 0;
        /// @brief 鼠标右键按下事件
        /// @param param 按下或者弹起的参数
        virtual void OnRButtonDown(ONBTNDUParam param) = 0;
        /// @brief  鼠标右键弹起事件
        /// @param param 按下或者弹起的参数
        virtual void OnRButtonUp(ONBTNDUParam param) = 0;
        /// @brief 鼠标中键按下事件
        /// @param param 按下或者弹起的参数
        virtual void OnMButtonDown(ONBTNDUParam param) = 0;
        /// @brief  鼠标中键弹起事件
        /// @param param 按下或者弹起的参数
        virtual void OnMButtonUp(ONBTNDUParam param) = 0;
        /// @brief 鼠标左键双击事件
        /// @param param 参数
        virtual void OnLButtonDClick(ONBTNDUParam param) = 0;
        /// @brief 鼠标右键双击事件
        /// @param param 参数
        virtual void OnRButtonDClick(ONBTNDUParam param) = 0;


        class ONMOUSEMOVEPARAM
        {
        public:
            QINT x=0;
            QINT y=0;
            HWND hwnd = 0;

        };
        /// @brief 鼠标移动事件
        /// @param param 移动事件参数
        virtual void OnMouseMove(ONMOUSEMOVEPARAM param) = 0;

        /// @brief 鼠标按下和弹起的事件函数参数
        class OMBTNScrollParam
        {
        public:
            QINT x=0;
            QINT y=0;
            QINT zDelta=0;
            HWND hwnd = 0;
        };
        /// @brief  鼠标中键滚动事件
        /// @param param 滚动参数
        virtual void OnMButtonScroll(OMBTNScrollParam param) = 0;

        class ONKEYDOWNUPPARAM
        {
        public:
            WPARAM KeyCode=0;
            QKEYMSGLP AddParam;
            HWND hwnd = 0;
        };
        /// @brief 按下某键
        /// @param param 按键参数
        virtual void OnKeyDown(ONKEYDOWNUPPARAM param)=0;
        /// @brief 释放某键
        /// @param param 按键参数
        virtual void OnKeyUp(ONKEYDOWNUPPARAM param) = 0;



        

    };
    /// @brief QHWindow控件事件处理类型
    using QWMSGHandleFunc = __QWMSGHandleFunc;
    class __QWMSGWINDOWHandleFunc
    {
    public:



    };



    /// @brief void指针
    using QLPVOID = void*;

    /// @brief 长整数类型
    //using QLONG = long;
    /// @brief 长长整数类型
    using QLLONG = long long;
    /// @brief 无符号长整数类型
    using QULONG = long;
    /// @brief 无符号长长整数类型
    using QULLONG = unsigned long long;

    /// @brief display的指针
    using QHDISPLAY = QULONG;
    /// @brief 无符号char
    using QUCHAR = unsigned char;
    /// @brief 字节
    using QBYTE = QUCHAR;
    /// @brief 逻辑值
    using QBOOL = QBYTE;
    /// @brief 无符号int
    using UINT = unsigned int;
    
    using PCHAR = char*;

 


    ///逻辑非
    #define  QFALSE  (QF::QBOOL)0
    //逻辑真
    #define  QTRUE  (QF::QBOOL)1

    #define QNULLPTR  nullptr
    /// @brief 颜色值
    using QCOLOR = UINT;
   
    /// @brief 显示对象绘制模式
    enum class QDrawMode
    {
        margin,//绘制轮廓
        fill//填充
    };

    using CONST_PCHAR = const char*;
    

    #define Q9PCALIBRATE_PIXLEX //九点标定像素坐标X
    #define Q9PCALIBRATE_PIXLEY //九点标定像素坐标Y
    #define Q9PCALIBRATE_ISMATCH //是否匹配到（QFALSE或者QTRUE）
    #define VISION_ISMATCH //是否匹配到（QFALSE或者QTRUE）
    #define Q9PCALIBRATE_ISEXECUTESUCCESS //是否执行成功（QFALSE或者QTRUE）

    #define Q9PCALIBRATE_WX //九点标定世界坐标X
    #define Q9PCALIBRATE_WY //九点标定世界坐标Y
    /// @brief 获得数组长度（栈内固定长度的数组），用法 QF::getArrayLen(arr)
    /// @tparam T 不用管
    /// @tparam N 不用管
    /// @param arr 数组名
    /// @return 返回长度
    template <typename T, size_t N>
    constexpr size_t GetArrayLen(const T(&arr)[N]) {
        return N;
    }


    #define QROTATECALIBATE_CX //旋转标定圆心X坐标
    #define QROTATECALIBATE_CY //旋转标定圆心Y坐标
    #define QROTATECALIBATE_RADIUS  //旋转标定圆半径

    #define QROTATECALIBATE_PIXLEX //旋转标定像素坐标X
    #define QROTATECALIBATE_PIXLEY //旋转标定像素坐标Y

    #define QLEVERCALIBATE_PIXLEX //吸嘴标定像素坐标X
    #define QLEVERCALIBATE_PIXLEY //吸嘴标定像素坐标Y
    #define QLEVERCALIBATE_WORLD //世界坐标
    #define QLEVERCALIBATE_WORLDX //世界坐标X
    #define QLEVERCALIBATE_WORLDY //世界坐标Y

    #define QVACUUMSWITCH //真空开关，QFLASE为关，其余为开

    /// @brief 错误ID，0为无错误
    using QERRID = int;


    using QID = QULLONG;

    #define QSUCCESS 0//成功无错误

    #define QBOOL_ISSUCCESS //是否成功

    #define QLEVERCALIBATE_ERRID //是否发生错误，0为无错误，非零为错误ID。
    #define QLEVERCALIBATE_COMPT //COM相机的坐标

    #define QBC_WROLDX  //标定转换的世界坐标X
    #define QBC_WROLDY  //标定转换的世界坐标Y
    #define QBC_WROLDA  //标定转换的世界坐标Angle

    #define QERRORCODE  //错误代码，调用相关接口获得错误消息

    using QHWStyle = QULLONG;

    /// @brief 长整参数
    using QLPARAM = QLLONG;
#if defined(_WIN64)
    using QLONG = __int64;
#else
    using QLONG = long;


#endif
}



#endif