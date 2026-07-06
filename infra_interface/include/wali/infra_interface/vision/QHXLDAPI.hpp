#ifndef HEAD_QHXLDAPI_HPP_
#define HEAD_QHXLDAPI_HPP_
#include <memory>
namespace QF
{
	class WALI_VISION_API QHXLDAPI
	{
	public:
		virtual ~QHXLDAPI()=default;


	};
	using LPQHXLDAPI = std::unique_ptr<QHXLDAPI>;
	using PQHXLDAPI = QHXLDAPI*;



}

#endif // !HEAD_QHXLDAPI_HPP_
