#pragma once

#include "Func.h"
#include "DataStruct.h"
#include "Sokt.h"
#include "MediaPocsThrd.h"
#include "TkbkClnt.h"
#include "BdctClnt.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct ClntMediaPocsThrd //客户端媒体处理线程。
{
	MediaPocsThrd * m_MediaPocsThrdPt; //存放媒体处理线程的指针。

	typedef enum PktTyp //数据包类型。
	{
		PktTypTkbkIdx, //对讲索引包。
		PktTypTkbkMode, //对讲模式包。
		PktTypAdoFrm, //音频输入输出帧包。
		PktTypVdoFrm, //视频输入输出帧包。
		PktTypTstNtwkDly, //测试网络延迟包。
		PktTypTstNtwkDlyRply, //测试网络延迟应答包。
		PktTypExit, //退出包。
	} PktTyp;
	
	typedef enum TkbkMode //对讲模式。
	{
		TkbkModeNone = 0, //空。
		TkbkModeAdoInpt = 1, //音频输入。
		TkbkModeAdoOtpt = 2, //音频输出。
		TkbkModeVdoInpt = 4, //视频输入。
		TkbkModeVdoOtpt = 8, //视频输出。
		TkbkModeAdo = TkbkModeAdoInpt | TkbkModeAdoOtpt, //音频。
		TkbkModeVdo = TkbkModeVdoInpt | TkbkModeVdoOtpt, //视频。
		TkbkModeAdoVdo = TkbkModeAdo | TkbkModeVdo, //音视频。
		TkbkModeNoChg = TkbkModeVdoOtpt << 1, //不变。
	} TkbkMode;

	typedef enum CnctSts //连接状态。
	{
		CnctStsWait, //等待远端接受连接。
		CnctStsCnct, //已连接。
		CnctStsSrvrMaxCnct, //服务端达到最大连接数。
		CnctStsTmot, //超时未接收任何数据包。异常断开。
		CnctStsDsct, //已断开。
	} CnctSts;
	
	TkbkClnt m_TkbkClnt; //存放对讲客户端。
	BdctClnt m_BdctClnt; //存放广播客户端。
	
	int32_t m_MaxCnctTimes; //存放最大连接次数，取值区间为[1,2147483647]。
	int32_t m_IsReferRmtTkbkModeSetTkbkMode; //存放是否参考远端对讲模式来设置对讲模式，为1表示要参考，为0表示不参考。
	int32_t m_IsAutoRqirExit; //存放是否自动请求退出，为0表示手动，为1表示在对讲客户端的连接销毁且广播客户端销毁时自动请求退出。
	AudpSokt * m_AudpClntSoktPt; //存放本端高级Udp协议客户端套接字的指针。

	struct //线程。
	{
		Vstr * m_LclNodeAddrPt; //存放本地节点地址的指针。
		Vstr * m_LclNodePortPt; //存放本地节点端口的指针。
		Vstr * m_RmtNodeAddrPt; //存放远程节点地址的指针。
		Vstr * m_RmtNodePortPt; //存放远程节点端口的指针。

		int8_t * m_TmpBytePt; //存放临时数据的指针。
		size_t m_TmpByteSz; //存放临时数据大小。
	} m_Thrd;
	
	typedef enum ThrdMsgTyp //线程消息。
	{
		ThrdMsgTypSetNtwk, //设置网络。

		ThrdMsgTypTkbkClntRecvOtptFrmSetUseCntnr, //对讲客户端的接收输出帧设置要使用容器。
		ThrdMsgTypTkbkClntRecvOtptFrmSetUseAjb, //对讲客户端的接收输出帧设置要使用自适应抖动缓冲器。
		ThrdMsgTypTkbkClntSetIsTstNtwkDly, //对讲客户端设置是否测试网络延迟。
		ThrdMsgTypTkbkClntCnctInit, //对讲客户端的连接初始化。
		ThrdMsgTypTkbkClntCnctDstoy, //对讲客户端的连接销毁。
		ThrdMsgTypTkbkClntLclTkbkMode, //对讲客户端的本端对讲模式。
		ThrdMsgTypTkbkClntPttBtnDown, //对讲客户端的一键即按即通按钮按下。
		ThrdMsgTypTkbkClntPttBtnUp, //对讲客户端的一键即按即通按钮弹起。

		ThrdMsgTypBdctClntInit, //广播客户端初始化。
		ThrdMsgTypBdctClntDstoy, //广播客户端销毁。
		ThrdMsgTypBdctClntCnctInit, //广播客户端的连接初始化。
		ThrdMsgTypBdctClntCnctDstoy, //广播客户端的连接销毁。
		
		ThrdMsgTypUserMsgMinVal = 100, //用户消息的最小值。
	} ThrdMsgTyp;
	typedef struct
	{
		int32_t m_TkbkClntXfrMode;
		int32_t m_MaxCnctTimes;
		int32_t m_IsReferRmtTkbkModeSetTkbkMode;
		int32_t m_IsAutoRqirExit;
	} ThrdMsgSetNtwk;
	typedef struct
	{
	} ThrdMsgTkbkClntRecvOtptFrmSetUseCntnr;
	typedef struct
	{
		int32_t m_AAjbMinNeedBufFrmCnt;
		int32_t m_AAjbMaxNeedBufFrmCnt;
		int32_t m_AAjbMaxCntuLostFrmCnt;
		float m_AAjbAdaptSensitivity;
		
		int32_t m_VAjbMinNeedBufFrmCnt;
		int32_t m_VAjbMaxNeedBufFrmCnt;
		float m_VAjbAdaptSensitivity;
	} ThrdMsgTkbkClntRecvOtptFrmSetUseAjb;
	typedef struct
	{
		int32_t m_IsTstNtwkDly;
		uint64_t m_SendIntvlMsec;
	} ThrdMsgTkbkClntSetIsTstNtwkDly;
	typedef struct
	{
		int32_t m_IsTcpOrAudpPrtcl;
		Vstr * m_RmtNodeNameVstrPt;
		Vstr * m_RmtNodeSrvcVstrPt;
	} ThrdMsgTkbkClntCnctInit;
	typedef struct
	{
	} ThrdMsgTkbkClntCnctDstoy;
	typedef struct
	{
		int32_t m_LclTkbkMode;
	} ThrdMsgTkbkClntLclTkbkMode;
	typedef struct
	{
	} ThrdMsgTkbkClntPttBtnDown;
	typedef struct
	{
	} ThrdMsgTkbkClntPttBtnUp;
	typedef struct
	{
		int32_t m_CnctNumIsDecr;
		int32_t m_LclTkbkMode;
	} ThrdMsgBdctClntInit;
	typedef struct
	{
	} ThrdMsgBdctClntDstoy;
	typedef struct
	{
		int32_t m_IsTcpOrAudpPrtcl;
		Vstr * m_RmtNodeNameVstrPt;
		Vstr * m_RmtNodeSrvcVstrPt;
	} ThrdMsgBdctClntCnctInit;
	typedef struct
	{
		int32_t m_CnctNum;
	} ThrdMsgBdctClntCnctDstoy;
	typedef struct
	{
		uint8_t m_UserMsgArr[];
	} ThrdMsgUserMsg;

	//用户定义的相关回调函数。

	//存放用户数据的指针。注意：在C++的ClntMediaPocsThrdCls类中，本变量存放this指针，请勿修改。
	void * m_UserDataPt;
	
	//用户定义的初始化函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserInitFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt );
	ClntMediaPocsThrdUserInitFuncPt m_UserInitFuncPt;
	
	//用户定义的销毁函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserDstoyFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt );
	ClntMediaPocsThrdUserDstoyFuncPt m_UserDstoyFuncPt;
	
	//用户定义的处理函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserPocsFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt );
	ClntMediaPocsThrdUserPocsFuncPt m_UserPocsFuncPt;

	//用户定义的消息函数。
	typedef int( __cdecl * ClntMediaPocsThrdUserMsgFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, unsigned int MsgTyp, void * MsgParmPt, size_t MsgParmLenByt );
	ClntMediaPocsThrdUserMsgFuncPt m_UserMsgFuncPt;
	
	//用户定义的显示日志函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserShowLogFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * InfoVstrPt );
	ClntMediaPocsThrdUserShowLogFuncPt m_UserShowLogFuncPt;

	//用户定义的显示Toast函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserShowToastFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * InfoVstrPt );
	ClntMediaPocsThrdUserShowToastFuncPt m_UserShowToastFuncPt;
	
	//用户定义的振动函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserVibrateFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt );
	ClntMediaPocsThrdUserVibrateFuncPt m_UserVibrateFuncPt;
	
	//用户定义的音频输入设备改变函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserAdoInptDvcChgFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * AdoInptDvcNameVstrPt );
	ClntMediaPocsThrdUserAdoInptDvcChgFuncPt m_UserAdoInptDvcChgFuncPt;
	
	//用户定义的音频输出设备改变函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserAdoOtptDvcChgFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * AdoOtptDvcNameVstrPt );
	ClntMediaPocsThrdUserAdoOtptDvcChgFuncPt m_UserAdoOtptDvcChgFuncPt;

	//用户定义的视频输入设备改变函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserVdoInptDvcChgFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * VdoInptDvcNameVstrPt );
	ClntMediaPocsThrdUserVdoInptDvcChgFuncPt m_UserVdoInptDvcChgFuncPt;

	//用户定义的视频输入帧的大小改变函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserVdoInptFrmSzChgFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t OldYu12RsltFrmWidth, int32_t OldYu12RsltFrmHeight, int32_t NewYu12RsltFrmWidth, int32_t NewYu12RsltFrmHeight );
	ClntMediaPocsThrdUserVdoInptFrmSzChgFuncPt m_UserVdoInptFrmSzChgFuncPt;

	//用户定义的视频输出帧的大小改变函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserVdoOtptFrmSzChgFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t VdoOtptStrmIdx, int32_t OldYu12SrcFrmWidth, int32_t OldYu12SrcFrmHeight, int32_t NewYu12SrcFrmWidth, int32_t NewYu12SrcFrmHeight );
	ClntMediaPocsThrdUserVdoOtptFrmSzChgFuncPt m_UserVdoOtptFrmSzChgFuncPt;

	//用户定义的读取音视频输入帧函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserReadAdoVdoInptFrmFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt,
																			int16_t * AdoInptPcmSrcFrmPt, int16_t * AdoInptPcmRsltFrmPt, size_t AdoInptPcmFrmLenUnit, int32_t AdoInptPcmRsltFrmVoiceActSts,
																			uint8_t * AdoInptEncdRsltFrmPt, size_t AdoInptEncdRsltFrmLenByt, int32_t AdoInptEncdRsltFrmIsNeedTrans,
																			uint8_t * VdoInptBgra8888SrcFrmPt, int32_t VdoInptBgra8888SrcFrmWidth, int32_t VdoInptBgra8888SrcFrmHeight, size_t VdoInptBgra8888SrcFrmLenByt,
																			uint8_t * VdoInptYu12RsltFrmPt, int32_t VdoInptYu12RsltFrmWidth, int32_t VdoInptYu12RsltFrmHeight, size_t VdoInptYu12RsltFrmLenByt,
																			uint8_t * VdoInptEncdRsltFrmPt, size_t VdoInptEncdRsltFrmLenByt );
	ClntMediaPocsThrdUserReadAdoVdoInptFrmFuncPt m_UserReadAdoVdoInptFrmFuncPt;

	//用户定义的写入音频输出帧函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserWriteAdoOtptFrmFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t AdoOtptStrmIdx,
																		  int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
																		  uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmSzByt, size_t * AdoOtptEncdSrcFrmLenBytPt );
	ClntMediaPocsThrdUserWriteAdoOtptFrmFuncPt m_UserWriteAdoOtptFrmFuncPt;

	//用户定义的获取音频输出帧函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserGetAdoOtptFrmFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t AdoOtptStrmIdx,
																		int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
																		uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmLenByt );
	ClntMediaPocsThrdUserGetAdoOtptFrmFuncPt m_UserGetAdoOtptFrmFuncPt;

	//用户定义的写入视频输出帧函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserWriteVdoOtptFrmFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t VdoOtptStrmIdx,
																		  uint8_t * VdoOtptYu12SrcFrmPt, int32_t * VdoOtptYu12SrcFrmWidthPt, int32_t * VdoOtptYu12SrcFrmHeightPt,
																		  uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmSzByt, size_t * VdoOtptEncdSrcFrmLenBytPt );
	ClntMediaPocsThrdUserWriteVdoOtptFrmFuncPt m_UserWriteVdoOtptFrmFuncPt;

	//用户定义的获取视频输出帧函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserGetVdoOtptFrmFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t VdoOtptStrmIdx,
																		uint8_t * VdoOtptYu12SrcFrmPt, int32_t VdoOtptYu12SrcFrmWidth, int32_t VdoOtptYu12SrcFrmHeight,
																		uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmLenByt );
	ClntMediaPocsThrdUserGetVdoOtptFrmFuncPt m_UserGetVdoOtptFrmFuncPt;

	//用户定义的对讲客户端连接初始化函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntCnctInitFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt );
	ClntMediaPocsThrdUserTkbkClntCnctInitFuncPt m_UserTkbkClntCnctInitFuncPt;
	
	//用户定义的对讲客户端连接销毁函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntCnctDstoyFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt );
	ClntMediaPocsThrdUserTkbkClntCnctDstoyFuncPt m_UserTkbkClntCnctDstoyFuncPt;

	//用户定义的对讲客户端连接状态函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntCnctStsFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t CurCnctSts );
	ClntMediaPocsThrdUserTkbkClntCnctStsFuncPt m_UserTkbkClntCnctStsFuncPt;
	
	//用户定义的对讲客户端我的对讲索引函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntMyTkbkIdxFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t MyTkbkIdx );
	ClntMediaPocsThrdUserTkbkClntMyTkbkIdxFuncPt m_UserTkbkClntMyTkbkIdxFuncPt;

	//用户定义的对讲客户端设置本端对讲模式函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntSetLclTkbkModeFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t OldLclTkbkMode, int32_t NewLclTkbkMode );
	ClntMediaPocsThrdUserTkbkClntSetLclTkbkModeFuncPt m_UserTkbkClntSetLclTkbkModeFuncPt;
	
	//用户定义的对讲客户端对讲信息初始化函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntTkbkInfoInitFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, TkbkClnt::TkbkInfo * TkbkInfoPt );
	ClntMediaPocsThrdUserTkbkClntTkbkInfoInitFuncPt m_UserTkbkClntTkbkInfoInitFuncPt;
	
	//用户定义的对讲客户端对讲信息销毁函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntTkbkInfoDstoyFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, TkbkClnt::TkbkInfo * TkbkInfoPt );
	ClntMediaPocsThrdUserTkbkClntTkbkInfoDstoyFuncPt m_UserTkbkClntTkbkInfoDstoyFuncPt;
	
	//用户定义的对讲客户端对讲信息远端对讲模式函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntTkbkInfoRmtTkbkModeFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, TkbkClnt::TkbkInfo * TkbkInfoPt, int32_t OldRmtTkbkMode, int32_t NewRmtTkbkMode );
	ClntMediaPocsThrdUserTkbkClntTkbkInfoRmtTkbkModeFuncPt m_UserTkbkClntTkbkInfoRmtTkbkModeFuncPt;
	
	//用户定义的对讲客户端测试网络延迟函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserTkbkClntTstNtwkDlyFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, uint64_t NtwkDlyMsec );
	ClntMediaPocsThrdUserTkbkClntTstNtwkDlyFuncPt m_UserTkbkClntTstNtwkDlyFuncPt;

	//用户定义的广播客户端初始化函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserBdctClntInitFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt );
	ClntMediaPocsThrdUserBdctClntInitFuncPt m_UserBdctClntInitFuncPt;
	
	//用户定义的广播客户端销毁函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserBdctClntDstoyFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt );
	ClntMediaPocsThrdUserBdctClntDstoyFuncPt m_UserBdctClntDstoyFuncPt;
	
	//用户定义的广播客户端连接初始化函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserBdctClntCnctInitFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, BdctClnt::CnctInfo * CnctInfoPt, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt );
	ClntMediaPocsThrdUserBdctClntCnctInitFuncPt m_UserBdctClntCnctInitFuncPt;
	
	//用户定义的广播客户端连接销毁函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserBdctClntCnctDstoyFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, BdctClnt::CnctInfo * CnctInfoPt );
	ClntMediaPocsThrdUserBdctClntCnctDstoyFuncPt m_UserBdctClntCnctDstoyFuncPt;

	//用户定义的广播客户端连接状态函数。
	typedef void( __cdecl * ClntMediaPocsThrdUserBdctClntCnctStsFuncPt )( ClntMediaPocsThrd * ClntMediaPocsThrdPt, BdctClnt::CnctInfo * CnctInfoPt, int32_t CurCnctSts );
	ClntMediaPocsThrdUserBdctClntCnctStsFuncPt m_UserBdctClntCnctStsFuncPt;
} ClntMediaPocsThrd;
extern const char * const g_TkbkModeU8strArrPt[ 17 ];

__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdInit( ClntMediaPocsThrd * * ClntMediaPocsThrdPtPt, const void * LicnCodePt, void * UserDataPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserInitFuncPt UserInitFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserDstoyFuncPt UserDstoyFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserPocsFuncPt UserPocsFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserMsgFuncPt UserMsgFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserShowLogFuncPt UserShowLogFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserShowToastFuncPt UserShowToastFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserVibrateFuncPt UserVibrateFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserAdoInptDvcChgFuncPt UserAdoInptDvcChgFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserAdoOtptDvcChgFuncPt UserAdoOtptDvcChgFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserVdoInptDvcChgFuncPt UserVdoInptDvcChgFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserVdoInptFrmSzChgFuncPt UserVdoInptFrmSzChgFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserVdoOtptFrmSzChgFuncPt UserVdoOtptFrmSzChgFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserReadAdoVdoInptFrmFuncPt UserReadAdoVdoInptFrmFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserWriteAdoOtptFrmFuncPt UserWriteAdoOtptFrmFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserGetAdoOtptFrmFuncPt UserGetAdoOtptFrmFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserWriteVdoOtptFrmFuncPt UserWriteVdoOtptFrmFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserGetVdoOtptFrmFuncPt UserGetVdoOtptFrmFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntCnctInitFuncPt UserTkbkClntCnctInitFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntCnctDstoyFuncPt UserTkbkClntCnctDstoyFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntCnctStsFuncPt UserTkbkClntCnctStsFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntMyTkbkIdxFuncPt UserTkbkClntMyTkbkIdxFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntSetLclTkbkModeFuncPt UserTkbkClntSetLclTkbkModeFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntTkbkInfoInitFuncPt UserTkbkClntTkbkInfoInitFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntTkbkInfoDstoyFuncPt UserTkbkClntTkbkInfoDstoyFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntTkbkInfoRmtTkbkModeFuncPt UserTkbkClntTkbkInfoRmtTkbkModeFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserTkbkClntTstNtwkDlyFuncPt UserTkbkClntTstNtwkDlyFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserBdctClntInitFuncPt UserBdctClntInitFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserBdctClntDstoyFuncPt UserBdctClntDstoyFuncPt,
													ClntMediaPocsThrd::ClntMediaPocsThrdUserBdctClntCnctInitFuncPt UserBdctClntCnctInitFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserBdctClntCnctDstoyFuncPt UserBdctClntCnctDstoyFuncPt, ClntMediaPocsThrd::ClntMediaPocsThrdUserBdctClntCnctStsFuncPt UserBdctClntCnctStsFuncPt,
													Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * ErrInfoVstrPt );

__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdSetNtwk( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t TkbkClntXfrMode, int32_t MaxCnctTimes, int32_t IsReferRmtTkbkModeSetTkbkMode, int32_t IsAutoRqirExit, Vstr * ErrInfoVstrPt );

__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdTkbkClntRecvOtptFrmSetUseCntnr( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdTkbkClntRecvOtptFrmSetUseAjb( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t AAjbMinNeedBufFrmCnt, int32_t AAjbMaxNeedBufFrmCnt, int32_t AAjbMaxCntuLostFrmCnt, float AAjbAdaptSensitivity, int32_t VAjbMinNeedBufFrmCnt, int32_t VAjbMaxNeedBufFrmCnt, float VAjbAdaptSensitivity, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdTkbkClntSetIsTstNtwkDly( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t IsTstNtwkDly, uint64_t SendIntvlMsec, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdTkbkClntCnctInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdTkbkClntCnctDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdTkbkClntSetLclTkbkMode( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t LclTkbkMode, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdTkbkClntPttBtnDown( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdTkbkClntPttBtnUp( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt );

__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdBdctClntInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t CnctNumIsDecr, int32_t LclTkbkMode, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdBdctClntDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdBdctClntCnctInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt, Vstr * ErrInfoVstrPt );
__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdBdctClntCnctDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t CnctNum, Vstr * ErrInfoVstrPt );

__WNDADOVDOTKBK_DLLAPI__ int ClntMediaPocsThrdSendUserMsg( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, unsigned int MsgTyp, void * UserMsgParmPt, size_t UserMsgParmLenByt, Vstr * ErrInfoVstrPt );

void ClntMediaPocsThrdIsAutoRqirExit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * ErrInfoVstrPt );
void ClntMediaPocsThrdSetTkbkMode( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int SetMode );

void ClntMediaPocsThrdUserInit( MediaPocsThrd * MediaPocsThrdPt );
void ClntMediaPocsThrdUserDstoy( MediaPocsThrd * MediaPocsThrdPt );
void ClntMediaPocsThrdUserPocs( MediaPocsThrd * MediaPocsThrdPt );
int ClntMediaPocsThrdUserMsg( MediaPocsThrd * MediaPocsThrdPt, unsigned int MsgTyp, void * MsgParmPt, size_t MsgParmLenByt );
void ClntMediaPocsThrdUserShowLog( MediaPocsThrd * MediaPocsThrdPt, Vstr * InfoVstrPt );
void ClntMediaPocsThrdUserShowToast( MediaPocsThrd * MediaPocsThrdPt, Vstr * InfoVstrPt );
void ClntMediaPocsThrdUserVibrate( MediaPocsThrd * MediaPocsThrdPt );
void ClntMediaPocsThrdUserAdoInptDvcChg( MediaPocsThrd * MediaPocsThrdPt, Vstr * AdoInptDvcNameVstrPt );
void ClntMediaPocsThrdUserAdoOtptDvcChg( MediaPocsThrd * MediaPocsThrdPt, Vstr * AdoOtptDvcNameVstrPt );
void ClntMediaPocsThrdUserVdoInptDvcChg( MediaPocsThrd * MediaPocsThrdPt, Vstr * VdoInptDvcNameVstrPt );
void ClntMediaPocsThrdUserVdoInptFrmSzChg( MediaPocsThrd * MediaPocsThrdPt, int32_t OldYu12RsltFrmWidth, int32_t OldYu12RsltFrmHeight, int32_t NewYu12RsltFrmWidth, int32_t NewYu12RsltFrmHeight );
void ClntMediaPocsThrdUserVdoOtptFrmSzChg( MediaPocsThrd * MediaPocsThrdPt, int32_t VdoOtptStrmIdx, int32_t OldYu12SrcFrmWidth, int32_t OldYu12SrcFrmHeight, int32_t NewYu12SrcFrmWidth, int32_t NewYu12SrcFrmHeight );
void ClntMediaPocsThrdUserReadAdoVdoInptFrm( MediaPocsThrd * MediaPocsThrdPt,
											 int16_t * AdoInptPcmSrcFrmPt, int16_t * AdoInptPcmRsltFrmPt, size_t AdoInptPcmFrmLenUnit, int32_t AdoInptPcmRsltFrmVoiceActSts,
											 uint8_t * AdoInptEncdRsltFrmPt, size_t AdoInptEncdRsltFrmLenByt, int32_t AdoInptEncdRsltFrmIsNeedTrans,
											 uint8_t * VdoInptBgra8888SrcFrmPt, int32_t VdoInptBgra8888SrcFrmWidth, int32_t VdoInptBgra8888SrcFrmHeight, size_t VdoInptBgra8888SrcFrmLenByt,
											 uint8_t * VdoInptYu12RsltFrmPt, int32_t VdoInptYu12RsltFrmWidth, int32_t VdoInptYu12RsltFrmHeight, size_t VdoInptYu12RsltFrmLenByt,
											 uint8_t * VdoInptEncdRsltFrmPt, size_t VdoInptEncdRsltFrmLenByt );
void ClntMediaPocsThrdUserWriteAdoOtptFrm( MediaPocsThrd * MediaPocsThrdPt, int32_t AdoOtptStrmIdx,
										   int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
										   uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmSzByt, size_t * AdoOtptEncdSrcFrmLenBytPt );
void ClntMediaPocsThrdUserGetAdoOtptFrm( MediaPocsThrd * MediaPocsThrdPt, int32_t AdoOtptStrmIdx,
										 int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
										 uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmLenByt );
void ClntMediaPocsThrdUserWriteVdoOtptFrm( MediaPocsThrd * MediaPocsThrdPt, int32_t VdoOtptStrmIdx,
										   uint8_t * VdoOtptYu12SrcFrmPt, int32_t * VdoOtptYu12SrcFrmWidthPt, int32_t * VdoOtptYu12SrcFrmHeightPt,
										   uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmSzByt, size_t * VdoOtptEncdSrcFrmLenBytPt );
void ClntMediaPocsThrdUserGetVdoOtptFrm( MediaPocsThrd * MediaPocsThrdPt, int32_t VdoOtptStrmIdx,
										 uint8_t * VdoOtptYu12SrcFrmPt, int32_t VdoOtptYu12SrcFrmWidth, int32_t VdoOtptYu12SrcFrmHeight,
										 uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmLenByt );

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
class ClntMediaPocsThrdCls
{
public:
	ClntMediaPocsThrd * m_ClntMediaPocsThrdPt;
	MediaPocsThrdCls * m_MediaPocsThrdClsPt;

	ClntMediaPocsThrdCls() { m_ClntMediaPocsThrdPt = NULL; m_MediaPocsThrdClsPt = NULL; }
	~ClntMediaPocsThrdCls() { Dstoy( NULL ); }
	
	//用户定义的初始化函数。
	virtual void UserInit() = 0;
	
	//用户定义的销毁函数。
	virtual void UserDstoy() = 0;
	
	//用户定义的处理函数。
	virtual void UserPocs() = 0;

	//用户定义的消息函数。
	virtual int UserMsg( unsigned int MsgTyp, void * MsgParmPt, size_t MsgParmLenByt ) = 0;
	
	//用户定义的显示日志函数。
	virtual void UserShowLog( Vstr * InfoVstrPt ) = 0;

	//用户定义的显示Toast函数。
	virtual void UserShowToast( Vstr * InfoVstrPt ) = 0;
	
	//用户定义的振动函数。
	virtual void UserVibrate() = 0;

	//用户定义的音频输入设备改变函数。
	virtual void UserAdoInptDvcChg( Vstr * AdoInptDvcNameVstrPt ) = 0;
	
	//用户定义的音频输出设备改变函数。
	virtual void UserAdoOtptDvcChg( Vstr * AdoOtptDvcNameVstrPt ) = 0;
	
	//用户定义的视频输入设备改变函数。
	virtual void UserVdoInptDvcChg( Vstr * VdoInptDvcNameVstrPt ) = 0;
	
	//用户定义的视频输入帧的大小改变函数。
	virtual void UserVdoInptFrmSzChg( int32_t OldYu12RsltFrmWidth, int32_t OldYu12RsltFrmHeight, int32_t NewYu12RsltFrmWidth, int32_t NewYu12RsltFrmHeight ) = 0;

	//用户定义的视频输出帧的大小改变函数。
	virtual void UserVdoOtptFrmSzChg( int32_t VdoOtptStrmIdx, int32_t OldYu12SrcFrmWidth, int32_t OldYu12SrcFrmHeight, int32_t NewYu12SrcFrmWidth, int32_t NewYu12SrcFrmHeight ) = 0;

	//用户定义的读取音视频输入帧函数。
	virtual void UserReadAdoVdoInptFrm( int16_t * AdoInptPcmSrcFrmPt, int16_t * AdoInptPcmRsltFrmPt, size_t AdoInptPcmFrmLenUnit, int32_t AdoInptPcmRsltFrmVoiceActSts,
										uint8_t * AdoInptEncdRsltFrmPt, size_t AdoInptEncdRsltFrmLenByt, int32_t AdoInptEncdRsltFrmIsNeedTrans,
										uint8_t * VdoInptBgra8888SrcFrmPt, int32_t VdoInptBgra8888SrcFrmWidth, int32_t VdoInptBgra8888SrcFrmHeight, size_t VdoInptBgra8888SrcFrmLenByt,
										uint8_t * VdoInptYu12RsltFrmPt, int32_t VdoInptYu12RsltFrmWidth, int32_t VdoInptYu12RsltFrmHeight, size_t VdoInptYu12RsltFrmLenByt,
										uint8_t * VdoInptEncdRsltFrmPt, size_t VdoInptEncdRsltFrmLenByt ) = 0;

	//用户定义的写入音频输出帧函数。
	virtual void UserWriteAdoOtptFrm( int32_t AdoOtptStrmIdx,
									  int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
									  uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmSzByt, size_t * AdoOtptEncdSrcFrmLenBytPt ) = 0;

	//用户定义的获取音频输出帧函数。
	virtual void UserGetAdoOtptFrm( int32_t AdoOtptStrmIdx,
									int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
									uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmLenByt ) = 0;

	//用户定义的写入视频输出帧函数。
	virtual void UserWriteVdoOtptFrm( int32_t VdoOtptStrmIdx,
									  uint8_t * VdoOtptYu12SrcFrmPt, int32_t * VdoOtptYu12SrcFrmWidthPt, int32_t * VdoOtptYu12SrcFrmHeightPt,
									  uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmSzByt, size_t * VdoOtptEncdSrcFrmLenBytPt ) = 0;

	//用户定义的获取视频输出帧函数。
	virtual void UserGetVdoOtptFrm( int32_t VdoOtptStrmIdx,
									uint8_t * VdoOtptYu12SrcFrmPt, int32_t VdoOtptYu12SrcFrmWidth, int32_t VdoOtptYu12SrcFrmHeight,
									uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmLenByt ) = 0;

	//用户定义的对讲客户端连接初始化函数。
	virtual void UserTkbkClntCnctInit( int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt ) = 0;
	
	//用户定义的对讲客户端连接销毁函数。
	virtual void UserTkbkClntCnctDstoy() = 0;
	
	//用户定义的对讲客户端连接状态函数。
	virtual void UserTkbkClntCnctSts( int32_t CurCnctSts ) = 0;
	
	//用户定义的对讲客户端我的对讲索引函数。
	virtual void UserTkbkClntMyTkbkIdx( int32_t MyTkbkIdx ) = 0;
	
	//用户定义的对讲客户端设置本端对讲模式函数。
	virtual void UserTkbkClntSetLclTkbkMode( int32_t OldLclTkbkMode, int32_t NewLclTkbkMode ) = 0;
	
	//用户定义的对讲客户端对讲信息初始化函数。
	virtual void UserTkbkClntTkbkInfoInit( TkbkClnt::TkbkInfo * TkbkInfoPt ) = 0;
	
	//用户定义的对讲客户端对讲信息销毁函数。
	virtual void UserTkbkClntTkbkInfoDstoy( TkbkClnt::TkbkInfo * TkbkInfoPt ) = 0;
	
	//用户定义的对讲客户端对讲信息远端对讲模式函数。
	virtual void UserTkbkClntTkbkInfoRmtTkbkMode( TkbkClnt::TkbkInfo * TkbkInfoPt, int32_t OldRmtTkbkMode, int32_t NewRmtTkbkMode ) = 0;
	
	//用户定义的对讲客户端测试网络延迟函数。
	virtual void UserTkbkClntTstNtwkDly( uint64_t NtwkDlyMsec ) = 0;

	//用户定义的广播客户端初始化函数。
	virtual void UserBdctClntInit() = 0;

	//用户定义的广播客户端销毁函数。
	virtual void UserBdctClntDstoy() = 0;
	
	//用户定义的广播客户端连接初始化函数。
	virtual void UserBdctClntCnctInit( BdctClnt::CnctInfo * CnctInfoPt, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt ) = 0;
	
	//用户定义的广播客户端连接销毁函数。
	virtual void UserBdctClntCnctDstoy( BdctClnt::CnctInfo * CnctInfoPt ) = 0;
	
	//用户定义的广播客户端连接状态函数。
	virtual void UserBdctClntCnctSts( BdctClnt::CnctInfo * CnctInfoPt, int32_t CurCnctSts ) = 0;
	
	int Init( const void * LicnCodePt, Vstr * ErrInfoVstrPt );
	int Dstoy( Vstr * ErrInfoVstrPt ) { int p_Rslt = ClntMediaPocsThrdDstoy( m_ClntMediaPocsThrdPt, ErrInfoVstrPt ); m_ClntMediaPocsThrdPt = NULL; m_MediaPocsThrdClsPt = NULL; return p_Rslt; }
	
	int SetNtwk( int IsBlockWait, int32_t TkbkClntXfrMode, int32_t MaxCnctTimes, int32_t IsReferRmtTkbkModeSetTkbkMode, int32_t IsAutoRqirExit, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdSetNtwk( m_ClntMediaPocsThrdPt, IsBlockWait, TkbkClntXfrMode, MaxCnctTimes, IsReferRmtTkbkModeSetTkbkMode, IsAutoRqirExit, ErrInfoVstrPt ); }

	int TkbkClntRecvOtptFrmSetUseCntnr( int IsBlockWait, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdTkbkClntRecvOtptFrmSetUseCntnr( m_ClntMediaPocsThrdPt, IsBlockWait, ErrInfoVstrPt ); }
	int TkbkClntRecvOtptFrmSetUseAjb( int IsBlockWait, int32_t AAjbMinNeedBufFrmCnt, int32_t AAjbMaxNeedBufFrmCnt, int32_t AAjbMaxCntuLostFrmCnt, float AAjbAdaptSensitivity, int32_t VAjbMinNeedBufFrmCnt, int32_t VAjbMaxNeedBufFrmCnt, float VAjbAdaptSensitivity, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdTkbkClntRecvOtptFrmSetUseAjb( m_ClntMediaPocsThrdPt, IsBlockWait, AAjbMinNeedBufFrmCnt, AAjbMaxNeedBufFrmCnt, AAjbMaxCntuLostFrmCnt, AAjbAdaptSensitivity, VAjbMinNeedBufFrmCnt, VAjbMaxNeedBufFrmCnt, VAjbAdaptSensitivity, ErrInfoVstrPt ); }
	int TkbkClntSetIsTstNtwkDly( int IsBlockWait, int32_t IsTstNtwkDly, uint64_t SendIntvlMsec, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdTkbkClntSetIsTstNtwkDly( m_ClntMediaPocsThrdPt, IsBlockWait, IsTstNtwkDly, SendIntvlMsec, ErrInfoVstrPt ); }
	int TkbkClntCnctInit( int IsBlockWait, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdTkbkClntCnctInit( m_ClntMediaPocsThrdPt, IsBlockWait, IsTcpOrAudpPrtcl, RmtNodeNameVstrPt, RmtNodeSrvcVstrPt, ErrInfoVstrPt ); }
	int TkbkClntCnctDstoy( int IsBlockWait, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdTkbkClntCnctDstoy( m_ClntMediaPocsThrdPt, IsBlockWait, ErrInfoVstrPt ); }
	int TkbkClntSetLclTkbkMode( int IsBlockWait, int32_t LclTkbkMode, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdTkbkClntSetLclTkbkMode( m_ClntMediaPocsThrdPt, IsBlockWait, LclTkbkMode, ErrInfoVstrPt ); }
	int TkbkClntPttBtnDown( int IsBlockWait, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdTkbkClntPttBtnDown( m_ClntMediaPocsThrdPt, IsBlockWait, ErrInfoVstrPt ); }
	int TkbkClntPttBtnUp( int IsBlockWait, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdTkbkClntPttBtnUp( m_ClntMediaPocsThrdPt, IsBlockWait, ErrInfoVstrPt ); }
	
	int BdctClntInit( int IsBlockWait, int32_t CnctNumIsDecr, int32_t LclTkbkMode, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdBdctClntInit( m_ClntMediaPocsThrdPt, IsBlockWait, CnctNumIsDecr, LclTkbkMode, ErrInfoVstrPt ); }
	int BdctClntDstoy( int IsBlockWait, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdBdctClntDstoy( m_ClntMediaPocsThrdPt, IsBlockWait, ErrInfoVstrPt ); }
	int BdctClntCnctInit( int IsBlockWait, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdBdctClntCnctInit( m_ClntMediaPocsThrdPt, IsBlockWait, IsTcpOrAudpPrtcl, RmtNodeNameVstrPt, RmtNodeSrvcVstrPt, ErrInfoVstrPt ); }
	int BdctClntCnctDstoy( int IsBlockWait, int32_t CnctNum, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdBdctClntCnctDstoy( m_ClntMediaPocsThrdPt, IsBlockWait, CnctNum, ErrInfoVstrPt ); }

	int SendUserMsg( int IsBlockWait, unsigned int MsgTyp, void * UserMsgParmPt, size_t UserMsgParmLenByt, Vstr * ErrInfoVstrPt ) { return ClntMediaPocsThrdSendUserMsg( m_ClntMediaPocsThrdPt, IsBlockWait, MsgTyp, UserMsgParmPt, UserMsgParmLenByt, ErrInfoVstrPt ); }
};
#endif
