#pragma once

#include "Func.h"
#include "DataStruct.h"
#include "SpeexDsp.h"
#if IsIcludWebRtc
#include "WebRtc.h"
#endif
#if IsIcludWebRtc3
#include "WebRtc3.h"
#endif
#if IsIcludSpeexWebRtcAec
#include "SpeexWebRtcAec.h"
#endif
#if IsIcludRNNoise
#include "RNNoise.h"
#endif
#if IsIcludSpeex
#include "Speex.h"
#endif
#if IsIcludAdoWavfm
#include "AdoWavfm.h"
#endif
#include "LibYUV.h"
#if IsIcludOpenH264
#include "OpenH264.h"
#endif
#if IsIcludMediaFile
#include "MediaFile.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct MediaPocsThrd MediaPocsThrd;
typedef struct OpenH264Encd OpenH264Encd;
typedef struct VdoInptThrd VdoInptThrd;

typedef struct VdoInpt //视频输入。
{
	MediaPocsThrd * m_MediaPocsThrdPt; //存放媒体处理线程的指针。

	int32_t m_IsUse; //存放是否使用视频输入，为0表示不使用，为非0表示要使用。
	int32_t m_IsInit; //存放是否初始化视频输入，为0表示未初始化，为非0表示已初始化。

	int32_t m_MaxSmplRate; //存放最大采样频率，取值范围为[1,60]，实际帧率以视频输入设备支持的为准。
	int32_t m_FrmWidth; //存放帧的宽度，单位为像素，只能为偶数。
	int32_t m_FrmHeight; //存放帧的高度，单位为像素，只能为偶数。
	size_t m_Yu12FrmLenByt; //存放Yu12格式帧的长度，单位为字节，为m_FrmWidth * m_FrmHeight * 3 / 2。
	int32_t m_SrcMaxSmplRate; //存放原始的最大采样频率，取值范围为[1,60]，为0表示自动选择。
	int32_t m_SrcFrmWidth; //存放原始帧的宽度，单位为像素，只能为偶数，为0表示自动选择。
	int32_t m_SrcFrmHeight; //存放原始帧的高度，单位为像素，只能为偶数，为0表示自动选择。

	int32_t m_UseWhatEncd; //存放使用什么编码器，为0表示Yu12原始数据，为1表示OpenH264编码器。

	struct //存放OpenH264编码器。
	{
		OpenH264Encd * m_Pt; //存放指针。
		int32_t m_VdoType; //存放视频类型，为0表示实时摄像头视频，为1表示实时屏幕内容视频，为2表示非实时摄像头视频，为3表示非实时屏幕内容视频，为4表示其他视频。
		int32_t m_EncdBitrate; //存放编码后比特率，单位为bps。
		int32_t m_BitrateCtrlMode; //存放比特率控制模式，为0表示质量优先模式，为1表示比特率优先模式，为2表示缓冲区优先模式，为3表示时间戳优先模式。
		int32_t m_IDRFrmIntvl; //存放IDR帧间隔帧数，单位为个帧，为0表示仅第一帧为IDR帧，为大于0表示每隔这么帧就至少有一个IDR帧。
		int32_t m_Cmplxt; //存放复杂度，复杂度越高压缩率不变、CPU使用率越高、画质越好，取值区间为[0,2]。
	} m_OpenH264Encd;

	struct //存放设备。
	{
		Vstr * m_NameVstrPt; //存放名称动态字符串的指针。
		IGraphBuilder * m_FilterGraphManagerPt; //存放过滤器图管理器的指针。
		IMediaEventEx * m_FilterGraphMediaEventPt; //存放过滤器图媒体事件器的指针。
		IMediaControl * m_FilterGraphMediaCtrlPt; //存放过滤器图媒体控制器的指针。
		int32_t m_Bgra8888SrcFrmWidth; //存放Bgra8888格式原始帧的宽度，单位为像素。
		int32_t m_Bgra8888SrcFrmHeight; //存放Bgra8888格式原始帧的高度，单位为像素。
		size_t m_Bgra8888SrcFrmLenByt; //存放Bgra8888格式原始帧的长度，单位为字节，为m_Dvc.m_Bgra8888SrcFrmWidth * m_Dvc.m_Bgra8888SrcFrmHeight * 4。
		int32_t m_Bgra8888SrcFrmIsCrop; //存放Bgra8888格式原始帧是否裁剪，为0表示不裁剪，为非0表示要裁剪。
		int32_t m_Bgra8888SrcFrmCropX; //存放Bgra8888格式原始帧裁剪区域左上角的横坐标，单位像素。
		int32_t m_Bgra8888SrcFrmCropY; //存放Bgra8888格式原始帧裁剪区域左上角的纵坐标，单位像素。
		int32_t m_Bgra8888SrcFrmCropWidth; //存放Bgra8888格式原始帧裁剪区域的宽度，单位像素。
		int32_t m_Bgra8888SrcFrmCropHeight; //存放Bgra8888格式原始帧裁剪区域的高度，单位像素。
		int32_t m_Bgra8888SrcFrmIsScale; //存放Bgra8888格式原始帧是否缩放，为0表示不缩放，为非0表示要缩放。
		int32_t m_Bgra8888SrcFrmScaleWidth; //存放Bgra8888格式原始帧缩放后的宽度，单位为像素，为m_FrmWidth。
		int32_t m_Bgra8888SrcFrmScaleHeight; //存放Bgra8888格式原始帧缩放后的高度，单位为像素，为m_FrmHeight。
		size_t m_Bgra8888SrcFrmScaleLenByt; //存放Bgra8888格式原始帧缩放后的长度，单位为字节，为m_Bgra8888SrcFrmScaleWidth * m_Bgra8888SrcFrmScaleHeight * 4。
		int32_t m_LastBgra8888SrcFrmScaleWidth; //存放上一次Bgra8888格式原始帧缩放后的宽度，单位为像素，用于判断视频输入帧的大小是否改变。
		int32_t m_LastBgra8888SrcFrmScaleHeight; //存放上一次Bgra8888格式原始帧缩放后的高度，单位为像素，用于判断视频输入帧的大小是否改变。
		HWND m_PrvwWndHdl; //存放预览窗口的句柄。
		int32_t m_IsBlack; //存放是否黑屏，为0表示有图像，为非0表示黑屏。
	} m_Dvc;
	
	typedef struct //存放Yu12格式结果帧的大小改变信息。
	{
		int32_t m_OldYu12RsltFrmWidth; //存放旧Yu12格式结果帧的宽度，单位为像素。
		int32_t m_OldYu12RsltFrmHeight; //存放旧Yu12格式结果帧的高度，单位为像素。
		int32_t m_NewYu12RsltFrmWidth; //存放新Yu12格式结果帧的宽度，单位为像素。
		int32_t m_NewYu12RsltFrmHeight; //存放新Yu12格式结果帧的高度，单位为像素。
	} Yu12RsltFrmSzChgInfo;
	typedef struct //存放帧。
	{
		uint8_t * m_Bgra8888SrcFrmPt; //存放Bgra8888格式原始帧的指针，宽度为m_Dvc.m_Bgra8888SrcFrmWidth，高度为m_Dvc.m_Bgra8888SrcFrmHeight，大小为m_Dvc.m_Bgra8888SrcFrmLenByt。
		uint8_t * m_Yu12RsltFrmPt; //存放Yu12格式结果帧的指针，宽度为m_FrmWidth，高度为m_FrmHeight，大小为m_Yu12FrmLenByt。
		Yu12RsltFrmSzChgInfo * m_Yu12RsltFrmSzChgInfoPt; //存放Yu12格式结果帧的大小改变信息的指针。
		uint8_t * m_EncdRsltFrmPt; //存放已编码格式结果帧的指针，大小为m_Yu12FrmLenByt。
		size_t m_EncdRsltFrmLenByt; //存放已编码格式结果帧的长度，单位为字节。
		uint64_t m_TimeStampMsec; //存放时间戳，单位为毫秒。
	} Frm;
	CQueueCls m_FrmCntnr; //存放帧容器。
	CQueueCls m_IdleFrmCntnr; //存放空闲帧容器。
	
	struct //存放线程。
	{
		int32_t m_IsInitThrdTmpVar; //存放是否初始化线程的临时变量。
		double m_LastFrmTickMsec; //存放上一个帧的嘀嗒钟，单位为毫秒。
		double m_FrmTimeStepMsec; //存放帧的时间步进，单位为毫秒。
		uint8_t * m_TmpFrm1Pt; //存放临时帧的指针。
		uint8_t * m_TmpFrm2Pt; //存放临时帧的指针。
		size_t m_TmpFrmSzByt; //存放临时帧的大小，单位为字节。
		size_t m_TmpFrmLenByt; //存放临时帧的长度，单位为字节。
		Frm * m_FrmPt; //存放帧的指针。
		size_t m_ElmTotal; //存放元素总数。
		uint64_t m_LastTickMsec; //存放上次的嘀嗒钟，单位为毫秒。
		uint64_t m_NowTickMsec; //存放本次的嘀嗒钟，单位为毫秒。

		VdoInptThrd * m_ThrdPt; //存放线程的指针。
	} m_Thrd;
} VdoInpt;

int VdoInptInit( VdoInpt * VdoInptPt );
void VdoInptDstoy( VdoInpt * VdoInptPt );

#ifdef __cplusplus
}
#endif
