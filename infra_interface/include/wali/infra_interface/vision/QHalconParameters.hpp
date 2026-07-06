#ifndef WALI_QHALCONPARAMETERS_HPP_

#define WALI_QHALCONPARAMETERS_HPP_
#include "QHalconTypeDef.hpp"


#include <numbers>
namespace QF
{


	/*
		* ====================================================================================
		* 类名              | QHalconParameters
		* ------------------+-----------------------------------------------------------------
		* 作用			    | QHalcon的参数基类
		* ------------------+-----------------------------------------------------------------
		*					|
		* ====================================================================================
		**************************************************************************************/
	class QHalconParameters
	{
	public:
		virtual ~QHalconParameters() = default;

	};


	/*
		* ====================================================================================
		* 类名              | QHCCreterModelParam
		* ------------------+-----------------------------------------------------------------
		* 作用			    | 创建模板时候使用的参数(轮廓)
		* ------------------+-----------------------------------------------------------------
		* 时间  			| 2026年1月19日
		* ====================================================================================
		**************************************************************************************/
	class QHCCreterModelParam
	{
	public:
		/// @brief 对比度高
		double contrast_high = 0;
		/// @brief 对比度低
		double contrast_low = 0;
		/// @brief 行放缩最大值（>=1）,非各向放大不同时，请scale_row_max=cale_column_max
		double scale_row_max = 1;
		/// @brief 行放缩最小值（<=1）,非各向放大不同时，请scale_row_min=cale_column_min
		double scale_row_min = 1;
		/// @brief 列放缩最大值（>=1）,非各向放大不同时，请scale_row_max=cale_column_max
		double scale_column_max =1;
		/// @brief 列放缩最小值（<=1）,非各向放大不同时，请scale_row_min=cale_column_min
		double scale_column_min = 1;
		/// @brief 度量，可选
		/// 
		/// use_polarity' - 使用极性（默认，对比度敏感）
		/// 
		/// ignore_global_polarity' - 忽略全局极性（适用于目标可能比背景亮或暗的情况）
		/// ignore_local_polarity' - 忽略局部极性（适用于有局部反光或阴影的情况）
		/// ignore_color_polarity' - 忽略颜色极性（多通道图像使用）
		std::string metric = "use_polarity";
		/// @brief 最优化
		/// auto：自动
		/// 
		/// none：不优化
		/// 
		/// no_pregeneration：不预生成
		/// 
		/// point_reduction_low ：低点减少
		/// 
		/// point_reduction_medium ：中点减少
		/// 
		/// point_reduction_high ：高点减少（默认）
		/// 
		/// pregeneration ：预生成
		std::string optimization = "point_reduction_high";
		/// @brief 最小组件大小
		int min_size = 50;
		/// @brief 金字塔等级
		int num_levels = 5;
		/// @brief 最小对比度，如果模板轮廓小于这个值则会匹配失败，主要影响匹配速度，建议使用自动的值
		int min_contrast = 0;
		/// @brief 角度步进
		double angle_step = 0;
		/// @brief 放缩步进
		double scale_step = 0;
		/// @brief 开始角度（弧度制），角度值转换弧度制：角度*Π/180，代码形式：角度 * std::numbers::pi / 180.0;
		double angle_start = 0;
		/// @brief 结束角度（弧度制），角度值转换弧度制：角度*Π/180，代码形式：角度 * std::numbers::pi / 180.0;
		double angle_end = 0;
	public:
		/*************************************************************************/
		/// @brief 设置开始角度，角度值。如果不想计算转换过程，可直接用角度设置
		/// @param angle 设置的角度（角度制）
		///*************************************************************************/
		void SetAngleStart(double angle)noexcept {
			angle_start = angle * std::numbers::pi / 180.0;
		}


		/*************************************************************************/
		/// @brief 设置结束角度，角度值。如果不想计算转换过程，可直接用角度设置
		/// @param angle 设置的角度（角度制）
		///*************************************************************************/
		void SetAngleEnd(double angle)noexcept {
			angle_end = angle * std::numbers::pi / 180.0;
		}
	};





	/*
	* ====================================================================================
	* 类名              | QHCFindModelParam
	* ------------------+-----------------------------------------------------------------
	* 作用			    | 匹配模板时候使用的参数(轮廓)
	* ------------------+-----------------------------------------------------------------
	* 时间  			| 2026年1月19日
	* ====================================================================================
	**************************************************************************************/
	class QHCFindModelParam
	{
	public:
		/// @brief 开始角度（弧度制），角度值转换弧度制：角度*Π/180，代码形式：角度 * std::numbers::pi / 180.0;
		double angle_start = 0;
		/// @brief 结束角度（弧度制），角度值转换弧度制：角度*Π/180，代码形式：角度 * std::numbers::pi / 180.0;
		double angle_end = 0;
		/// @brief 最大变形度，单位：像素
		int max_deformation = 0;
		/// @brief 最小分值 0 - 1
		double min_score = 0.5;
		/// @brief 最大匹配数（1 ~ +∞）
		int num_matches = 1;
		/// @brief 最大重叠度0 - 1（num_matches>1时有效）
		double max_overlap = 0.3;
		/// @brief 是否形状和图像边缘相交
		bool border_shape_models = false;
		/// @brief 亚像素模式（精度越高速度越慢）
		/// none ：无亚像素，最快
		/// interpolation ：插值法
		/// least_squares ：标准最小二乘
		/// least_squares_high：高精度（默认）
		/// least_squares_very_high：最高精度
		std::string subpixel = "least_squares_high";
		/// @brief 贪婪度（0 ~ 1），越小搜索越慢，搜索细节越多
		double greediness = 0.9;
		/// @brief 指定搜索从哪个金字塔层开始
		/*
		* 金字塔搜索示意图：
		*
		* 层级0 (1/16大小) -- 快速但粗糙的搜索
		*      (下一层↓)
		* 层级1 (1/8大小)  -- 中等精度
		*      (下一层↓)
		* 层级2 (1/4大小)  -- 较高精度
		*      (下一层↓)
		* 层级3 (1/2大小)  -- 高精度
		*      (下一层↓)
		* 层级4 (原始大小) -- 最高精度 + 亚像素
		* */
		int pyramid_level_lowest = 1;
		/// @brief 启用鲁棒性固定金字塔等级搜索
		bool pyramid_level_robust_tracking = false;
		/// @brief 搜索超时时间，单位：ms
		int timeout = 2000;
		/// @brief 最小对比度，如果模板轮廓小于这个值则会匹配失败，主要影响匹配速度，建议使用自动的值
		int min_contrast = 5;
	public:

		/*************************************************************************/
		/// @brief 设置开始角度，角度值。如果不想计算转换过程，可直接用角度设置
		/// @param angle 设置的角度（角度制）
		///*************************************************************************/
		void SetAngleStart(double angle)noexcept {
			angle_start = angle * std::numbers::pi / 180.0;
		}

		/*************************************************************************/
		/// @brief 设置结束角度，角度值。如果不想计算转换过程，可直接用角度设置
		/// @param angle 设置的角度（角度制）
		///*************************************************************************/
		void SetAngleEnd(double angle)noexcept {
			angle_end = angle * std::numbers::pi / 180.0;
		}
		/*************************************************************************/
		/// @brief 将 C++ bool类型可视化
		/// @param value 要可视化的内容
		/// @return “ture”或者 “false”
		///*************************************************************************/
		static std::string_view boolToStringView(bool value)noexcept {
			static constexpr std::string_view strings[] = { "false", "true" };
			return strings[value];
		}
		template<class Archive>
		/// 序列化函数
		void serialize(Archive& archive)
		{
			archive(angle_start, angle_end, max_deformation, min_score, num_matches, max_overlap, border_shape_models, subpixel, greediness
			, pyramid_level_lowest, pyramid_level_robust_tracking, timeout, min_contrast);
		}
	};

	class QFindModelResult
	{
	public:
		virtual ~QFindModelResult() {}
		QFindModelResult() {}
		QFindModelResult(QFindModelResult& result)
		:row(result.row)
		, column(result.column)
		, angle(result.angle)
		, scale_row(result.scale_row)
		, scale_column(result.scale_column)
		, score(result.score) {};
		QFindModelResult(const QFindModelResult& result)
		:row(result.row)
		, column(result.column)
		, angle(result.angle)
		, scale_row(result.scale_row)
		, scale_column(result.scale_column)
		, score(result.score) {};
		/// @brief 匹配出来的row
		double row = 0;
		/// @brief 匹配出来的column
		double column = 0;
		/// @brief 角度
		double angle = 0;
		/// @brief 行放缩量
		double scale_row = 0;
		/// @brief 列放缩量
		double scale_column = 0;
		/// @brief 分值
		double score = 0;
		virtual QFindModelResult& operator = (QFindModelResult& source)
		{
			row = source.row;
			column = source.column;
			angle = source.angle;
			scale_row = source.scale_row;
			scale_column = source.scale_column;
			score = source.score;
			return *this;
		}

	};



}





#endif

