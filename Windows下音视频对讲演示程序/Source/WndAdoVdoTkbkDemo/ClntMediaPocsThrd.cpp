#include "ClntMediaPocsThrd.h"

const char * const g_TkbkModeU8strArrPt[ 17 ] = {
	"挂起", //0：挂起。
	"音入", //1：音频输入。
	"音出", //2：音频输出。
	"音入出", //3：音频输入、音频输出。
	"视入", //4：视频输入。
	"音入视入", //5：音频输入、视频输入。
	"音出视入", //6：音频输出、视频输入。
	"音入出视入", //7：音频输入、音频输出、视频输入。
	"视出", //8：视频输出。
	"音入视出", //9：音频输入、视频输出。
	"音出视出", //10：音频输出、视频输出。
	"音入出视出", //11：音频输入、音频输出、视频输出。
	"视入出", //12：视频输入、视频输出。
	"音入视入出", //13：音频输入、视频输入、视频输出。
	"音出视入出", //14：音频输出、视频输入、视频输出。
	"音入出视入出", //15：音频输入、音频输出、视频输入、视频输出。
	"不变", //16：不变。
};

//客户端媒体处理线程初始化。
int ClntMediaPocsThrdInit( ClntMediaPocsThrd * * ClntMediaPocsThrdPtPt, const void * LicnCodePt, void * UserDataPt,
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
						   Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = NULL; //存放客户端媒体处理线程的指针。

	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPtPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针的指针不正确。" ), , );
		goto Out;
	}
	
	//创建并清空客户端媒体处理线程内存块。
	p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )calloc( 1, sizeof( ClntMediaPocsThrd ) );
	if( p_ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "创建并清空客户端媒体处理线程内存块失败。" ), , );
		goto Out;
	}
	
	//初始化媒体处理线程。
	if( MediaPocsThrdInit( &p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt, LicnCodePt, p_ClntMediaPocsThrdPt,
						   ClntMediaPocsThrdUserInit, ClntMediaPocsThrdUserDstoy,
						   ClntMediaPocsThrdUserPocs, ClntMediaPocsThrdUserMsg,
						   ClntMediaPocsThrdUserShowLog, ClntMediaPocsThrdUserShowToast, ClntMediaPocsThrdUserVibrate,
						   ClntMediaPocsThrdUserAdoInptDvcChg, ClntMediaPocsThrdUserAdoOtptDvcChg, ClntMediaPocsThrdUserVdoInptDvcChg, ClntMediaPocsThrdUserVdoInptFrmSzChg, ClntMediaPocsThrdUserVdoOtptFrmSzChg,
						   ClntMediaPocsThrdUserReadAdoVdoInptFrm,
						   ClntMediaPocsThrdUserWriteAdoOtptFrm, ClntMediaPocsThrdUserGetAdoOtptFrm,
						   ClntMediaPocsThrdUserWriteVdoOtptFrm, ClntMediaPocsThrdUserGetVdoOtptFrm, ErrInfoVstrPt ) )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "初始化媒体处理线程失败。原因：" ) );
		goto Out;
	}

	//初始化对讲客户端。
	p_ClntMediaPocsThrdPt->m_TkbkClnt.m_ClntMediaPocsThrdPt = p_ClntMediaPocsThrdPt;
	if( CQueueInit( &p_ClntMediaPocsThrdPt->m_TkbkClnt.m_TkbkInfoCntnrPt, sizeof( TkbkClnt::TkbkInfo ), 1, BufAutoExtdMethFreeNumber, 1, SIZE_MAX, ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "初始化对讲客户端的对讲信息容器失败。原因" ) );
		goto Out;
	}
	p_ClntMediaPocsThrdPt->m_TkbkClnt.m_TkbkInfoCurMaxNum = -1; //设置对讲信息的当前最大序号。
	p_ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode = ClntMediaPocsThrd::TkbkModeNone; //设置本端对讲模式为挂起。

	//初始化广播客户端。
	p_ClntMediaPocsThrdPt->m_BdctClnt.m_ClntMediaPocsThrdPt = p_ClntMediaPocsThrdPt;
	if( CQueueInit( &p_ClntMediaPocsThrdPt->m_BdctClnt.m_CnctInfoCntnrPt, sizeof( BdctClnt::CnctInfo ), 1, BufAutoExtdMethFreeNumber, 1, SIZE_MAX, ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "初始化广播客户端的连接信息容器失败。原因" ) );
		goto Out;
	}
	p_ClntMediaPocsThrdPt->m_BdctClnt.m_CnctInfoCurMaxNum = -1; //设置连接信息的当前最大序号。
	p_ClntMediaPocsThrdPt->m_BdctClnt.m_LclTkbkMode = ClntMediaPocsThrd::TkbkModeNone; //设置本端对讲模式为挂起。
	p_ClntMediaPocsThrdPt->m_BdctClnt.m_LastSendAdoInptFrmIsAct = 0; //设置最后发送的一个音频输入帧为无语音活动。
	p_ClntMediaPocsThrdPt->m_BdctClnt.m_LastSendAdoInptFrmTimeStamp = 0 - 1; //设置最后发送音频输入帧的时间戳为0的前一个，因为第一次发送音频输入帧时会递增一个步进。
	p_ClntMediaPocsThrdPt->m_BdctClnt.m_LastSendVdoInptFrmTimeStamp = 0 - 1; //设置最后发送视频输入帧的时间戳为0的前一个，因为第一次发送视频输入帧时会递增一个步进。

	//初始化客户端媒体处理线程。
	if( VstrInit( &p_ClntMediaPocsThrdPt->m_Thrd.m_LclNodeAddrPt, , INET6_ADDRSTRLEN,  ) != 0 )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "创建本端节点地址动态字符串失败。原因：内存不足。" ), , );
		goto Out;
	}
	if( VstrInit( &p_ClntMediaPocsThrdPt->m_Thrd.m_LclNodePortPt, , 6,  ) != 0 )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "创建本端节点端口动态字符串失败。原因：内存不足。" ), , );
		goto Out;
	}
	if( VstrInit( &p_ClntMediaPocsThrdPt->m_Thrd.m_RmtNodeAddrPt, , INET6_ADDRSTRLEN,  ) != 0 )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "创建远端节点地址动态字符串失败。原因：内存不足。" ), , );
		goto Out;
	}
	if( VstrInit( &p_ClntMediaPocsThrdPt->m_Thrd.m_RmtNodePortPt, , 6,  ) != 0 )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "创建远端节点端口动态字符串失败。原因：内存不足。" ), , );
		goto Out;
	}
	if( p_ClntMediaPocsThrdPt->m_Thrd.m_TmpBytePt == NULL )
	{
		p_ClntMediaPocsThrdPt->m_Thrd.m_TmpBytePt = ( int8_t * )malloc( 1024 * 1024 * 4 ); //创建临时数据的内存块。
		if( p_ClntMediaPocsThrdPt->m_Thrd.m_TmpBytePt == NULL )
		{
			VstrCpy( ErrInfoVstrPt, Cu8vstr( "创建临时数据的内存块失败。" ), , );
			goto Out;
		}
		p_ClntMediaPocsThrdPt->m_Thrd.m_TmpByteSz = 1024 * 1024 * 4; //设置临时数据大小。
	}
	
	p_ClntMediaPocsThrdPt->m_UserDataPt = UserDataPt; //设置用户数据的指针。
	
	p_ClntMediaPocsThrdPt->m_UserInitFuncPt = UserInitFuncPt; //设置用户定义的初始化函数的指针。
	p_ClntMediaPocsThrdPt->m_UserDstoyFuncPt = UserDstoyFuncPt; //设置用户定义的销毁函数的指针。
	
	p_ClntMediaPocsThrdPt->m_UserPocsFuncPt = UserPocsFuncPt; //设置用户定义的处理函数的指针。
	p_ClntMediaPocsThrdPt->m_UserMsgFuncPt = UserMsgFuncPt; //设置用户定义的消息函数的指针。
	p_ClntMediaPocsThrdPt->m_UserAdoInptDvcChgFuncPt = UserAdoInptDvcChgFuncPt; //设置用户定义的音频输入设备改变函数的指针。
	p_ClntMediaPocsThrdPt->m_UserAdoOtptDvcChgFuncPt = UserAdoOtptDvcChgFuncPt; //设置用户定义的音频输出设备改变函数的指针。
	p_ClntMediaPocsThrdPt->m_UserVdoInptDvcChgFuncPt = UserVdoInptDvcChgFuncPt; //设置用户定义的视频输入设备改变函数的指针。
	p_ClntMediaPocsThrdPt->m_UserVdoInptFrmSzChgFuncPt = UserVdoInptFrmSzChgFuncPt; //设置用户定义的视频输入帧的大小改变函数的指针。
	p_ClntMediaPocsThrdPt->m_UserVdoOtptFrmSzChgFuncPt = UserVdoOtptFrmSzChgFuncPt; //设置用户定义的视频输出帧的大小改变函数的指针。
	
	p_ClntMediaPocsThrdPt->m_UserReadAdoVdoInptFrmFuncPt = UserReadAdoVdoInptFrmFuncPt; //设置用户定义的读取音视频输入帧函数的指针。

	p_ClntMediaPocsThrdPt->m_UserWriteAdoOtptFrmFuncPt = UserWriteAdoOtptFrmFuncPt; //设置用户定义的写入音频输出帧函数的指针。
	p_ClntMediaPocsThrdPt->m_UserGetAdoOtptFrmFuncPt = UserGetAdoOtptFrmFuncPt; //设置用户定义的获取音频输出帧函数的指针。

	p_ClntMediaPocsThrdPt->m_UserWriteVdoOtptFrmFuncPt = UserWriteVdoOtptFrmFuncPt; //设置用户定义的写入视频输出帧函数的指针。
	p_ClntMediaPocsThrdPt->m_UserGetVdoOtptFrmFuncPt = UserGetVdoOtptFrmFuncPt; //设置用户定义的获取视频输出帧函数的指针。

	p_ClntMediaPocsThrdPt->m_UserShowLogFuncPt = UserShowLogFuncPt; //设置用户定义的显示日志函数的指针。
	p_ClntMediaPocsThrdPt->m_UserShowToastFuncPt = UserShowToastFuncPt; //设置用户定义的显示Toast函数的指针。
	p_ClntMediaPocsThrdPt->m_UserVibrateFuncPt = UserVibrateFuncPt; //设置用户定义的振动函数的指针。
	
	p_ClntMediaPocsThrdPt->m_UserTkbkClntCnctInitFuncPt = UserTkbkClntCnctInitFuncPt; //设置用户定义的对讲客户端连接初始化函数的指针。
	p_ClntMediaPocsThrdPt->m_UserTkbkClntCnctDstoyFuncPt = UserTkbkClntCnctDstoyFuncPt; //设置用户定义的对讲客户端连接销毁函数的指针。
	p_ClntMediaPocsThrdPt->m_UserTkbkClntCnctStsFuncPt = UserTkbkClntCnctStsFuncPt; //设置用户定义的对讲客户端连接状态函数的指针。
	p_ClntMediaPocsThrdPt->m_UserTkbkClntMyTkbkIdxFuncPt = UserTkbkClntMyTkbkIdxFuncPt; //设置用户定义的对讲客户端我的对讲索引函数的指针。
	p_ClntMediaPocsThrdPt->m_UserTkbkClntSetLclTkbkModeFuncPt = UserTkbkClntSetLclTkbkModeFuncPt; //设置用户定义的对讲客户端设置本端对讲模式函数的指针。

	p_ClntMediaPocsThrdPt->m_UserTkbkClntTkbkInfoInitFuncPt = UserTkbkClntTkbkInfoInitFuncPt; //设置用户定义的对讲客户端对讲信息初始化函数的指针。
	p_ClntMediaPocsThrdPt->m_UserTkbkClntTkbkInfoDstoyFuncPt = UserTkbkClntTkbkInfoDstoyFuncPt; //设置用户定义的对讲客户端对讲信息销毁函数的指针。
	p_ClntMediaPocsThrdPt->m_UserTkbkClntTkbkInfoRmtTkbkModeFuncPt = UserTkbkClntTkbkInfoRmtTkbkModeFuncPt; //设置用户定义的对讲客户端对讲信息远端对讲模式函数的指针。
	p_ClntMediaPocsThrdPt->m_UserTkbkClntTstNtwkDlyFuncPt = UserTkbkClntTstNtwkDlyFuncPt; //设置用户定义的对讲客户端测试网络延迟函数的指针。

	p_ClntMediaPocsThrdPt->m_UserBdctClntInitFuncPt = UserBdctClntInitFuncPt; //设置用户定义的广播客户端初始化函数的指针。
	p_ClntMediaPocsThrdPt->m_UserBdctClntDstoyFuncPt = UserBdctClntDstoyFuncPt; //设置用户定义的广播客户端销毁函数的指针。
	p_ClntMediaPocsThrdPt->m_UserBdctClntCnctInitFuncPt = UserBdctClntCnctInitFuncPt; //设置用户定义的广播客户端连接初始化函数的指针。
	p_ClntMediaPocsThrdPt->m_UserBdctClntCnctDstoyFuncPt = UserBdctClntCnctDstoyFuncPt; //设置用户定义的广播客户端连接销毁函数的指针。
	p_ClntMediaPocsThrdPt->m_UserBdctClntCnctStsFuncPt = UserBdctClntCnctStsFuncPt; //设置用户定义的广播客户端连接状态函数的指针。
	
	*ClntMediaPocsThrdPtPt = p_ClntMediaPocsThrdPt; //设置我的客户端媒体处理线程的指针。
	
	p_Rslt = 0; //设置本函数执行成功。
	
	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return p_Rslt;
}

//客户端媒体处理线程销毁。
int ClntMediaPocsThrdDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。

	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}
	
	//销毁媒体处理线程。因为要先让媒体处理线程停下来。
	MediaPocsThrdDstoy( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, NULL );

	//销毁客户端媒体处理线程。
	VstrDstoy( ClntMediaPocsThrdPt->m_Thrd.m_LclNodeAddrPt ); //销毁本端节点地址动态字符串。
	VstrDstoy( ClntMediaPocsThrdPt->m_Thrd.m_LclNodePortPt ); //销毁本端节点端口动态字符串。
	VstrDstoy( ClntMediaPocsThrdPt->m_Thrd.m_RmtNodeAddrPt ); //销毁远端节点地址动态字符串。
	VstrDstoy( ClntMediaPocsThrdPt->m_Thrd.m_RmtNodePortPt ); //销毁远端节点端口动态字符串。
	if( ClntMediaPocsThrdPt->m_Thrd.m_TmpBytePt != NULL ) free( ClntMediaPocsThrdPt->m_Thrd.m_TmpBytePt ); //销毁临时数据的内存块。
	
	//销毁广播客户端。
	CQueueDstoy( ClntMediaPocsThrdPt->m_BdctClnt.m_CnctInfoCntnrPt, NULL ); //销毁广播客户端的连接信息容器。
	
	//销毁对讲客户端。
	CQueueDstoy( ClntMediaPocsThrdPt->m_TkbkClnt.m_TkbkInfoCntnrPt, NULL ); //销毁对讲客户端的对讲信息容器。

	//销毁客户端媒体处理线程内存块。
	free( ClntMediaPocsThrdPt );
	
	p_Rslt = 0; //设置本函数执行成功。
	
	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端设置网络。
int ClntMediaPocsThrdSetNtwk( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t TkbkClntXfrMode, int32_t MaxCnctTimes, int32_t IsReferRmtTkbkModeSetTkbkMode, int32_t IsAutoRqirExit, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgSetNtwk p_ThrdMsgSetNtwk;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	p_ThrdMsgSetNtwk.m_TkbkClntXfrMode = TkbkClntXfrMode;
	p_ThrdMsgSetNtwk.m_MaxCnctTimes = MaxCnctTimes;
	p_ThrdMsgSetNtwk.m_IsReferRmtTkbkModeSetTkbkMode = IsReferRmtTkbkModeSetTkbkMode;
	p_ThrdMsgSetNtwk.m_IsAutoRqirExit = IsAutoRqirExit;
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypSetNtwk, &p_ThrdMsgSetNtwk, sizeof( p_ThrdMsgSetNtwk ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端的接收输出帧设置要使用容器。
int ClntMediaPocsThrdTkbkClntRecvOtptFrmSetUseCntnr( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgTkbkClntRecvOtptFrmSetUseCntnr p_ThrdMsgRecvOtptFrmSetUseCntnr;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypTkbkClntRecvOtptFrmSetUseCntnr, &p_ThrdMsgRecvOtptFrmSetUseCntnr, sizeof( p_ThrdMsgRecvOtptFrmSetUseCntnr ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端的接收输出帧设置要使用自适应抖动缓冲器。
int ClntMediaPocsThrdTkbkClntRecvOtptFrmSetUseAjb( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t AAjbMinNeedBufFrmCnt, int32_t AAjbMaxNeedBufFrmCnt, int32_t AAjbMaxCntuLostFrmCnt, float AAjbAdaptSensitivity, int32_t VAjbMinNeedBufFrmCnt, int32_t VAjbMaxNeedBufFrmCnt, float VAjbAdaptSensitivity, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgTkbkClntRecvOtptFrmSetUseAjb p_ThrdMsgRecvOtptFrmSetUseAjb;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	p_ThrdMsgRecvOtptFrmSetUseAjb.m_AAjbMinNeedBufFrmCnt = AAjbMinNeedBufFrmCnt;
	p_ThrdMsgRecvOtptFrmSetUseAjb.m_AAjbMaxNeedBufFrmCnt = AAjbMaxNeedBufFrmCnt;
	p_ThrdMsgRecvOtptFrmSetUseAjb.m_AAjbMaxCntuLostFrmCnt = AAjbMaxCntuLostFrmCnt;
	p_ThrdMsgRecvOtptFrmSetUseAjb.m_AAjbAdaptSensitivity = AAjbAdaptSensitivity;
	p_ThrdMsgRecvOtptFrmSetUseAjb.m_VAjbMinNeedBufFrmCnt = VAjbMinNeedBufFrmCnt;
	p_ThrdMsgRecvOtptFrmSetUseAjb.m_VAjbMaxNeedBufFrmCnt = VAjbMaxNeedBufFrmCnt;
	p_ThrdMsgRecvOtptFrmSetUseAjb.m_VAjbAdaptSensitivity = VAjbAdaptSensitivity;
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypTkbkClntRecvOtptFrmSetUseAjb, &p_ThrdMsgRecvOtptFrmSetUseAjb, sizeof( p_ThrdMsgRecvOtptFrmSetUseAjb ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端设置是否测试网络延迟。
int ClntMediaPocsThrdTkbkClntSetIsTstNtwkDly( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t IsTstNtwkDly, uint64_t SendIntvlMsec, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgTkbkClntSetIsTstNtwkDly p_ThrdMsgTkbkClntSetIsTstNtwkDly;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	p_ThrdMsgTkbkClntSetIsTstNtwkDly.m_IsTstNtwkDly = IsTstNtwkDly;
	p_ThrdMsgTkbkClntSetIsTstNtwkDly.m_SendIntvlMsec = SendIntvlMsec;
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypTkbkClntSetIsTstNtwkDly, &p_ThrdMsgTkbkClntSetIsTstNtwkDly, sizeof( p_ThrdMsgTkbkClntSetIsTstNtwkDly ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端的连接初始化。
int ClntMediaPocsThrdTkbkClntCnctInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgTkbkClntCnctInit p_ThrdMsgTkbkClntCnctInit;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	p_ThrdMsgTkbkClntCnctInit.m_IsTcpOrAudpPrtcl = IsTcpOrAudpPrtcl;
	if( VstrInit( &p_ThrdMsgTkbkClntCnctInit.m_RmtNodeNameVstrPt, Utf8, , RmtNodeNameVstrPt ) != 0 )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "设置远端套接字绑定的远端节点名称动态字符串失败。" ), , );
		goto Out;
	}
	if( VstrInit( &p_ThrdMsgTkbkClntCnctInit.m_RmtNodeSrvcVstrPt, Utf8, , RmtNodeSrvcVstrPt ) != 0 )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "设置远端套接字绑定的远端节点服务动态字符串失败。" ), , );
		goto Out;
	}
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypTkbkClntCnctInit, &p_ThrdMsgTkbkClntCnctInit, sizeof( p_ThrdMsgTkbkClntCnctInit ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端的连接销毁。
int ClntMediaPocsThrdTkbkClntCnctDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgTkbkClntCnctDstoy p_ThrdMsgTkbkClntCnctDstoy;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypTkbkClntCnctDstoy, &p_ThrdMsgTkbkClntCnctDstoy, sizeof( p_ThrdMsgTkbkClntCnctDstoy ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端的设置本端对讲模式。
int ClntMediaPocsThrdTkbkClntSetLclTkbkMode( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t LclTkbkMode, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgTkbkClntLclTkbkMode p_ThrdMsgTkbkClntLclTkbkMode;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	p_ThrdMsgTkbkClntLclTkbkMode.m_LclTkbkMode = LclTkbkMode;
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypTkbkClntLclTkbkMode, &p_ThrdMsgTkbkClntLclTkbkMode, sizeof( p_ThrdMsgTkbkClntLclTkbkMode ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端的一键即按即通按钮按下。
int ClntMediaPocsThrdTkbkClntPttBtnDown( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgTkbkClntPttBtnDown p_ThrdMsgTkbkClntPttBtnDown;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypTkbkClntPttBtnDown, &p_ThrdMsgTkbkClntPttBtnDown, sizeof( p_ThrdMsgTkbkClntPttBtnDown ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的对讲客户端的一键即按即通按钮弹起。
int ClntMediaPocsThrdTkbkClntPttBtnUp( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgTkbkClntPttBtnUp p_ThrdMsgTkbkClntPttBtnUp;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypTkbkClntPttBtnUp, &p_ThrdMsgTkbkClntPttBtnUp, sizeof( p_ThrdMsgTkbkClntPttBtnUp ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的广播客户端初始化。
int ClntMediaPocsThrdBdctClntInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t CnctNumIsDecr, int32_t LclTkbkMode, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgBdctClntInit p_ThrdMsgBdctClntInit;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	p_ThrdMsgBdctClntInit.m_CnctNumIsDecr = CnctNumIsDecr;
	p_ThrdMsgBdctClntInit.m_LclTkbkMode = LclTkbkMode;
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypBdctClntInit, &p_ThrdMsgBdctClntInit, sizeof( p_ThrdMsgBdctClntInit ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的广播客户端销毁。
int ClntMediaPocsThrdBdctClntDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgBdctClntDstoy p_ThrdMsgBdctClntDstoy;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypBdctClntDstoy, &p_ThrdMsgBdctClntDstoy, sizeof( p_ThrdMsgBdctClntDstoy ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的广播客户端的连接初始化。
int ClntMediaPocsThrdBdctClntCnctInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgBdctClntCnctInit p_ThrdMsgBdctClntCnctInit;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	p_ThrdMsgBdctClntCnctInit.m_IsTcpOrAudpPrtcl = IsTcpOrAudpPrtcl;
	if( VstrInit( &p_ThrdMsgBdctClntCnctInit.m_RmtNodeNameVstrPt, Utf8, , RmtNodeNameVstrPt ) != 0 )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "设置远端套接字绑定的远端节点名称动态字符串失败。" ), , );
		goto Out;
	}
	if( VstrInit( &p_ThrdMsgBdctClntCnctInit.m_RmtNodeSrvcVstrPt, Utf8, , RmtNodeSrvcVstrPt ) != 0 )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "设置远端套接字绑定的远端节点服务动态字符串失败。" ), , );
		goto Out;
	}
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypBdctClntCnctInit, &p_ThrdMsgBdctClntCnctInit, sizeof( p_ThrdMsgBdctClntCnctInit ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//客户端媒体处理线程的广播客户端的连接销毁。
int ClntMediaPocsThrdBdctClntCnctDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int32_t CnctNum, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd::ThrdMsgBdctClntCnctDstoy p_ThrdMsgBdctClntCnctDstoy;
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	p_ThrdMsgBdctClntCnctDstoy.m_CnctNum = CnctNum;
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypBdctClntCnctDstoy, &p_ThrdMsgBdctClntCnctDstoy, sizeof( p_ThrdMsgBdctClntCnctDstoy ), ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送用户消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//发送用户消息到媒体处理线程。
int ClntMediaPocsThrdSendUserMsg( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, unsigned int MsgTyp, void * MsgParmPt, size_t MsgParmLenByt, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。

	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}
	
	if( MediaPocsThrdSendUserMsg( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ClntMediaPocsThrd::ThrdMsgTypUserMsgMinVal + MsgTyp, MsgParmPt, MsgParmLenByt, ErrInfoVstrPt ) != 0 )
	{
		VstrIns( ErrInfoVstrPt, 0, Cu8vstr( "发送线程消息失败。原因：" ) );
		goto Out;
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//判断是否自动请求退出。
void ClntMediaPocsThrdIsAutoRqirExit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	size_t p_ElmTotal; //存放元素总数。
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		VstrCpy( ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程的指针不正确。" ), , );
		goto Out;
	}

	if( ClntMediaPocsThrdPt->m_IsAutoRqirExit == 0 )
	{

	}
	else if( ClntMediaPocsThrdPt->m_IsAutoRqirExit == 1 )
	{
		if( ( ClntMediaPocsThrdPt->m_TkbkClnt.m_CnctIsInit == 0 ) && ( ClntMediaPocsThrdPt->m_BdctClnt.m_IsInit == 0 ) )
		{
			MediaPocsThrdRqirExit( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, 0, NULL );

			VstrCpy( ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程：所有连接已销毁，自动请求退出。" ), , );
			if( ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGI( ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
			if( ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsShowLog != 0 ) ClntMediaPocsThrdPt->m_UserShowLogFuncPt( ClntMediaPocsThrdPt, ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
		}
	}
	
	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//设置对讲模式。
void ClntMediaPocsThrdSetTkbkMode( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int IsBlockWait, int SetMode )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	int p_RealTkbkMode; //存放实际对讲模式。
	int p_IsUseAdoInpt = 0;
	int p_IsUseAdoOtpt = 0;
	int p_IsUseVdoInpt = 0;
	int p_IsUseVdoOtpt = 0;
	size_t p_ElmTotal; //存放元素总数。
	
	//判断各个变量是否正确。
	if( ClntMediaPocsThrdPt == NULL )
	{
		goto Out;
	}

	//设置实际对讲模式。
	p_RealTkbkMode = ClntMediaPocsThrd::TkbkModeNone; //设置实际对讲模式为挂起。
	if( ClntMediaPocsThrdPt->m_TkbkClnt.m_CurCnctSts == ClntMediaPocsThrd::CnctStsCnct ) //如果对讲客户端已连接。
	{
		if( ClntMediaPocsThrdPt->m_IsReferRmtTkbkModeSetTkbkMode != 0 ) //如果要参考远端对讲模式来设置对讲模式。
		{
			TkbkClnt::TkbkInfo * p_TkbkClntTkbkInfoTmpPt;
			int p_TmpTkbkMode = 0; //存放临时对讲模式。

			//综合全部的远端对讲模式。
			for( size_t p_TkbkInfoIdx = 0; CQueueGetByNum( ClntMediaPocsThrdPt->m_TkbkClnt.m_TkbkInfoCntnrPt, p_TkbkInfoIdx, NULL, ( void * * )&p_TkbkClntTkbkInfoTmpPt, 0, 0, NULL ) == 0; p_TkbkInfoIdx++ )
			{
				if( p_TkbkClntTkbkInfoTmpPt->m_IsInit != 0 )
				{
					p_TmpTkbkMode |= p_TkbkClntTkbkInfoTmpPt->m_RmtTkbkMode;
				}
			}

			if( ( ( ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode & ClntMediaPocsThrd::TkbkModeAdoInpt ) != 0 ) && ( ( p_TmpTkbkMode & ClntMediaPocsThrd::TkbkModeAdoOtpt ) != 0 ) )
			{
				p_RealTkbkMode |= ClntMediaPocsThrd::TkbkModeAdoInpt;
			}
			if( ( ( ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode & ClntMediaPocsThrd::TkbkModeAdoOtpt ) != 0 ) && ( ( p_TmpTkbkMode & ClntMediaPocsThrd::TkbkModeAdoInpt ) != 0 ) )
			{
				p_RealTkbkMode |= ClntMediaPocsThrd::TkbkModeAdoOtpt;
			}
			if( ( ( ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode & ClntMediaPocsThrd::TkbkModeVdoInpt ) != 0 ) && ( ( p_TmpTkbkMode & ClntMediaPocsThrd::TkbkModeVdoOtpt ) != 0 ) )
			{
				p_RealTkbkMode |= ClntMediaPocsThrd::TkbkModeVdoInpt;
			}
			if( ( ( ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode & ClntMediaPocsThrd::TkbkModeVdoOtpt ) != 0 ) && ( ( p_TmpTkbkMode & ClntMediaPocsThrd::TkbkModeVdoInpt ) != 0 ) )
			{
				p_RealTkbkMode |= ClntMediaPocsThrd::TkbkModeVdoOtpt;
			}
		}
		else //如果不参考远端对讲模式来设置对讲模式。
		{
			p_RealTkbkMode = ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode;
		}
	}

	if( ClntMediaPocsThrdPt->m_TkbkClnt.m_XfrMode == 0 ) //如果传输模式为实时半双工（一键通）。
	{
		if( ClntMediaPocsThrdPt->m_TkbkClnt.m_PttBtnIsDown != 0 ) //如果一键即按即通按钮为按下。
		{
			if( ( p_RealTkbkMode & ClntMediaPocsThrd::TkbkModeAdoInpt ) != 0 ) p_IsUseAdoInpt = 1;
			if( ( p_RealTkbkMode & ClntMediaPocsThrd::TkbkModeVdoInpt ) != 0 ) p_IsUseVdoInpt = 1;
		}
		else //如果一键即按即通按钮为弹起。
		{
			if( ( p_RealTkbkMode & ClntMediaPocsThrd::TkbkModeAdoOtpt ) != 0 ) p_IsUseAdoOtpt = 1;
			if( ( p_RealTkbkMode & ClntMediaPocsThrd::TkbkModeVdoOtpt ) != 0 ) p_IsUseVdoOtpt = 1;
		}
	}
	else //如果传输模式为实时全双工。
	{
		if( ( p_RealTkbkMode & ClntMediaPocsThrd::TkbkModeAdoInpt ) != 0 ) p_IsUseAdoInpt = 1;
		if( ( p_RealTkbkMode & ClntMediaPocsThrd::TkbkModeAdoOtpt ) != 0 ) p_IsUseAdoOtpt = 1;
		if( ( p_RealTkbkMode & ClntMediaPocsThrd::TkbkModeVdoInpt ) != 0 ) p_IsUseVdoInpt = 1;
		if( ( p_RealTkbkMode & ClntMediaPocsThrd::TkbkModeVdoOtpt ) != 0 ) p_IsUseVdoOtpt = 1;
	}

	if( ClntMediaPocsThrdPt->m_BdctClnt.m_IsInit != 0 ) //如果广播客户端已初始化。
	{
		if( ( ClntMediaPocsThrdPt->m_BdctClnt.m_LclTkbkMode & ClntMediaPocsThrd::TkbkModeAdoInpt ) != 0 ) p_IsUseAdoInpt = 1;
		if( ( ClntMediaPocsThrdPt->m_BdctClnt.m_LclTkbkMode & ClntMediaPocsThrd::TkbkModeVdoInpt ) != 0 ) p_IsUseVdoInpt = 1;
	}
	
	//设置是否使用音视频输入输出。
	if( SetMode == 0 ) //如果同时设置不使用和要使用。
	{
		if( ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGFI( Cu8vstr( "客户端媒体处理线程：设置对讲模式：IsUseAdoInpt：%d，IsUseAdoOtpt：%d，IsUseVdoInpt：%d，IsUseVdoOtpt：%d。"), p_IsUseAdoInpt, p_IsUseAdoOtpt, p_IsUseVdoInpt, p_IsUseVdoOtpt );
		MediaPocsThrdSetIsUseAdoVdoInptOtpt( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, p_IsUseAdoInpt, p_IsUseAdoOtpt, p_IsUseVdoInpt, p_IsUseVdoOtpt, NULL );
	}
	else if( SetMode == 1 ) //如果只设置不使用。
	{
		if( ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGFI( Cu8vstr( "客户端媒体处理线程：设置对讲模式：IsUseAdoInpt：%d，IsUseAdoOtpt：%d，IsUseVdoInpt：%d，IsUseVdoOtpt：%d。"), ( ( p_IsUseAdoInpt == 0 ) ? 0 : -1 ), ( ( p_IsUseAdoOtpt == 0 ) ? 0 : -1 ), ( ( p_IsUseVdoInpt == 0 ) ? 0 : -1 ), ( ( p_IsUseVdoOtpt == 0 ) ? 0 : -1 ) );
		MediaPocsThrdSetIsUseAdoVdoInptOtpt( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ( p_IsUseAdoInpt == 0 ) ? 0 : -1, ( p_IsUseAdoOtpt == 0 ) ? 0 : -1, ( p_IsUseVdoInpt == 0 ) ? 0 : -1, ( p_IsUseVdoOtpt == 0 ) ? 0 : -1, NULL );
	}
	else if( SetMode == 2 ) //如果只设置要使用。
	{
		if( ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGFI( Cu8vstr( "客户端媒体处理线程：设置对讲模式：IsUseAdoInpt：%d，IsUseAdoOtpt：%d，IsUseVdoInpt：%d，IsUseVdoOtpt：%d。" ), ( ( p_IsUseAdoInpt != 0 ) ? 1 : -1 ), ( ( p_IsUseAdoOtpt != 0 ) ? 1 : -1 ), ( ( p_IsUseVdoInpt != 0 ) ? 1 : -1 ), ( ( p_IsUseVdoOtpt != 0 ) ? 1 : -1 ) );
		MediaPocsThrdSetIsUseAdoVdoInptOtpt( ClntMediaPocsThrdPt->m_MediaPocsThrdPt, IsBlockWait, ( p_IsUseAdoInpt != 0 ) ? 1 : -1, ( p_IsUseAdoOtpt != 0 ) ? 1 : -1, ( p_IsUseVdoInpt != 0 ) ? 1 : -1, ( p_IsUseVdoOtpt != 0 ) ? 1 : -1, NULL );
	}

	//if( ClntMediaPocsThrdPt->m_TkbkClnt.m_XfrMode == 0 ) TkbkClntRecvOtptFrmReset( &ClntMediaPocsThrdPt->m_TkbkClnt ); //接收输出帧重置。防止在实时半双工（一键通）模式下每次按下PTT时还有点点播放上次按下的声音。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return;
}

//用户定义的初始化函数。
void __cdecl ClntMediaPocsThrdUserInit( MediaPocsThrd * MediaPocsThrdPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserInitFuncPt( p_ClntMediaPocsThrdPt ); //调用用户定义的初始化函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的销毁函数。
void __cdecl ClntMediaPocsThrdUserDstoy( MediaPocsThrd * MediaPocsThrdPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	TkbkClntCnctInfoDstoy( &p_ClntMediaPocsThrdPt->m_TkbkClnt ); //对讲客户端的连接销毁。
	BdctClntDstoy( &p_ClntMediaPocsThrdPt->m_BdctClnt ); //广播客户端销毁。

	//销毁本端高级Udp协议客户端套接字。
	if( p_ClntMediaPocsThrdPt->m_AudpClntSoktPt != NULL )
	{
		AudpDstoy( p_ClntMediaPocsThrdPt->m_AudpClntSoktPt, NULL ); //关闭并销毁本端高级Udp协议客户端套接字。
		p_ClntMediaPocsThrdPt->m_AudpClntSoktPt = NULL;

		VstrCpy( MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程：关闭并销毁本端高级Udp协议客户端套接字成功。" ), , );
		if( MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGI( MediaPocsThrdPt->m_ErrInfoVstrPt );
		if( MediaPocsThrdPt->m_IsShowLog != 0 ) p_ClntMediaPocsThrdPt->m_UserShowLogFuncPt( p_ClntMediaPocsThrdPt, p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
	}

	p_ClntMediaPocsThrdPt->m_UserDstoyFuncPt( p_ClntMediaPocsThrdPt ); //调用用户定义的销毁函数。
	
	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的处理函数。
void __cdecl ClntMediaPocsThrdUserPocs( MediaPocsThrd * MediaPocsThrdPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	TkbkClntCnctPocs( &p_ClntMediaPocsThrdPt->m_TkbkClnt );
	BdctClntCnctPocs( &p_ClntMediaPocsThrdPt->m_BdctClnt );

	p_ClntMediaPocsThrdPt->m_UserPocsFuncPt( p_ClntMediaPocsThrdPt ); //调用用户定义的处理函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的消息函数。
int __cdecl ClntMediaPocsThrdUserMsg( MediaPocsThrd * MediaPocsThrdPt, unsigned int MsgTyp, void * MsgParmPt, size_t MsgParmLenByt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。
	int32_t p_TmpInt32;

	switch( MsgTyp )
	{
		case ClntMediaPocsThrd::ThrdMsgTypSetNtwk:
		{
			ClntMediaPocsThrd::ThrdMsgSetNtwk * p_ThrdMsgSetNtwkPt = ( ClntMediaPocsThrd::ThrdMsgSetNtwk * )MsgParmPt;

			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_XfrMode = p_ThrdMsgSetNtwkPt->m_TkbkClntXfrMode; //设置对讲客户端的传输模式。
			p_ClntMediaPocsThrdPt->m_MaxCnctTimes = p_ThrdMsgSetNtwkPt->m_MaxCnctTimes; //设置最大连接次数。
			p_ClntMediaPocsThrdPt->m_IsReferRmtTkbkModeSetTkbkMode = p_ThrdMsgSetNtwkPt->m_IsReferRmtTkbkModeSetTkbkMode; //设置是否参考远端对讲模式来设置对讲模式。
			p_ClntMediaPocsThrdPt->m_IsAutoRqirExit = p_ThrdMsgSetNtwkPt->m_IsAutoRqirExit; //设置是否自动请求退出。

			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypTkbkClntRecvOtptFrmSetUseCntnr:
		{
			ClntMediaPocsThrd::ThrdMsgTkbkClntRecvOtptFrmSetUseCntnr * p_ThrdMsgTkbkClntRecvOtptFrmSetUseCntnrPt = ( ClntMediaPocsThrd::ThrdMsgTkbkClntRecvOtptFrmSetUseCntnr * )MsgParmPt;
			int32_t p_IsTcpOrAudpPrtcl;
			Vstr * p_RmtNodeNameVstrPt = NULL;
			Vstr * p_RmtNodeSrvcVstrPt = NULL;

			if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_CnctIsInit != 0 )
			{
				p_IsTcpOrAudpPrtcl = p_ClntMediaPocsThrdPt->m_TkbkClnt.m_IsTcpOrAudpPrtcl;
				if( VstrInit( &p_RmtNodeNameVstrPt, Utf16, , p_ClntMediaPocsThrdPt->m_TkbkClnt.m_RmtNodeNameVstrPt ) != 0 ) //设置远端套接字绑定的远端节点名称动态字符串的指针。
				{
					if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGE( Cu8vstr( "客户端媒体处理线程：初始化远端套接字绑定的远端节点名称动态字符串失败。" ) );
					goto OutTkbkClntRecvOtptFrmSetUseCntnr;
				}
				if( VstrInit( &p_RmtNodeSrvcVstrPt, Utf16, , p_ClntMediaPocsThrdPt->m_TkbkClnt.m_RmtNodeSrvcVstrPt ) != 0 ) //设置远端套接字绑定的远端节点服务动态字符串的指针。
				{
					if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGE( Cu8vstr( "客户端媒体处理线程：初始化远端套接字绑定的远端节点名称动态字符串失败。" ) );
					goto OutTkbkClntRecvOtptFrmSetUseCntnr;
				}
				TkbkClntCnctInfoDstoy( &p_ClntMediaPocsThrdPt->m_TkbkClnt );
			}

			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_UseWhatRecvOtptFrm = 0;
			
			if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_CnctIsInit != 0 )
			{
				TkbkClntCnctInfoInit( &p_ClntMediaPocsThrdPt->m_TkbkClnt, p_IsTcpOrAudpPrtcl, p_RmtNodeNameVstrPt, p_RmtNodeSrvcVstrPt );
			}

			OutTkbkClntRecvOtptFrmSetUseCntnr:
			if( p_RmtNodeNameVstrPt != NULL )
			{
				VstrDstoy( p_RmtNodeNameVstrPt );
				p_RmtNodeNameVstrPt = NULL;
			}
			if( p_RmtNodeSrvcVstrPt != NULL )
			{
				VstrDstoy( p_RmtNodeSrvcVstrPt );
				p_RmtNodeSrvcVstrPt = NULL;
			}
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypTkbkClntRecvOtptFrmSetUseAjb:
		{
			ClntMediaPocsThrd::ThrdMsgTkbkClntRecvOtptFrmSetUseAjb * p_ThrdMsgTkbkClntRecvOtptFrmSetUseAjbPt = ( ClntMediaPocsThrd::ThrdMsgTkbkClntRecvOtptFrmSetUseAjb * )MsgParmPt;
			int32_t p_IsTcpOrAudpPrtcl;
			Vstr * p_RmtNodeNameVstrPt = NULL;
			Vstr * p_RmtNodeSrvcVstrPt = NULL;

			if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_CnctIsInit != 0 )
			{
				p_IsTcpOrAudpPrtcl = p_ClntMediaPocsThrdPt->m_TkbkClnt.m_IsTcpOrAudpPrtcl;
				if( VstrInit( &p_RmtNodeNameVstrPt, Utf16, , p_ClntMediaPocsThrdPt->m_TkbkClnt.m_RmtNodeNameVstrPt ) != 0 ) //设置远端套接字绑定的远端节点名称动态字符串的指针。
				{
					if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGE( Cu8vstr( "客户端媒体处理线程：初始化远端套接字绑定的远端节点名称动态字符串失败。" ) );
					goto OutTkbkClntRecvOtptFrmSetUseAjb;
				}
				if( VstrInit( &p_RmtNodeSrvcVstrPt, Utf16, , p_ClntMediaPocsThrdPt->m_TkbkClnt.m_RmtNodeSrvcVstrPt ) != 0 ) //设置远端套接字绑定的远端节点服务动态字符串的指针。
				{
					if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGE( Cu8vstr( "客户端媒体处理线程：初始化远端套接字绑定的远端节点名称动态字符串失败。" ) );
					goto OutTkbkClntRecvOtptFrmSetUseAjb;
				}
				TkbkClntCnctInfoDstoy( &p_ClntMediaPocsThrdPt->m_TkbkClnt );
			}

			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_UseWhatRecvOtptFrm = 1;
			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_AAjbParm.m_MinNeedBufFrmCnt = p_ThrdMsgTkbkClntRecvOtptFrmSetUseAjbPt->m_AAjbMinNeedBufFrmCnt;
			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_AAjbParm.m_MaxNeedBufFrmCnt = p_ThrdMsgTkbkClntRecvOtptFrmSetUseAjbPt->m_AAjbMaxNeedBufFrmCnt;
			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_AAjbParm.m_MaxCntuLostFrmCnt = p_ThrdMsgTkbkClntRecvOtptFrmSetUseAjbPt->m_AAjbMaxCntuLostFrmCnt;
			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_AAjbParm.m_AdaptSensitivity = p_ThrdMsgTkbkClntRecvOtptFrmSetUseAjbPt->m_AAjbAdaptSensitivity;
			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_VAjbParm.m_MinNeedBufFrmCnt = p_ThrdMsgTkbkClntRecvOtptFrmSetUseAjbPt->m_VAjbMinNeedBufFrmCnt;
			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_VAjbParm.m_MaxNeedBufFrmCnt = p_ThrdMsgTkbkClntRecvOtptFrmSetUseAjbPt->m_VAjbMaxNeedBufFrmCnt;
			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_VAjbParm.m_AdaptSensitivity = p_ThrdMsgTkbkClntRecvOtptFrmSetUseAjbPt->m_VAjbAdaptSensitivity;
			
			if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_CnctIsInit != 0 )
			{
				TkbkClntCnctInfoInit( &p_ClntMediaPocsThrdPt->m_TkbkClnt, p_IsTcpOrAudpPrtcl, p_RmtNodeNameVstrPt, p_RmtNodeSrvcVstrPt );
			}

			OutTkbkClntRecvOtptFrmSetUseAjb:
			if( p_RmtNodeNameVstrPt != NULL )
			{
				VstrDstoy( p_RmtNodeNameVstrPt );
				p_RmtNodeNameVstrPt = NULL;
			}
			if( p_RmtNodeSrvcVstrPt != NULL )
			{
				VstrDstoy( p_RmtNodeSrvcVstrPt );
				p_RmtNodeSrvcVstrPt = NULL;
			}
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypTkbkClntSetIsTstNtwkDly:
		{
			ClntMediaPocsThrd::ThrdMsgTkbkClntSetIsTstNtwkDly * p_ThrdMsgTkbkClntSetIsTstNtwkDlyPt = ( ClntMediaPocsThrd::ThrdMsgTkbkClntSetIsTstNtwkDly * )MsgParmPt;

			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_TstNtwkDly.m_IsTstNtwkDly = p_ThrdMsgTkbkClntSetIsTstNtwkDlyPt->m_IsTstNtwkDly; //设置是否测试网络延迟。
			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_TstNtwkDly.m_SendIntvlMsec = p_ThrdMsgTkbkClntSetIsTstNtwkDlyPt->m_SendIntvlMsec; //设置测试网络延迟包的发送间隔。

			if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_TstNtwkDly.m_IsTstNtwkDly != 0 )
			{
				p_ClntMediaPocsThrdPt->m_TkbkClnt.m_TstNtwkDly.m_LastSendTickMsec = 0; //设置测试网络延迟包最后发送的嘀嗒钟为0，这样可以立即开始发送。
				p_ClntMediaPocsThrdPt->m_TkbkClnt.m_TstNtwkDly.m_IsRecvRplyPkt = 1; //设置已接收测试网络延迟应答包，这样可以立即开始发送。
			}
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypTkbkClntCnctInit:
		{
			ClntMediaPocsThrd::ThrdMsgTkbkClntCnctInit * p_ThrdMsgTkbkClntCnctInitPt = ( ClntMediaPocsThrd::ThrdMsgTkbkClntCnctInit * )MsgParmPt;

			int32_t p_IsTcpOrAudpPrtcl = p_ThrdMsgTkbkClntCnctInitPt->m_IsTcpOrAudpPrtcl;
			Vstr * p_RmtNodeNameVstrPt = p_ThrdMsgTkbkClntCnctInitPt->m_RmtNodeNameVstrPt;
			Vstr * p_RmtNodeSrvcVstrPt = p_ThrdMsgTkbkClntCnctInitPt->m_RmtNodeSrvcVstrPt;

			if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_CnctIsInit != 0 )
			{
				VstrFmtCpy( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程：对讲客户端：已初始化与远端节点%vs[%vs:%vs]的服务端连接，请先销毁再初始化。" ), ( ( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_IsTcpOrAudpPrtcl == 0 ) ? Cu8vstr( "Tcp协议" ) : Cu8vstr( "高级Udp协议" ) ), p_ClntMediaPocsThrdPt->m_TkbkClnt.m_RmtNodeNameVstrPt, p_ClntMediaPocsThrdPt->m_TkbkClnt.m_RmtNodeSrvcVstrPt );
				if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGI( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
				if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsShowLog != 0 ) p_ClntMediaPocsThrdPt->m_UserShowLogFuncPt( p_ClntMediaPocsThrdPt, p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
				goto OutTkbkClntCnctInit;
			}

			//Ping一下远程节点名称，这样可以快速获取ARP条目。
			VstrFmtCpy( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "ping -n 1 -w 1 %vs" ), p_RmtNodeNameVstrPt );
			WinExec( ( char * )p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt->m_StrPt, SW_HIDE );

			if( TkbkClntCnctInfoInit( &p_ClntMediaPocsThrdPt->m_TkbkClnt, p_IsTcpOrAudpPrtcl, p_RmtNodeNameVstrPt, p_RmtNodeSrvcVstrPt ) != 0 ) goto OutTkbkClntCnctInit;

			OutTkbkClntCnctInit:
			VstrDstoy( p_RmtNodeNameVstrPt );
			VstrDstoy( p_RmtNodeSrvcVstrPt );
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypTkbkClntCnctDstoy:
		{
			ClntMediaPocsThrd::ThrdMsgTkbkClntCnctDstoy * p_ThrdMsgTkbkClntCnctDstoyPt = ( ClntMediaPocsThrd::ThrdMsgTkbkClntCnctDstoy * )MsgParmPt;

			TkbkClntCnctInfoDstoy( &p_ClntMediaPocsThrdPt->m_TkbkClnt );
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypTkbkClntLclTkbkMode:
		{
			ClntMediaPocsThrd::ThrdMsgTkbkClntLclTkbkMode * p_ThrdMsgTkbkClntLclTkbkModePt = ( ClntMediaPocsThrd::ThrdMsgTkbkClntLclTkbkMode * )MsgParmPt;

			int32_t p_LclTkbkMode = p_ThrdMsgTkbkClntLclTkbkModePt->m_LclTkbkMode; //设置本端对讲模式。
			int32_t p_OldLclTkbkMode = p_ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode; //设置旧本端对讲模式。

			if( p_LclTkbkMode != ClntMediaPocsThrd::TkbkModeNoChg ) p_ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode = p_LclTkbkMode; //设置本端对讲模式。
			if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_MyTkbkIdx != -1 ) ClntMediaPocsThrdSetTkbkMode( p_ClntMediaPocsThrdPt, 1, 1 ); //如果已设置我的对讲索引，就只设置不使用的对讲模式。因为在调用用户定义的对讲客户端设置本端对讲模式函数时，可能会对不使用的做一些销毁工作，并对要使用的做一些初始化工作，所以先只设置不使用的。
			p_ClntMediaPocsThrdPt->m_UserTkbkClntSetLclTkbkModeFuncPt( p_ClntMediaPocsThrdPt, p_OldLclTkbkMode, p_ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode ); //调用用户定义的对讲客户端设置本端对讲模式函数。
			if( ( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_CurCnctSts == ClntMediaPocsThrd::CnctStsCnct ) && ( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_MyTkbkIdx != -1 ) ) TkbkClntCnctSendTkbkModePkt( &p_ClntMediaPocsThrdPt->m_TkbkClnt, p_ClntMediaPocsThrdPt->m_TkbkClnt.m_LclTkbkMode ); //如果当前连接状态为已连接，且已设置我的对讲索引，就发送对讲模式包。
			if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_MyTkbkIdx != -1 ) ClntMediaPocsThrdSetTkbkMode( p_ClntMediaPocsThrdPt, 1, 2 ); //如果已设置我的对讲索引，就只设置要使用的对讲模式。
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypTkbkClntPttBtnDown:
		{
			ClntMediaPocsThrd::ThrdMsgTkbkClntPttBtnDown * p_ThrdMsgTkbkClntPttBtnDownPt = ( ClntMediaPocsThrd::ThrdMsgTkbkClntPttBtnDown * )MsgParmPt;

			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_PttBtnIsDown = 1; //设置一键即按即通按钮为按下。
			ClntMediaPocsThrdSetTkbkMode( p_ClntMediaPocsThrdPt, 1, 0 ); //设置对讲模式。
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypTkbkClntPttBtnUp:
		{
			ClntMediaPocsThrd::ThrdMsgTkbkClntPttBtnUp * p_ThrdMsgTkbkClntPttBtnUpPt = ( ClntMediaPocsThrd::ThrdMsgTkbkClntPttBtnUp * )MsgParmPt;

			p_ClntMediaPocsThrdPt->m_TkbkClnt.m_PttBtnIsDown = 0; //设置一键即按即通按钮为弹起。
			ClntMediaPocsThrdSetTkbkMode( p_ClntMediaPocsThrdPt, 1, 0 ); //设置对讲模式。
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypBdctClntInit:
		{
			ClntMediaPocsThrd::ThrdMsgBdctClntInit * p_ThrdMsgBdctClntInitPt = ( ClntMediaPocsThrd::ThrdMsgBdctClntInit * )MsgParmPt;

			if( p_ClntMediaPocsThrdPt->m_BdctClnt.m_IsInit != 0 )
			{
				VstrCpy( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程：广播客户端：已初始化广播客户端，请先销毁再初始化。" ), , );
				if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGI( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
				if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsShowLog != 0 ) p_ClntMediaPocsThrdPt->m_UserShowLogFuncPt( p_ClntMediaPocsThrdPt, p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
				goto OutBdctClntInit;
			}

			if( BdctClntInit( &p_ClntMediaPocsThrdPt->m_BdctClnt, p_ThrdMsgBdctClntInitPt->m_CnctNumIsDecr, p_ThrdMsgBdctClntInitPt->m_LclTkbkMode ) != 0 ) goto Out;

			OutBdctClntInit:
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypBdctClntDstoy:
		{
			ClntMediaPocsThrd::ThrdMsgBdctClntDstoy * p_ThrdMsgBdctClntDstoyPt = ( ClntMediaPocsThrd::ThrdMsgBdctClntDstoy * )MsgParmPt;

			BdctClntDstoy( &p_ClntMediaPocsThrdPt->m_BdctClnt );
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypBdctClntCnctInit:
		{
			ClntMediaPocsThrd::ThrdMsgBdctClntCnctInit * p_ThrdMsgBdctClntCnctInitPt = ( ClntMediaPocsThrd::ThrdMsgBdctClntCnctInit * )MsgParmPt;

			int32_t p_IsTcpOrAudpPrtcl = p_ThrdMsgBdctClntCnctInitPt->m_IsTcpOrAudpPrtcl;
			Vstr * p_RmtNodeNameVstrPt = p_ThrdMsgBdctClntCnctInitPt->m_RmtNodeNameVstrPt;
			Vstr * p_RmtNodeSrvcVstrPt = p_ThrdMsgBdctClntCnctInitPt->m_RmtNodeSrvcVstrPt;
			BdctClnt::CnctInfo * p_BdctClntCnctInfoTmpPt;
			int p_CmpRslt; //存放比较结果。

			for( int p_CnctInfoLstNum = 0; CQueueGetByNum( p_ClntMediaPocsThrdPt->m_BdctClnt.m_CnctInfoCntnrPt, p_CnctInfoLstNum, NULL, ( void * * )&p_BdctClntCnctInfoTmpPt, 0, 0, NULL ) == 0; p_CnctInfoLstNum++ )
			{
				if( ( p_BdctClntCnctInfoTmpPt->m_IsInit != 0 ) &&
					( p_BdctClntCnctInfoTmpPt->m_IsTcpOrAudpPrtcl == p_IsTcpOrAudpPrtcl ) &&
					( VstrCmp( p_BdctClntCnctInfoTmpPt->m_RmtNodeNameVstrPt, , , p_RmtNodeNameVstrPt, , &p_CmpRslt ), p_CmpRslt == 0 ) &&
					( VstrCmp( p_BdctClntCnctInfoTmpPt->m_RmtNodeSrvcVstrPt, , , p_RmtNodeSrvcVstrPt, , &p_CmpRslt ), p_CmpRslt == 0 ) )
				{
					VstrFmtCpy( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程：广播客户端：已存在与远端节点%vs[%vs:%vs]的连接，无需重复连接。" ), ( ( p_IsTcpOrAudpPrtcl == 0 ) ? Cu8vstr( "Tcp协议" ) : Cu8vstr( "高级Udp协议" ) ), p_RmtNodeNameVstrPt, p_RmtNodeSrvcVstrPt );
					if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGE( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
					if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsShowLog != 0 ) p_ClntMediaPocsThrdPt->m_UserShowLogFuncPt( p_ClntMediaPocsThrdPt, p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
					goto OutBdctClntCnctInit;
				}
			}
			
			//Ping一下远程节点名称，这样可以快速获取ARP条目。
			VstrFmtCpy( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "ping -n 1 -w 1 %vs" ), p_RmtNodeNameVstrPt );
			WinExec( ( char * )p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt->m_StrPt, SW_HIDE );

			if( ( BdctClntCnctInfoInit( &p_ClntMediaPocsThrdPt->m_BdctClnt, p_IsTcpOrAudpPrtcl, p_RmtNodeNameVstrPt, p_RmtNodeSrvcVstrPt ) ) == NULL ) goto Out; //如果连接信息初始化失败。

			OutBdctClntCnctInit:
			VstrDstoy( p_RmtNodeNameVstrPt );
			VstrDstoy( p_RmtNodeSrvcVstrPt );
			break;
		}
		case ClntMediaPocsThrd::ThrdMsgTypBdctClntCnctDstoy:
		{
			ClntMediaPocsThrd::ThrdMsgBdctClntCnctDstoy * p_ThrdMsgBdctClntCnctDstoyPt = ( ClntMediaPocsThrd::ThrdMsgBdctClntCnctDstoy * )MsgParmPt;
			BdctClnt::CnctInfo * p_BdctClntCnctInfoTmpPt = NULL;

			if( ( p_ThrdMsgBdctClntCnctDstoyPt->m_CnctNum > p_ClntMediaPocsThrdPt->m_BdctClnt.m_CnctInfoCurMaxNum ) || ( p_ThrdMsgBdctClntCnctDstoyPt->m_CnctNum < 0 ) )
			{
				VstrFmtCpy( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程：广播客户端：没有序号为%d的连接，无法删除。" ), p_ThrdMsgBdctClntCnctDstoyPt->m_CnctNum );
				if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGE( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
				if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsShowLog != 0 ) p_ClntMediaPocsThrdPt->m_UserShowLogFuncPt( p_ClntMediaPocsThrdPt, p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
				goto OutBdctClntCnctDstoy;
			}

			for( size_t p_CnctInfoLstIdx = 0; CQueueGetByNum( p_ClntMediaPocsThrdPt->m_BdctClnt.m_CnctInfoCntnrPt, p_CnctInfoLstIdx, NULL, ( void * * )&p_BdctClntCnctInfoTmpPt, 0, 0, NULL ) == 0; p_CnctInfoLstIdx++ )
			{
				if( ( p_BdctClntCnctInfoTmpPt->m_IsInit != 0 ) && ( p_BdctClntCnctInfoTmpPt->m_Num == p_ThrdMsgBdctClntCnctDstoyPt->m_CnctNum ) )
				{
					p_BdctClntCnctInfoTmpPt->m_IsRqstDstoy = 1; //设置已请求销毁。
					break;
				}
			}

			VstrFmtCpy( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt, Cu8vstr( "客户端媒体处理线程：广播客户端：连接%uzd：请求销毁远端节点%vs[%vs:%vs]的连接。" ), p_BdctClntCnctInfoTmpPt->m_Idx, ( ( p_BdctClntCnctInfoTmpPt->m_IsTcpOrAudpPrtcl == 0 ) ? Cu8vstr( "Tcp协议" ) : Cu8vstr( "高级Udp协议" ) ), p_BdctClntCnctInfoTmpPt->m_RmtNodeNameVstrPt, p_BdctClntCnctInfoTmpPt->m_RmtNodeSrvcVstrPt );
			if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGI( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );
			if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsShowLog != 0 ) p_ClntMediaPocsThrdPt->m_UserShowLogFuncPt( p_ClntMediaPocsThrdPt, p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_ErrInfoVstrPt );

			p_Rslt = 0; //设置本函数执行成功。

			OutBdctClntCnctDstoy:
			if( p_Rslt != 0 ) //如果本函数执行失败。
			{

			}
			break;
		}
		default: //用户消息。
		{
			ClntMediaPocsThrd::ThrdMsgUserMsg * p_ThrdMsgUserMsgParmPt = ( ClntMediaPocsThrd::ThrdMsgUserMsg * )MsgParmPt;

			p_TmpInt32 = p_ClntMediaPocsThrdPt->m_UserMsgFuncPt( p_ClntMediaPocsThrdPt, MsgTyp - ClntMediaPocsThrd::ThrdMsgTypUserMsgMinVal, MsgParmPt, MsgParmLenByt );
			if( p_TmpInt32 == 0 )
			{
				if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGFI( Cu8vstr( "客户端媒体处理线程：调用用户定义的消息函数成功。返回值：%d。" ), p_TmpInt32 );
			}
			else
			{
				if( p_ClntMediaPocsThrdPt->m_MediaPocsThrdPt->m_IsPrintLog != 0 ) LOGFE( Cu8vstr( "客户端媒体处理线程：调用用户定义的消息函数失败。返回值：%d。" ), p_TmpInt32 );
				goto Out;
			}
			break;
		}
	}

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{

	}
	return p_Rslt;
}

//用户定义的显示日志函数。
void __cdecl ClntMediaPocsThrdUserShowLog( MediaPocsThrd * MediaPocsThrdPt, Vstr * InfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserShowLogFuncPt( p_ClntMediaPocsThrdPt, InfoVstrPt ); //调用用户定义的显示日志函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的显示Toast函数。
void __cdecl ClntMediaPocsThrdUserShowToast( MediaPocsThrd * MediaPocsThrdPt, Vstr * InfoVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserShowToastFuncPt( p_ClntMediaPocsThrdPt, InfoVstrPt ); //调用用户定义的显示Toast函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的振动函数。
void __cdecl ClntMediaPocsThrdUserVibrate( MediaPocsThrd * MediaPocsThrdPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserVibrateFuncPt( p_ClntMediaPocsThrdPt ); //调用用户定义的振动函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的音频输入设备改变函数。
void __cdecl ClntMediaPocsThrdUserAdoInptDvcChg( MediaPocsThrd * MediaPocsThrdPt, Vstr * AdoInptDvcNameVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserAdoInptDvcChgFuncPt( p_ClntMediaPocsThrdPt, AdoInptDvcNameVstrPt ); //调用用户定义的音频输入设备改变函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的音频输出设备改变函数。
void __cdecl ClntMediaPocsThrdUserAdoOtptDvcChg( MediaPocsThrd * MediaPocsThrdPt, Vstr * AdoOtptDvcNameVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserAdoOtptDvcChgFuncPt( p_ClntMediaPocsThrdPt, AdoOtptDvcNameVstrPt ); //调用用户定义的音频输出设备改变函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的视频输入设备改变函数。
void __cdecl ClntMediaPocsThrdUserVdoInptDvcChg( MediaPocsThrd * MediaPocsThrdPt, Vstr * VdoInptDvcNameVstrPt )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserVdoInptDvcChgFuncPt( p_ClntMediaPocsThrdPt, VdoInptDvcNameVstrPt ); //调用用户定义的视频输入设备改变函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的视频输入帧的大小改变函数。
void __cdecl ClntMediaPocsThrdUserVdoInptFrmSzChg( MediaPocsThrd * MediaPocsThrdPt, int32_t OldYu12RsltFrmWidth, int32_t OldYu12RsltFrmHeight, int32_t NewYu12RsltFrmWidth, int32_t NewYu12RsltFrmHeight )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserVdoInptFrmSzChgFuncPt( p_ClntMediaPocsThrdPt, OldYu12RsltFrmWidth, OldYu12RsltFrmHeight, NewYu12RsltFrmWidth, NewYu12RsltFrmHeight ); //调用用户定义的视频输入设备改变函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的视频输出帧的大小改变函数。
void __cdecl ClntMediaPocsThrdUserVdoOtptFrmSzChg( MediaPocsThrd * MediaPocsThrdPt, int32_t VdoOtptStrmIdx, int32_t OldYu12SrcFrmWidth, int32_t OldYu12SrcFrmHeight, int32_t NewYu12SrcFrmWidth, int32_t NewYu12SrcFrmHeight )
{
	int p_Rslt = -1; //存放本函数执行结果，为0表示成功，为非0表示失败。
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserVdoOtptFrmSzChgFuncPt( p_ClntMediaPocsThrdPt, VdoOtptStrmIdx, OldYu12SrcFrmWidth, OldYu12SrcFrmHeight, NewYu12SrcFrmWidth, NewYu12SrcFrmHeight ); //调用用户定义的视频输入设备改变函数。

	p_Rslt = 0; //设置本函数执行成功。

	Out:
	if( p_Rslt != 0 ) //如果本函数执行失败。
	{
		
	}
	return;
}

//用户定义的读取音视频输入帧函数。
void __cdecl ClntMediaPocsThrdUserReadAdoVdoInptFrm( MediaPocsThrd * MediaPocsThrdPt,
													 int16_t * AdoInptPcmSrcFrmPt, int16_t * AdoInptPcmRsltFrmPt, size_t AdoInptPcmFrmLenUnit, int32_t AdoInptPcmRsltFrmVoiceActSts,
													 uint8_t * AdoInptEncdRsltFrmPt, size_t AdoInptEncdRsltFrmLenByt, int32_t AdoInptEncdRsltFrmIsNeedTrans,
													 uint8_t * VdoInptBgra8888SrcFrmPt, int32_t VdoInptBgra8888SrcFrmWidth, int32_t VdoInptBgra8888SrcFrmHeight, size_t VdoInptBgra8888SrcFrmLenByt,
													 uint8_t * VdoInptYu12RsltFrmPt, int32_t VdoInptYu12RsltFrmWidth, int32_t VdoInptYu12RsltFrmHeight, size_t VdoInptYu12RsltFrmLenByt,
													 uint8_t * VdoInptEncdRsltFrmPt, size_t VdoInptEncdRsltFrmLenByt )
{
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。
	size_t p_ElmTotal; //存放元素总数。

	if( p_ClntMediaPocsThrdPt->m_TkbkClnt.m_CurCnctSts == ClntMediaPocsThrd::CnctStsCnct )
	{
		TkbkClntUserReadAdoVdoInptFrm( &p_ClntMediaPocsThrdPt->m_TkbkClnt, AdoInptPcmSrcFrmPt,
									   AdoInptPcmRsltFrmPt, AdoInptPcmFrmLenUnit, AdoInptPcmRsltFrmVoiceActSts,
									   AdoInptEncdRsltFrmPt, AdoInptEncdRsltFrmLenByt, AdoInptEncdRsltFrmIsNeedTrans,
									   VdoInptBgra8888SrcFrmPt, VdoInptBgra8888SrcFrmWidth, VdoInptBgra8888SrcFrmHeight, VdoInptBgra8888SrcFrmLenByt,
									   VdoInptYu12RsltFrmPt, VdoInptYu12RsltFrmWidth, VdoInptYu12RsltFrmHeight, VdoInptYu12RsltFrmLenByt,
									   VdoInptEncdRsltFrmPt, VdoInptEncdRsltFrmLenByt );
	}

	if( p_ClntMediaPocsThrdPt->m_BdctClnt.m_IsInit != 0 )
	{
		BdctClntUserReadAdoVdoInptFrm( &p_ClntMediaPocsThrdPt->m_BdctClnt,
									   AdoInptPcmSrcFrmPt, AdoInptPcmRsltFrmPt, AdoInptPcmFrmLenUnit, AdoInptPcmRsltFrmVoiceActSts,
									   AdoInptEncdRsltFrmPt, AdoInptEncdRsltFrmLenByt, AdoInptEncdRsltFrmIsNeedTrans,
									   VdoInptBgra8888SrcFrmPt, VdoInptBgra8888SrcFrmWidth, VdoInptBgra8888SrcFrmHeight, VdoInptBgra8888SrcFrmLenByt,
									   VdoInptYu12RsltFrmPt, VdoInptYu12RsltFrmWidth, VdoInptYu12RsltFrmHeight, VdoInptYu12RsltFrmLenByt,
									   VdoInptEncdRsltFrmPt, VdoInptEncdRsltFrmLenByt );
	}

	p_ClntMediaPocsThrdPt->m_UserReadAdoVdoInptFrmFuncPt( p_ClntMediaPocsThrdPt,
														  AdoInptPcmSrcFrmPt, AdoInptPcmRsltFrmPt, AdoInptPcmFrmLenUnit, AdoInptPcmRsltFrmVoiceActSts,
														  AdoInptEncdRsltFrmPt, AdoInptEncdRsltFrmLenByt, AdoInptEncdRsltFrmIsNeedTrans,
														  VdoInptBgra8888SrcFrmPt, VdoInptBgra8888SrcFrmWidth, VdoInptBgra8888SrcFrmHeight, VdoInptBgra8888SrcFrmLenByt,
														  VdoInptYu12RsltFrmPt, VdoInptYu12RsltFrmWidth, VdoInptYu12RsltFrmHeight, VdoInptYu12RsltFrmLenByt,
														  VdoInptEncdRsltFrmPt, VdoInptEncdRsltFrmLenByt );
}

//用户定义的写入音频输出帧函数。
void __cdecl ClntMediaPocsThrdUserWriteAdoOtptFrm( MediaPocsThrd * MediaPocsThrdPt, int32_t AdoOtptStrmIdx,
												   int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
												   uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmSzByt, size_t * AdoOtptEncdSrcFrmLenBytPt )
{
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	TkbkClntUserWriteAdoOtptFrm( &p_ClntMediaPocsThrdPt->m_TkbkClnt, AdoOtptStrmIdx,
								 AdoOtptPcmSrcFrmPt, AdoOtptPcmFrmLenUnit,
								 AdoOtptEncdSrcFrmPt, AdoOtptEncdSrcFrmSzByt, AdoOtptEncdSrcFrmLenBytPt );

	p_ClntMediaPocsThrdPt->m_UserWriteAdoOtptFrmFuncPt( p_ClntMediaPocsThrdPt, AdoOtptStrmIdx,
														AdoOtptPcmSrcFrmPt, AdoOtptPcmFrmLenUnit,
														AdoOtptEncdSrcFrmPt, AdoOtptEncdSrcFrmSzByt, AdoOtptEncdSrcFrmLenBytPt );

}

//用户定义的获取音频输出帧函数。
void __cdecl ClntMediaPocsThrdUserGetAdoOtptFrm( MediaPocsThrd * MediaPocsThrdPt, int32_t AdoOtptStrmIdx,
												 int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
												 uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmLenByt )
{
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserGetAdoOtptFrmFuncPt( p_ClntMediaPocsThrdPt, AdoOtptStrmIdx,
													  AdoOtptPcmSrcFrmPt, AdoOtptPcmFrmLenUnit,
													  AdoOtptEncdSrcFrmPt, AdoOtptEncdSrcFrmLenByt );
}

//用户定义的写入视频输出帧函数。
void __cdecl ClntMediaPocsThrdUserWriteVdoOtptFrm( MediaPocsThrd * MediaPocsThrdPt, int32_t VdoOtptStrmIdx,
												   uint8_t * VdoOtptYu12SrcFrmPt, int32_t * VdoOtptYu12SrcFrmWidthPt, int32_t * VdoOtptYu12SrcFrmHeightPt,
												   uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmSzByt, size_t * VdoOtptEncdSrcFrmLenBytPt )
{
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	TkbkClntUserWriteVdoOtptFrm( &p_ClntMediaPocsThrdPt->m_TkbkClnt, VdoOtptStrmIdx,
								 VdoOtptYu12SrcFrmPt, VdoOtptYu12SrcFrmWidthPt, VdoOtptYu12SrcFrmHeightPt,
								 VdoOtptEncdSrcFrmPt, VdoOtptEncdSrcFrmSzByt, VdoOtptEncdSrcFrmLenBytPt );

	p_ClntMediaPocsThrdPt->m_UserWriteVdoOtptFrmFuncPt( p_ClntMediaPocsThrdPt, VdoOtptStrmIdx,
														VdoOtptYu12SrcFrmPt, VdoOtptYu12SrcFrmWidthPt, VdoOtptYu12SrcFrmHeightPt,
														VdoOtptEncdSrcFrmPt, VdoOtptEncdSrcFrmSzByt, VdoOtptEncdSrcFrmLenBytPt );
}

//用户定义的获取视频输出帧函数。
void __cdecl ClntMediaPocsThrdUserGetVdoOtptFrm( MediaPocsThrd * MediaPocsThrdPt, int32_t VdoOtptStrmIdx,
												 uint8_t * VdoOtptYu12SrcFrmPt, int32_t VdoOtptYu12SrcFrmWidth, int32_t VdoOtptYu12SrcFrmHeight,
												 uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmLenByt )
{
	ClntMediaPocsThrd * p_ClntMediaPocsThrdPt = ( ClntMediaPocsThrd * )MediaPocsThrdPt->m_UserDataPt; //存放客户端媒体处理线程的指针。

	p_ClntMediaPocsThrdPt->m_UserGetVdoOtptFrmFuncPt( p_ClntMediaPocsThrdPt, VdoOtptStrmIdx,
													  VdoOtptYu12SrcFrmPt, VdoOtptYu12SrcFrmWidth, VdoOtptYu12SrcFrmHeight,
													  VdoOtptEncdSrcFrmPt, VdoOtptEncdSrcFrmLenByt );
}

//回调ClntMediaPocsThrdCls类的用户定义的初始化函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserInit();
}

//回调ClntMediaPocsThrdCls类的用户定义的销毁函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserDstoy();
}

//回调ClntMediaPocsThrdCls类的用户定义的处理函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserPocs( ClntMediaPocsThrd * ClntMediaPocsThrdPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserPocs();
}

//回调ClntMediaPocsThrdCls类的用户定义的消息函数。
extern "C" int __cdecl ClntMediaPocsThrdClsUserMsg( ClntMediaPocsThrd * ClntMediaPocsThrdPt, unsigned int MsgTyp, void * MsgParmPt, size_t MsgParmLenByt )
{
	return ( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserMsg( MsgTyp, MsgParmPt, MsgParmLenByt );
}

//回调ClntMediaPocsThrdCls类的用户定义的显示日志函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserShowLog( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * InfoVstrPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserShowLog( InfoVstrPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的显示Toast函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserShowToast( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * InfoVstrPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserShowToast( InfoVstrPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的振动函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserVibrate( ClntMediaPocsThrd * ClntMediaPocsThrdPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserVibrate();
}

//回调ClntMediaPocsThrdCls类的用户定义的音频输入设备改变函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserAdoInptDvcChg( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * AdoInptDvcNameVstrPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserAdoInptDvcChg( AdoInptDvcNameVstrPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的音频输出设备改变函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserAdoOtptDvcChg( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * AdoOtptDvcNameVstrPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserAdoOtptDvcChg( AdoOtptDvcNameVstrPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的视频输入设备改变函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserVdoInptDvcChg( ClntMediaPocsThrd * ClntMediaPocsThrdPt, Vstr * VdoInptDvcNameVstrPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserVdoInptDvcChg( VdoInptDvcNameVstrPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的视频输入帧的大小改变函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserVdoInptFrmSzChg( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t OldYu12RsltFrmWidth, int32_t OldYu12RsltFrmHeight, int32_t NewYu12RsltFrmWidth, int32_t NewYu12RsltFrmHeight )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserVdoInptFrmSzChg( OldYu12RsltFrmWidth, OldYu12RsltFrmHeight, NewYu12RsltFrmWidth, NewYu12RsltFrmHeight );
}

//回调ClntMediaPocsThrdCls类的用户定义的视频输出帧的大小改变函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserVdoOtptFrmSzChg( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t VdoOtptStrmIdx, int32_t OldYu12SrcFrmWidth, int32_t OldYu12SrcFrmHeight, int32_t NewYu12SrcFrmWidth, int32_t NewYu12SrcFrmHeight )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserVdoOtptFrmSzChg( VdoOtptStrmIdx, OldYu12SrcFrmWidth, OldYu12SrcFrmHeight, NewYu12SrcFrmWidth, NewYu12SrcFrmHeight );
}

//回调ClntMediaPocsThrdCls类的用户定义的读取音视频输入帧函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserReadAdoVdoInptFrm( ClntMediaPocsThrd * ClntMediaPocsThrdPt,
																int16_t * AdoInptPcmSrcFrmPt, int16_t * AdoInptPcmRsltFrmPt, size_t AdoInptPcmFrmLenUnit, int32_t AdoInptPcmRsltFrmVoiceActSts,
																uint8_t * AdoInptEncdRsltFrmPt, size_t AdoInptEncdRsltFrmLenByt, int32_t AdoInptEncdRsltFrmIsNeedTrans,
																uint8_t * VdoInptBgra8888SrcFrmPt, int32_t VdoInptBgra8888SrcFrmWidth, int32_t VdoInptBgra8888SrcFrmHeight, size_t VdoInptBgra8888SrcFrmLenByt,
																uint8_t * VdoInptYu12RsltFrmPt, int32_t VdoInptYu12RsltFrmWidth, int32_t VdoInptYu12RsltFrmHeight, size_t VdoInptYu12RsltFrmLenByt,
																uint8_t * VdoInptEncdRsltFrmPt, size_t VdoInptEncdRsltFrmLenByt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserReadAdoVdoInptFrm( AdoInptPcmSrcFrmPt, AdoInptPcmRsltFrmPt, AdoInptPcmFrmLenUnit, AdoInptPcmRsltFrmVoiceActSts,
																							AdoInptEncdRsltFrmPt, AdoInptEncdRsltFrmLenByt, AdoInptEncdRsltFrmIsNeedTrans,
																							VdoInptBgra8888SrcFrmPt, VdoInptBgra8888SrcFrmWidth, VdoInptBgra8888SrcFrmHeight, VdoInptBgra8888SrcFrmLenByt,
																							VdoInptYu12RsltFrmPt, VdoInptYu12RsltFrmWidth, VdoInptYu12RsltFrmHeight, VdoInptYu12RsltFrmLenByt,
																							VdoInptEncdRsltFrmPt, VdoInptEncdRsltFrmLenByt );
}

//回调ClntMediaPocsThrdCls类的用户定义的写入音频输出帧函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserWriteAdoOtptFrm( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t AdoOtptStrmIdx,
															  int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
															  uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmSzByt, size_t * AdoOtptEncdSrcFrmLenBytPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserWriteAdoOtptFrm( AdoOtptStrmIdx, AdoOtptPcmSrcFrmPt, AdoOtptPcmFrmLenUnit, AdoOtptEncdSrcFrmPt, AdoOtptEncdSrcFrmSzByt, AdoOtptEncdSrcFrmLenBytPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的获取音频输出帧函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserGetAdoOtptFrm( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t AdoOtptStrmIdx,
															int16_t * AdoOtptPcmSrcFrmPt, size_t AdoOtptPcmFrmLenUnit,
															uint8_t * AdoOtptEncdSrcFrmPt, size_t AdoOtptEncdSrcFrmLenByt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserGetAdoOtptFrm( AdoOtptStrmIdx,
																						AdoOtptPcmSrcFrmPt, AdoOtptPcmFrmLenUnit,
																						AdoOtptEncdSrcFrmPt, AdoOtptEncdSrcFrmLenByt );
}

//回调ClntMediaPocsThrdCls类的用户定义的写入视频输出帧函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserWriteVdoOtptFrm( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t VdoOtptStrmIdx,
															  uint8_t * VdoOtptYu12SrcFrmPt, int32_t * VdoOtptYu12SrcFrmWidthPt, int32_t * VdoOtptYu12SrcFrmHeightPt,
															  uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmSzByt, size_t * VdoOtptEncdSrcFrmLenBytPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserWriteVdoOtptFrm( VdoOtptStrmIdx,
																						  VdoOtptYu12SrcFrmPt, VdoOtptYu12SrcFrmWidthPt, VdoOtptYu12SrcFrmHeightPt,
																						  VdoOtptEncdSrcFrmPt, VdoOtptEncdSrcFrmSzByt, VdoOtptEncdSrcFrmLenBytPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的获取视频输出帧函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserGetVdoOtptFrm( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t VdoOtptStrmIdx,
															uint8_t * VdoOtptYu12SrcFrmPt, int32_t VdoOtptYu12SrcFrmWidth, int32_t VdoOtptYu12SrcFrmHeight,
															uint8_t * VdoOtptEncdSrcFrmPt, size_t VdoOtptEncdSrcFrmLenByt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserGetVdoOtptFrm( VdoOtptStrmIdx,
																						VdoOtptYu12SrcFrmPt, VdoOtptYu12SrcFrmWidth, VdoOtptYu12SrcFrmHeight,
																						VdoOtptEncdSrcFrmPt, VdoOtptEncdSrcFrmLenByt );
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端连接初始化函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntCnctInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntCnctInit( IsTcpOrAudpPrtcl, RmtNodeNameVstrPt, RmtNodeSrvcVstrPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端连接销毁函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntCnctDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntCnctDstoy();
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端连接状态函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntCnctSts( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t CurCnctSts )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntCnctSts( CurCnctSts );
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端我的对讲索引函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntMyTkbkIdx( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t MyTkbkIdx )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntMyTkbkIdx( MyTkbkIdx );
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端设置本端对讲模式函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntSetLclTkbkMode( ClntMediaPocsThrd * ClntMediaPocsThrdPt, int32_t OldLclTkbkMode, int32_t NewLclTkbkMode )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntSetLclTkbkMode( OldLclTkbkMode, NewLclTkbkMode );
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端对讲信息初始化函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntTkbkInfoInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, TkbkClnt::TkbkInfo * TkbkInfoPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntTkbkInfoInit( TkbkInfoPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端对讲信息销毁函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntTkbkInfoDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, TkbkClnt::TkbkInfo * TkbkInfoPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntTkbkInfoDstoy( TkbkInfoPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端对讲信息远端对讲模式函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntTkbkInfoRmtTkbkMode( ClntMediaPocsThrd * ClntMediaPocsThrdPt, TkbkClnt::TkbkInfo * TkbkInfoPt, int32_t OldRmtTkbkMode, int32_t NewRmtTkbkMode )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntTkbkInfoRmtTkbkMode( TkbkInfoPt, OldRmtTkbkMode, NewRmtTkbkMode );
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端测试网络延迟函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserTkbkClntTstNtwkDly( ClntMediaPocsThrd * ClntMediaPocsThrdPt, uint64_t NtwkDlyMsec )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserTkbkClntTstNtwkDly( NtwkDlyMsec );
}

//回调ClntMediaPocsThrdCls类的用户定义的广播客户端初始化函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserBdctClntInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserBdctClntInit();
}

//回调ClntMediaPocsThrdCls类的用户定义的广播客户端销毁函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserBdctClntDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserBdctClntDstoy();
}

//回调ClntMediaPocsThrdCls类的用户定义的对讲客户端连接初始化函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserBdctClntCnctInit( ClntMediaPocsThrd * ClntMediaPocsThrdPt, BdctClnt::CnctInfo * CnctInfoPt, int32_t IsTcpOrAudpPrtcl, Vstr * RmtNodeNameVstrPt, Vstr * RmtNodeSrvcVstrPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserBdctClntCnctInit( CnctInfoPt, IsTcpOrAudpPrtcl, RmtNodeNameVstrPt, RmtNodeSrvcVstrPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的广播客户端连接销毁函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserBdctClntCnctDstoy( ClntMediaPocsThrd * ClntMediaPocsThrdPt, BdctClnt::CnctInfo * CnctInfoPt )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserBdctClntCnctDstoy( CnctInfoPt );
}

//回调ClntMediaPocsThrdCls类的用户定义的广播客户端连接状态函数。
extern "C" void __cdecl ClntMediaPocsThrdClsUserBdctClntCnctSts( ClntMediaPocsThrd * ClntMediaPocsThrdPt, BdctClnt::CnctInfo * CnctInfoPt, int32_t CurCnctSts )
{
	( ( ClntMediaPocsThrdCls * )ClntMediaPocsThrdPt->m_UserDataPt )->UserBdctClntCnctSts( CnctInfoPt, CurCnctSts );
}

int ClntMediaPocsThrdCls::Init( const void * LicnCodePt, Vstr * ErrInfoVstrPt )
{
	int p_Rslt = ClntMediaPocsThrdInit( &m_ClntMediaPocsThrdPt, LicnCodePt, this,
										ClntMediaPocsThrdClsUserInit, ClntMediaPocsThrdClsUserDstoy,
										ClntMediaPocsThrdClsUserPocs, ClntMediaPocsThrdClsUserMsg,
										ClntMediaPocsThrdClsUserShowLog, ClntMediaPocsThrdClsUserShowToast, ClntMediaPocsThrdClsUserVibrate,
										ClntMediaPocsThrdClsUserAdoInptDvcChg, ClntMediaPocsThrdClsUserAdoOtptDvcChg, ClntMediaPocsThrdClsUserVdoInptDvcChg, ClntMediaPocsThrdClsUserVdoInptFrmSzChg, ClntMediaPocsThrdClsUserVdoOtptFrmSzChg,
										ClntMediaPocsThrdClsUserReadAdoVdoInptFrm,
										ClntMediaPocsThrdClsUserWriteAdoOtptFrm, ClntMediaPocsThrdClsUserGetAdoOtptFrm,
										ClntMediaPocsThrdClsUserWriteVdoOtptFrm, ClntMediaPocsThrdClsUserGetVdoOtptFrm,
										ClntMediaPocsThrdClsUserTkbkClntCnctInit, ClntMediaPocsThrdClsUserTkbkClntCnctDstoy, ClntMediaPocsThrdClsUserTkbkClntCnctSts, ClntMediaPocsThrdClsUserTkbkClntMyTkbkIdx, ClntMediaPocsThrdClsUserTkbkClntSetLclTkbkMode,
										ClntMediaPocsThrdClsUserTkbkClntTkbkInfoInit, ClntMediaPocsThrdClsUserTkbkClntTkbkInfoDstoy, ClntMediaPocsThrdClsUserTkbkClntTkbkInfoRmtTkbkMode, ClntMediaPocsThrdClsUserTkbkClntTstNtwkDly,
										ClntMediaPocsThrdClsUserBdctClntInit, ClntMediaPocsThrdClsUserBdctClntDstoy, ClntMediaPocsThrdClsUserBdctClntCnctInit, ClntMediaPocsThrdClsUserBdctClntCnctDstoy, ClntMediaPocsThrdClsUserBdctClntCnctSts,
							            ErrInfoVstrPt );
	if( p_Rslt == 0 )
	{
		m_MediaPocsThrdClsPt = ( MediaPocsThrdCls * )( &m_ClntMediaPocsThrdPt->m_MediaPocsThrdPt - 1 ); //减一是因为MediaPocsThrdCls前面有一个继承表的指针。
	}
	return p_Rslt;
}
