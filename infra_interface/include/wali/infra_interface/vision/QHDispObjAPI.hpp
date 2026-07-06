#ifndef HEAD_QHDISPOBJAPI_HPP_
#define HEAD_QHDISPOBJAPI_HPP_
#include <memory>
#include "QHalconTypeDef.hpp"
namespace QF
{
	class QHDispObjAPI;
	using LPQHDispObjAPI = std::unique_ptr<QF::QHDispObjAPI>;
	using PQHDispObjAPI = QF::QHDispObjAPI*;


	class WALI_VISION_API QHDispObjAPI
	{
	public:
		virtual ~QHDispObjAPI() = default;

		/// @brief 获得当前显示对象的颜色（RGBA）
		/// @return 显示对象的颜色
		virtual QCOLOR GetColor()const noexcept=0;
		/// @brief 设置显示对象的颜色
		/// @param color 显示对象的颜色
		virtual void SetColor(QCOLOR color)noexcept = 0;

		/// @brief 获得当前显示对象的线宽
		/// @return 显示对象的线宽
		virtual double GetLineWidth()const noexcept = 0;

		/// @brief 设置显示对象的线宽
		/// @param color 显示对象的线宽
		virtual void SetLineWidth(double linew)noexcept = 0;

		/// @brief 获得当前显示对象的绘制模式
		/// @return 显示对象的绘制模式
		virtual constexpr QF::QDrawMode GetDrawMode()const noexcept = 0;
		/// @brief 设置显示对象的绘制模式
		/// @param color 显示对象的绘制模式
		virtual void SetDrawMode(QF::QDrawMode mode)noexcept = 0;


	};





}




#endif // !HEAD_QHDISPOBJAPI_HPP_
