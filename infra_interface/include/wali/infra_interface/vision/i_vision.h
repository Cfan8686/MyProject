#ifndef WALI_INFRAVISIONIMPL_IVISION_H_
#define WALI_INFRAVISIONIMPL_IVISION_H_
#include "wali/infra_interface/camera/i_camera.h"
#include "QHImageAPI.hpp"
#include "QHalconTypeDef.hpp"
#include "QHDispObjAPI.hpp"
#include "QHROI.hpp"
#include "QHalconParameters.hpp"
#include "QHShapeModelAPI.hpp"
#include "QHWindowStyle.hpp"
#include "QFLOWAPI.hpp"
#include "QFlowModuleAPI.hpp"
#include "QHWindowAPI.hpp"
#include "QFModule/QFModuleType.hpp"




namespace wali {
	namespace infra {
		namespace vision {

			/*
			* =====================================================================
			* 类名					|  i_vision
			* ----------------------+----------------------------------------------
			* 作用					| 纯虚接口类
			* ----------------------+----------------------------------------------
			* =====================================================================
			**********************************************************/
			class I_VISION
			{
			public:
				virtual ~I_VISION()=default;

				/// @brief 获得当前视觉库类名：Halcon、Vision Master等
				/// @return 
				virtual constexpr std::string_view GetVisionClassName()const=0;
				/*
				* @brief 获得库版本
				*
				* @param version： 用于保存版本的缓冲区指针
				* @param len ：version指向缓冲区长度
				*
				* @return 返回实际版本的长度，如果version为nullptr则返回全部需要的长度
				*/
				virtual int GetVersion(char* version, int len)=0;
				/***********************************
				* @brief 创建窗口或者控件
				*
				* @param parentHandle： 父窗口句柄，如果创建弹窗写NULL（0）
				* @param x ：窗口或者控件创建在父窗口x坐标
				* @param y ：窗口或者控件创建在父窗口y坐标
				* @param width ：窗口或者控件的宽度
				* @param height ：窗口或者控件的高度
				* @param WndProc ：窗口过程处理函数，如果不想自己处理写nullptr或者NULL
				*
				* @return 创建成功的窗口句柄，否则返回NULL
				*
				**********************************/
				virtual HWND CreateCtrlWindow(HWND parentHandle, QF::QINT x, QF::QINT y
					, QF::QINT width, QF::QINT height, WNDPROC WndProc)=0;

				/**********************************
				/// @brief 销毁窗口
				///
				/// @param hwnd 指定销毁窗口的句柄
				//**********************************/
				virtual void DestroyCtrlWindow(HWND hwnd) = 0;

				/**********************************
				/*
				/// @brief 设置窗口控件的矩形

				/// @param x： 左上角x
				/// @param y： 左上角y
				/// @param Width： 宽度
				/// @param Height： 高度

				/// @return 设置成功返回 true
				* *********************/
				virtual bool SetWindowRect(HWND hwnd, QF::QINT x, QF::QINT y, QF::QINT Width, QF::QINT Height) const = 0;

				/*
				*
				/// @brief 获取窗口矩形
				///
				/// @return 返回矩形
				*****************************/
				virtual QF::QRECT GetWindowRect(HWND hwnd) = 0;

				/*
				/// @brief 设置控件事件处理
				///
				/// @param handleFunc 事件处理类
				*****************************/
				virtual void SetEventHandle(HWND hwnd, QF::QWMSGHandleFunc* handleFunc) = 0;

				/**********************************
				/// @brief 将相机的ImageFrame类型转换为本视觉库使用的图像对像
				///
				/// @param imageF ：传入相机的图像
				/// @return 返回转换后的HImage
				///*****************************/
				virtual QF::LPQHImageAPI CreateImage(const wali::infra::camera::ImageFrame& imageF) = 0;

				/// @brief 生成一张图像
				/// @param fileName 图像文件名
				/// @return 返回图像对像
				virtual QF::LPQHImageAPI CreateImage(std::string_view fileName)=0;

				/**********************************
				/// @brief显示对象
				///
				/// @param Object ：需要显示的对象
				/// **********************************/
				virtual void DispObj(HWND hwnd, const QF::LPQHDispObjAPI& Object) const=0;


				/**********************************
				/// @brief显示对象
				///
				/// @param Object ：需要显示的图像
				/// **********************************/
				virtual void DispObj(HWND hwnd, const QF::LPQHImageAPI& Object) const = 0;

				/**********************************
				/// @brief显示对象
				///	@param Object ：需要显示的对象
				/// @param isKeepDisplay 是否保持显示，如果true：图像放缩，拖拉等都不会消失，直到清空
				///	@return 返回用于删除保持显示的句柄
				/// **********************************/
				virtual QF::QHDISPLAY DispObj(HWND hwnd, const QF::LPQHDispObjAPI& Object, QF::QBOOL isKeepDisplay) const =0;

				/**********************************
				/// @brief 拉伸显示（按照图像大小拉伸显示到窗口）
				///**********************************/
				virtual void Stretch(HWND hwnd)=0;

				/**********************************
				/// @brief 拉伸显示（按照图像大小拉伸显示到窗口）
				/// @param hwnd 窗口句柄
				/// @param FixedRatio 是否保持横纵比
				///**********************************/
				virtual void Stretch(HWND hwnd, QF::QBOOL FixedRatio) = 0;

				/**********************************
				/// @brief 设置窗口显示区域
				/// @param hwnd 指定窗口句柄
				/// @param row1 上边
				/// @param cloumn1 左边
				/// @param row2 下边
				/// @param cloumn2 右边
				///**********************************/
				virtual void SetDisplayRect(HWND hwnd, QF::QLONG row1, QF::QLONG cloumn1, QF::QLONG row2, QF::QLONG cloumn2)=0;

				/**********************************
				/// @brief 刷新当前图片
				/// @param hwnd 指定窗口句柄
				///**********************************/
				virtual void FreshImage(HWND hwnd)=0;

				/**********************************/
				/// @brief 关联一个ROI对象，关联之后ROI一直在这个窗口类参数内，直到DetachROI
				///
				/// @param hwnd 关联到的窗口句柄
				/// @param DrawHandle ROI对象句柄
				///**********************************/
				virtual void AttachROI(HWND hwnd, const QF::LPQHROIAPI& proi)const=0;

				/**********************************/
				/// @brief 分离ROI 
				/// 
				/// @param hwnd 操作窗口句柄
				/// @param DrawHandle ROI对象句柄
				/// 
				///**********************************/
				virtual void DetachROI(HWND hwnd, const QF::LPQHROIAPI& roi)=0;

				/****************************************************************************/
				/// @brief 获得系统自动的形状匹配参数
				/// @param iImage 输入图像
				/// @param AngleStart 开始角度(弧度制)
				/// @param AngleEnd 结束角度(弧度制)
				/// @param ScaleMin 最小放缩（0 ~ 1）
				/// @param ScaleMax 最大放缩（1 ~ +∞）
				/// @param Metric 度量模式：use_polarity、ignore_global_polarity、ignore_local_polarity、ignore_color_polarity
				/// @return 返回推荐的大致创建形状模板参数
				///****************************************************************************/
				virtual std::optional<QF::QHCCreterModelParam> RecommendShapeModelParams(const QF::LPQHImageAPI& iImage
					, double AngleStart, double AngleEnd, double ScaleMin = 0.9, double ScaleMax = 1.1, const char* Metric = "use_polarity")=0;

				/****************************************************************************/
				/// @brief 获得系统自动的形状匹配参数
				/// @param iImage 输入图像
				/// @param region 有效区域
				/// @param AngleStart 开始角度(弧度制)
				/// @param AngleEnd 结束角度(弧度制)
				/// @param ScaleMin 最小放缩（0 ~ 1）
				/// @param ScaleMax 最大放缩（1 ~ +∞）
				/// @param Metric 度量模式：use_polarity、ignore_global_polarity、ignore_local_polarity、ignore_color_polarity
				/// @return 返回推荐的大致创建形状模板参数
				///****************************************************************************/
				virtual std::optional<QF::QHCCreterModelParam> RecommendShapeModelParams(const QF::LPQHImageAPI& iImage, const QF::LPQHRegionAPI& region
					, double AngleStart, double AngleEnd, double ScaleMin = 0.9, double ScaleMax = 1.1, const char* Metric = "use_polarity")=0;

				/****************************************************************************/
				/// @brief 获得系统自动的形状匹配参数
				/// @param hwnd 窗口句柄(使用窗口图像做模板)
				/// @param region 有效区域
				/// @param AngleStart 开始角度(弧度制)
				/// @param AngleEnd 结束角度(弧度制)
				/// @param ScaleMin 最小放缩（0 ~ 1）
				/// @param ScaleMax 最大放缩（1 ~ +∞）
				/// @param Metric 度量模式：use_polarity、ignore_global_polarity、ignore_local_polarity、ignore_color_polarity
				/// @return 返回推荐的大致创建形状模板参数
				///****************************************************************************/
				virtual std::optional<QF::QHCCreterModelParam>
					RecommendShapeModelParams(HWND hwnd, const QF::LPQHRegionAPI& region
						, double AngleStart, double AngleEnd, double ScaleMin = 0.9, double ScaleMax = 1.1, const char* Metric = "use_polarity")=0;

				/****************************************************************************/
				/// @brief 创建图形模板
				/// @param iImage 输入图像
				/// @param param 创建模板的参数
				/// @return 返回创建的模板
				///****************************************************************************/
				virtual QF::LPQHShapeModelAPI CreaterShapeModel(const QF::LPQHImageAPI& iImage, const QF::QHCCreterModelParam& param)=0;

				/****************************************************************************/
				/// @brief 创建图形模板
				/// @param iImage 输入图像
				/// @param region 有效区域
				/// @param param 创建模板的参数
				/// @return 返回创建的模板
				//****************************************************************************/
				virtual QF::LPQHShapeModelAPI CreaterShapeModel(const QF::LPQHImageAPI& iImage, const QF::LPQHRegionAPI& region
					, const QF::QHCCreterModelParam& param)=0;

				/****************************************************************************/
				/// @brief 创建图形模板
				/// @param hwnd 窗口句柄(使用窗口图像做模板)
				/// @param region 有效区域
				/// @param param 创建模板的参数
				/// @return 返回创建的模板
				//****************************************************************************/
				virtual QF::LPQHShapeModelAPI CreaterShapeModel(HWND hwnd, const QF::LPQHRegionAPI& region
					, const QF::QHCCreterModelParam& param)=0;

				/****************************************************************************/
				/// @brief 创建图形模板(用绘制的轮廓来创建模板)
				/// @param hwnd 窗口句柄(使用窗口图像做模板)
				/// @param param 创建模板的参数
				/// @return 返回创建的模板
				///****************************************************************************/
				virtual QF::LPQHShapeModelAPI CreaterShapeModel(HWND hwnd, const QF::QHCCreterModelParam& param)=0;

				/****************************************************************************/
				/// @brief 获得当前窗口显示的图像
				/// @param hwnd 指定的窗口句柄
				/// @param imge 返回的图像
				/// @return 是否获取成功
				//****************************************************************************/
				virtual bool GetCurrentImage(HWND hwnd, _QPOUT QF::LPQHImageAPI& image)=0;

				/****************************************************************************/
				/// @brief 显示一个轮廓
				/// @param hwnd 指定的窗口句柄
				/// @param xld 轮廓
				/// @param color 轮廓的颜色
				/// @param lineWidth 轮廓的线宽
				/// @param drawMode 轮廓的模式：margin 边缘；fill填充轮廓内部
				//****************************************************************************/
				virtual void DisplayXLD(HWND hwnd, QF::LPQHXLDAPI& xld, QF::QCOLOR color = 0x00ff00ff
					, double lineWidth = 1, QF::QDrawMode drawMode = QF::QDrawMode::margin) =0;

				/****************************************************************************/
				/// @brief 显示一个轮廓
				/// @param hwnd 指定的窗口句柄
				/// @param xld 轮廓
				/// @param isKeepDisplay 是否保持显示，如果true：图像放缩，拖拉等都不会消失，直到清空
				/// @param color 轮廓的颜色
				/// @param lineWidth 轮廓的线宽
				/// @param drawMode 轮廓的模式：margin 边缘；fill填充轮廓内部
				//****************************************************************************/
				virtual QF::QHDISPLAY DisplayXLD(HWND hwnd, QF::LPQHXLDAPI& xld, QF::QBOOL isKeepDisplay, QF::QCOLOR color = 0x00ff00ff
					, double lineWidth = 1, QF::QDrawMode drawMode = QF::QDrawMode::margin)=0;

				/****************************************************************************/
				/// @brief 显示一个轮廓
				/// @param hwnd 指定的窗口句柄
				/// @param xld 轮廓
				/// @param isKeepDisplay 是否保持显示，如果true：图像放缩，拖拉等都不会消失，直到清空
				/// @param color 轮廓的颜色
				/// @param lineWidth 轮廓的线宽
				/// @param drawMode 轮廓的模式：margin 边缘；fill填充轮廓内部
				/// @return 如果isKeepDisplay为true，返回用于删除显示的操作数，否则返回0
				//****************************************************************************/
				virtual QF::QHDISPLAY DisplayXLD(HWND hwnd, QF::LPQHDispObjAPI& xld, QF::QBOOL isKeepDisplay
					, QF::QCOLOR color = 0x00ff00ff, double  lineWidth = 1, QF::QDrawMode drawMode = QF::QDrawMode::margin)=0;

				/****************************************************************************/
				/// @brief 移除持久显示的对象
				/// @param hwnd 对象所在的窗口句柄
				/// @param hDisplay 对象操作数
				/// @return 是否移除成功
				//****************************************************************************/
				virtual QF::QBOOL RemoveDisplayObj(HWND hwnd, QF::QHDISPLAY hDisplay)=0;

				/****************************************************************************/
				/// @brief 清空持久显示的对象
				/// @param hwnd 对象所在的窗口句柄
				//****************************************************************************/
				virtual void ClearDisplayObj(HWND hwnd)=0;

				/****************************************************************************/
				/// @brief 查找模板
				/// @param iImage 输入图像
				/// @param mode 模板对象
				/// @param param 匹配参数
				/// @return 是否匹配成功
				///****************************************************************************/
				virtual std::vector<QF::QFindModelResult> FindShapeModel(const QF::LPQHImageAPI& iImage
					,QF::LPQHShapeModelAPI& mode, const QF::QHCFindModelParam& param)=0;
				
				/****************************************************************************/
				/// @brief 查找模板
				/// @param iImage 输入图像
				/// @param region 有效区域
				/// @param mode 模板对象
				/// @param param 匹配参数
				/// @return 是否匹配成功
				///****************************************************************************/
				virtual std::vector<QF::QFindModelResult> FindShapeModel(const QF::LPQHImageAPI& iImage
					, const QF::LPQHRegionAPI& region, QF::LPQHShapeModelAPI& mode
					, const QF::QHCFindModelParam& param)=0;

				/****************************************************************************/
				/// @brief 设置窗口工具
				/// @param hwnd 窗口句柄
				/// @param  tools 工具类型
				/// @return 返回设置前使用的工具
				///****************************************************************************/
				virtual std::optional<QF::QHWinTools> SetWindowToolsSate(HWND hwnd, QF::QHWinTools tools) = 0;

				/****************************************************************************/
				/// @brief 获得窗口工具
				/// @param hwnd 窗口句柄
				/// @return 使用的工具
				///****************************************************************************/
				virtual std::optional<QF::QHWinTools> GetWindowToolsSate(HWND hwnd) = 0;


				/****************************************************************************/
				/// @brief 获得窗口掩膜区域
				/// @param hwnd 窗口句柄
				///****************************************************************************/
				virtual QF::LPQHRegionAPI GetWindowMaskRegion(HWND hwnd) = 0;

				/****************************************************************************/
				/// @brief 设置掩膜大小
				/// @param hwnd 窗口句柄
				/// @param size 掩膜大小
				/// @return 旧的大小
				///****************************************************************************/
				virtual double SetWindowMaskSize(HWND hwnd, double size) = 0;

				/****************************************************************************/
				/// @brief 获得掩膜大小
				/// @param hwnd 窗口句柄
				/// @return 掩膜大小
				///****************************************************************************/
				virtual double GetWindowMaskSize(HWND hwnd)const noexcept = 0;
				/****************************************************************************/
				/// @brief 通过自绘轮廓创建模板
				/// @param hwnd 操作创建的窗口句柄
				/// @param param 创建模板参数，其中metric无效
				/// @return 创建好的模板，可能返回空的
				///****************************************************************************/
				virtual QF::LPQHShapeModelAPI CreaterShapeModelByDrawXLD(HWND hwnd, const QF::QHCCreterModelParam& param) = 0;
				/****************************************************************************/
				/// @brief 创建一个视觉处理流程
				/// @return 返回流程指针
				///****************************************************************************/
				virtual QF::LPQFLOW CreateFlow() = 0;
				/****************************************************************************/
				/// @brief 创建一个模块
				/// @param typeName 模块类名
				/// @return 创建成功的模块指针
				virtual QF::LPQFlowModuleAPI CreateFlowModule(QF::FlowModuleType typeName) = 0;
				/****************************************************************************/
				/// @brief 在指定窗口运行流程
				/// @param hwnd 窗口句柄
				/// @param flow 流程
				/// @return 是否运行成功，成功返回0，其余为错误代码
				///****************************************************************************/
				virtual QF::QERRID RunFlow(HWND hwnd, QF::LPQFlowAPI& flow) = 0;
				/****************************************************************************/
				/// @brief 设置模板的掩膜大小
				/// @param hwnd 操作的窗口句柄
				/// @param model 模板
				/// @return 是否运行成功，成功返回0，其余为错误代码
				///****************************************************************************/
				virtual QF::QERRID SetHModelMask(HWND hwnd, QF::LPQHShapeModelAPI& model) = 0;
				/****************************************************************************/
				/// @brief 获取窗口操作对像，拿到这个对像之后，在窗口没有关闭销毁前，免去句柄操作
				/// @param hwnd 窗口句柄
				/// @return 窗口操作对象
				///****************************************************************************/	
				virtual QF::LPQHWindowAPI GetQHWindow(HWND hwnd) = 0;
				/****************************************************************************/
				/// @brief 创建一个ROI对像原，不能直接使用，还有调用QHROIAPI对应的接口创建对应形状的ROI
				/// @return ROI对像原
				///****************************************************************************/
				virtual QF::LPQHROIAPI CreateROI()=0;


			private:

			};








































		}
	}
}
#endif // !WALI_INFRAVISIONIMPL_IVISION_H_
