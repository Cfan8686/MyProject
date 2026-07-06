
#ifndef WALI_QHREGIONAPI_HPP_
#define WALI_QHREGIONAPI_HPP_
#include <memory>
#include "QHalconTypeDef.hpp"
namespace QF
{
	class QHRegionAPI;

	using LPQHRegionAPI = std::unique_ptr<QHRegionAPI>;
	using PQHRegionAPI = QHRegionAPI*;


	class WALI_VISION_API QHRegionAPI
	{
	public:
		virtual ~QHRegionAPI() = default;
		virtual LPQHRegionAPI Clone()const = 0;

	};

}


#endif