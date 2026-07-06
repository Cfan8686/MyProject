#ifndef WALI_QHWINDOWSTYLE_HPP
#define WALI_QHWINDOWSTYLE_HPP
#include "QHalconTypeDef.hpp"
namespace QF
{




	/// @brief 窗口样式
	union QHWinStyle
	{
		struct StyleVlue
		{
			/// @brief 基础样式
			QF::QHWStyle baseStyle;
			/// @brief 扩展样式
			QF::QHWStyle ExStyle;
		};
	
	};

	/// @brief 窗口工具
	enum  class QHWinTools
	{

		Cursor = 0//正常模式
		,Mask = 1	//掩膜模式
		,UndoMask=2//反掩膜模式
		,DrawContour=3 //绘制轮廓模式
	};

	enum class QMASKType
	{
		Rectangle = 0,//矩形
		Circle = 1	//圆型


	};



}












#endif


