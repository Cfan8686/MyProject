#ifndef HEAD_QRENDERTEXTITEM_HPP_
#define HEAD_QRENDERTEXTITEM_HPP_
#include <string>
namespace QF
{
	/// @brief 渲染文本对像
	class QRenderTextItem
	{
	public:
		//是否自动坐标
		QF::QBOOL autoPoint = QTRUE;

		double x = 0, y = 0;
		std::string text;
		/// @brief 颜色RRGGBBAA
		QF::UINT color = 0x00ff00ff;
		QF::QINT fontSize;
	};


}
#endif // !HEAD_QRENDERTEXTITEM_HPP_
