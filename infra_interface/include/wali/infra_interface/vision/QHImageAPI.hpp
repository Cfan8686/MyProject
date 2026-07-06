#ifndef WALI_QHIMAGEAPI_HPP_
#define WALI_QHIMAGEAPI_HPP_
#include <memory>
namespace QF
{
	class QHImageAPI;

	using LPQHImageAPI = std::unique_ptr<QF::QHImageAPI>;
	using PQHImageAPI = QF::QHImageAPI*;


	class WALI_VISION_API QHImageAPI
	{
	public:
		virtual ~QHImageAPI() = default;
		/// @brief 克隆一个对像
		/// @return 
		virtual QF::LPQHImageAPI Clone()const=0;

	};
}


#endif //WALI_QHIMAGEAPI_HPP_