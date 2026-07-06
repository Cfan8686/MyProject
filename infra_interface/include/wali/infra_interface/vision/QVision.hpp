#ifndef HEAD_QHVISION_HPP
#define HEAD_QHVISION_HPP
#include <memory>
#include "i_vision.h"



namespace wali {namespace infra {namespace vision {
	enum class QVISIONTYPE
	{
		None	//无效值，不可用
		,Halcon//halcon视觉
	};
	using LPQVision = std::unique_ptr<wali::infra::vision::I_VISION>;
	using PQVision = wali::infra::vision::I_VISION*;



	class WALI_VISION_API QVisionFactory final {
	public:
		QVisionFactory() = delete;
		/// @brief 创建一个视觉管理
		/// @param type 视觉类型
		/// @return 
		static wali::infra::vision::LPQVision CreateVision(wali::infra::vision::QVISIONTYPE type);
	};

}}}
#endif // !HEAD_QHVISION_HPP