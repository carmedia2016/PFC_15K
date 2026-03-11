/*******************************************************************
 * 		
 * 
 *	FILENAME: SciBootLoader_28035_.c
 *
 *	DESCRIPTION:	
 *
 *	AUTHOR:	pevin
 *
 *	HISTORY: V1.0.0(2011.10.31)
 *	
 *******************************************************************/
#include "DSP280x_Device.h"     // Headerfile Include File

#ifndef		BOOT_C
	#define		BOOT_C
	#define		MaxBlockLength  		0x0800
	#define		Start_Of_Application	0x003E8000
	#define		Application_CRC			0x003F5FFF
#endif
#define ERROR_DCDCDOWN		0x1E					//PFC侧下载过程中出现错误
#define PROTNOSCI_BL		21						//SCI BootLoader下载数据传送协议
#define PROTNOSCI_BLOI		22						//SCI BootLoader其它信息传送协议
#define mSciErrChk()		SciaRegs.SCIRXST.bit.RXERROR
#pragma DATA_SECTION(g_u16Txbuffer,"BootData")
Uint16 g_u16Txbuffer[32] ;
#pragma DATA_SECTION(g_u16Rxbuffer,"BootData")
Uint16 g_u16Rxbuffer[300] ;
#pragma DATA_SECTION(g_u16SciRxEnd,"BootData")
UINT16 g_u16SciRxEnd;
#pragma DATA_SECTION(g_u16SciRxPoint,"BootData")
UINT16 g_u16SciRxPoint;						// SCI 接收数据指针
#pragma DATA_SECTION(g_u16SciTxPoint,"BootData")
UINT16 g_u16SciTxPoint;						// SCI 发送数据指针
#pragma DATA_SECTION(g_u16SciTxLength,"BootData")
UINT16 g_u16SciTxLength;						// SCI 收到数据长度
#pragma DATA_SECTION(g_u16SciDataSend,"BootData")
UINT16 g_u16SciDataSend; 					// SCI 发送数据标志位
#pragma DATA_SECTION(g_u16SciCheckChar,"BootData")
UINT16 g_u16SciCheckChar;
#pragma DATA_SECTION(uiPassiveTriggerDownload,"BootData")
Uint16 	uiPassiveTriggerDownload;
void vSciDataT( UINT16 *t_u16DataBuffer, Uint16 t_u16TranLen );
/*****************************************************************************
函数名称 :	vSciOtherHandle
入口参数 :	t_u16DataType(数据类型)、t_u16MainData(主要数据)、t_u16OtherInfo(其它要发送的一些信息) 
出口参数 :	无 
函数功能 :	SCIa错误数据处理 
子函数   :	vSciDataT() 
******************************************************************************/
#pragma CODE_SECTION( vSciOtherHandle, "FlashBoot" );
void vSciOtherHandle( Uint16 t_u16DataType, Uint16 t_u16MainData, Uint16 t_u16OtherInfo )
{
	g_u16Txbuffer[0] = SCI_FIRST_CHAR;
	g_u16Txbuffer[1] = PROTNOSCI_BLOI;
	g_u16Txbuffer[2] = 5;
	g_u16Txbuffer[3] = t_u16DataType & 0x00FF;
	g_u16Txbuffer[4] = ( t_u16MainData >> 8 ) & 0x00FF;
	g_u16Txbuffer[5] = t_u16MainData & 0x00FF;
	g_u16Txbuffer[6] = ( t_u16OtherInfo >> 8 ) & 0x00FF;
	g_u16Txbuffer[7] = t_u16OtherInfo & 0x00FF;
	g_u16SciTxLength = g_u16Txbuffer[2] + 2;
	g_u16SciDataSend = 1;
	vSciDataT( g_u16Txbuffer, g_u16SciTxLength );
	return;	
}
/**************************************************************
函数名称 :	ucAsc2Hex
入口参数 :	ascl,asch(要进行转换的Ascii码) 
出口参数 :	转换后的十六进制数 
函数功能 :	将两个Ascii码合并为一个十六进制数 
子函数   :	无 
***************************************************************/
#pragma CODE_SECTION( ucAsc2Hex, "FlashBoot" );
unsigned char ucAsc2Hex( unsigned char ascl, unsigned char asch )
{
//---------------------------------------------------------------	
//1 ascii (4 bits) -> hex high 4 bits
	if ( asch > 0x3a )
	{
		asch = asch - 0x37;//a-f	
	}
	else
	{
		asch = asch	- 0x30;//0-9
	}
	asch = asch << 4	;
//---------------------------------------------------------------	
//1 ascii (4 bits) -> hex bit 4 bits
	if ( ascl > 0x3a )
	{
		ascl = ascl - 0x37;//a-f	
	}
	else
	{
		ascl = ascl - 0x30;//0-9
	}
//---------------------------------------------------------------	
//2 ascii (4 bits) -> hex 8 bits
	asch = asch | ascl;
//---------------------------------------------------------------	
	return asch;
}

/**************************************************************
函数名称 :	uiHexToAsc
入口参数 :	hex(要进行转换的十六进制数) 
出口参数 :	转化后的Ascii码 
函数功能 :	将一个Hex码转化为两个Ascii码 
子函数   :	无 
***************************************************************/
#pragma CODE_SECTION( uiHex2Asc, "FlashBoot" );
Uint16 uiHex2Asc( unsigned char hex )
{
	ubitint	ascreg ;
//---------------------------------------------------------------	
//hex high 4 bits -> 1 ascii (4 bits)
	ascreg.bitdata.highchar = hex & 0x0f ;
	if ( ascreg.bitdata.highchar >= 10 )
	{
		ascreg.bitdata.highchar = ascreg.bitdata.highchar + 0x37 ;//a-f
	}
	else 
	{
		ascreg.bitdata.highchar = ascreg.bitdata.highchar + 0x30 ;//0-9
	}
//---------------------------------------------------------------	
//hex low 4 bits -> 1 ascii (4 bits)
	ascreg.bitdata.lowchar = hex >> 4	;
	if ( ascreg.bitdata.lowchar >= 10 )
	{
		ascreg.bitdata.lowchar = ascreg.bitdata.lowchar + 0x37 ;//a-f
	}
	else
	{
		ascreg.bitdata.lowchar = ascreg.bitdata.lowchar + 0x30 ;//0-9
	}
//---------------------------------------------------------------	
	return ascreg.id;
}
/******************************************************************************
函数名称 :	vSciDataT
入口参数 :	*t_u16DataBuffer(发送缓冲区首地址)、t_u16TranLen(要发送的数据长度) 
出口参数 :	无 
函数功能 :	SCI发送数据 
子函数   :	uiHex2Asc()、uiHexToAsc()、DELAY_US() 
*******************************************************************************/
#pragma CODE_SECTION( vSciDataT, "FlashBoot" );
void vSciDataT( UINT16 *t_u16DataBuffer, Uint16 t_u16TranLen )
{
	UINT16 k, u16SendXorCode;
	ubitint com_int;
	if( g_u16SciDataSend )
	{
		g_u16SciDataSend = 0;
		for ( k = t_u16TranLen; k > 0; k-- )
		{
			com_int.id = uiHex2Asc( t_u16DataBuffer[k] );
			t_u16DataBuffer[k << 1] = com_int.bitdata.lowchar;
			t_u16DataBuffer[( k << 1 ) - 1] = com_int.bitdata.highchar;
		}
		t_u16TranLen = t_u16TranLen << 1;
				
		u16SendXorCode = t_u16DataBuffer[1];							//计算校验码 
		for( k = 2; k < t_u16TranLen + 1; k++ )
		{
			u16SendXorCode = u16SendXorCode ^ t_u16DataBuffer[k];
		}

		com_int.id = uiHex2Asc( u16SendXorCode );						//转校验码为ASCII

		t_u16DataBuffer[t_u16TranLen + 1] = com_int.bitdata.highchar ;
		t_u16DataBuffer[t_u16TranLen + 2] = com_int.bitdata.lowchar ;
		t_u16DataBuffer[t_u16TranLen + 3] = SCI_LAST_CHAR; 

		g_u16SciTxPoint = 0;	  
		while( g_u16SciTxPoint < t_u16TranLen + 4 )
		{
			if(SciaRegs.SCICTL2.all & 0x80)								//TXRDY: 1: SCITXBUF is ready to receive the next character; 0: SCITXBUF is full;  
			{		  
				SciaRegs.SCITXBUF = t_u16DataBuffer[ g_u16SciTxPoint++ ];//transmit data buffer register: TXDT0-7		   				
			}
	    }
		DELAY_US(TIME_20mS);
	}
	return;
}

/**************************************************************
函数名称 :	Watch_Dog_Kick
入口参数 :	无 
出口参数 :	无 
函数功能 :	喂狗 
子函数   :	无 
***************************************************************/
#pragma CODE_SECTION( Watch_Dog_Kick, "FlashBoot" );
void Watch_Dog_Kick( void )
{
  	EALLOW;
    SysCtrlRegs.WDKEY = 0x0055;
    SysCtrlRegs.WDKEY = 0x00AA;
    EDIS;
    return;
}
/**************************************************************
函数名称 :	vStartTimer
入口参数 :	计时时间 
出口参数 :	无 
函数功能 :	计时器赋值，启动计时 
子函数   :	无 
***************************************************************/
#pragma CODE_SECTION( StartTimer, "FlashBoot" );
void StartTimer( Uint16 uiDelayTime )
{// each call TimeIsUp(void) takes 20uS
	g_u16WaitLoopCount = uiDelayTime;
	return;
}
/**************************************************************
函数名称 :	vTimeIsUp
入口参数 :	无 
出口参数 :	1(计时到)、0(计时未到) 
函数功能 :	计时判断 
子函数   :	Watch_Dog_Kick()、DELAY_US(20) 
***************************************************************/
#pragma CODE_SECTION( TimeIsUp, "FlashBoot" );
Uint16 TimeIsUp( void )
{
	// each call takes 20uS
	Watch_Dog_Kick();
	if( g_u16WaitLoopCount == 0 )
	{
		return(1);
	}
	DELAY_US(20);
	g_u16WaitLoopCount--;
	return(0);
}

/**************************************************************
函数名称 :	InitRAM
入口参数 :	无 
出口参数 :	无 
函数功能 :	初始化RAM空间数据 
子函数   :	无 
***************************************************************/
#pragma CODE_SECTION( InitRAM, "FlashBoot" );
void InitRAM( void )
{
	//------------8000H-----------------------
	Uint16 *uiPTmp;  

	for(uiPTmp = (Uint16 *)BOOT_RAM0_START; uiPTmp < (Uint16 *)BOOT_RAM0_END;uiPTmp ++)
	{
		*uiPTmp = 0;		 
	}
	
	for(uiPTmp = (Uint16 *)BOOT_RAM_START; uiPTmp < (Uint16 *)BOOT_RAM_END;uiPTmp ++)
	{
		*uiPTmp = 0;		 
	}
	
	for(uiPTmp = (Uint16 *)BOOT_ISR_RAM_START; uiPTmp < (Uint16 *)BOOT_ISR_RAM_END;uiPTmp++)
	{//don't include variants of bootloader, ie. _g_u16FromApplication,and uiMdlAddr
		*uiPTmp = 0;		
	}
	// for cla
	for(uiPTmp = (Uint16 *)0x1500;uiPTmp<(Uint16 *)0x1580;uiPTmp ++)
	{
		*uiPTmp = 0;		 
	}
	return;
}
/**************************************************************
函数名称 :	Application_Valid
入口参数 :	无 
出口参数 :	1(校验通过)、0(校验未通过) 
函数功能 :	对写到FLASH数据进行CRC校验 
子函数   :	无 
***************************************************************/
#pragma CODE_SECTION( Application_Valid, "FlashBoot" );

Uint16 Application_Valid( void )
{
  	Uint16	uiCRC = 0, uiNonZeroDetect= 0, temp, i;
  	unsigned char z;
  	Uint16  *p,*crc_table;
  	crc_table = (Uint16 *)0x0000; 										//data placed in the RAM space
  	for( i = 0; i <= 255; i++ )
 	{
		 z = i ^ (i >> 1);
		 z = z ^ (z >> 2);
		 z = z ^ (z >> 4);
	
	     *( crc_table + i ) = z & 1 ? 0xC001 : 0;
		 *( crc_table + i ) ^= i << 6 ^ i << 7;
	}
	
	p = (Uint16 *)Start_Of_Application;
	for( ; (Uint32)p <= Application_CRC; p++ ) 
	{
		//Watch_Dog_Kick();
		temp = *p;
	   	uiNonZeroDetect |= temp;
	   	uiCRC = ( uiCRC >> 8 ) ^ *( crc_table + ( ( uiCRC ^ ( temp >> 8 ) ) & 0x00ff ) );
	   	uiCRC = ( uiCRC >> 8 ) ^ *( crc_table + ( ( uiCRC ^  temp       ) & 0x00ff ) );
	}

	if ( ( uiCRC == 0 ) && uiNonZeroDetect )
	{
		return(1);
	}   
	return(1);   
} 
/**********************************************************************************************
函数名称 :	SendBlockRequest
入口参数 :	t_u16Status(通信状态位)、t_u32BinDataAddr(Bin文件中数据地址)、t_u16Length(数据长度)
出口参数 :	无 
函数功能 :	发送接收数据请求 
子函数   :	vSciDataT() 
***********************************************************************************************/
#pragma CODE_SECTION( SendBlockRequest, "FlashBoot" );
void SendBlockRequest( Uint16  t_u16Status, Uint32  t_u32BinDataAddr, Uint16  t_u16Length )
{
	g_u16Txbuffer[0] = SCI_FIRST_CHAR;			
	g_u16Txbuffer[1] = PROTNOSCI_BL;									//cid
	g_u16Txbuffer[2] = 8;												//data length	
	if ( t_u32BinDataAddr == 0 ) 
	{
		g_u16Txbuffer[3] = 0x01;
		g_u16Txbuffer[4] = 0xC8;
	}
	else			 
	{
		g_u16Txbuffer[3] = 0x01;
		g_u16Txbuffer[4] = 0xC9;
	}
	g_u16Txbuffer[5]  = g_u16MdlAddr;
	g_u16Txbuffer[6]  = 0xE0;
	g_u16Txbuffer[7]  = t_u16Status >> 8;
    g_u16Txbuffer[8]  = t_u16Status & 0x00FF;							// can HI_WORD
	g_u16Txbuffer[9]  = ( (Uint16)( t_u32BinDataAddr >> 16 ) ) >> 8;
	g_u16Txbuffer[10] = ( (Uint16)( t_u32BinDataAddr >> 16 ) ) & 0x00FF;//can LOW_WORD
	g_u16Txbuffer[11] = ( (Uint16)t_u32BinDataAddr ) >> 8;
	g_u16Txbuffer[12] = ( (Uint16)t_u32BinDataAddr ) & 0x00FF;			//can HI_WORD
	g_u16Txbuffer[13] = t_u16Length >> 8;
	g_u16Txbuffer[14] = t_u16Length & 0x00FF;
	g_u16SciTxLength = g_u16Txbuffer[2] + 6;							//sci协议号＋数据长度＋can协议号＋源、目的地址＝6
	g_u16SciDataSend = 1;
	vSciDataT( g_u16Txbuffer, g_u16SciTxLength );
    return;
}
/**********************************************************************
函数名称 :	GetHeader
入口参数 :	*Header(文件头信息)、
出口参数 :	1(接收到包头数据)、0(未接收到包头数据) 
函数功能 :	获取包头数据 
子函数   :	vStartTimer()、vSendBlockRequest()、TimeIsUp()、ucAsc2Hex() 
***********************************************************************/
#pragma CODE_SECTION( GetHeader, "FlashBoot" );
Uint16 GetHeader( APPLICATIONHEADER *Header, Uint16  t_u32BinDataAddr, Uint16 uiHeaderSize )
{
	Uint16 uiTry;
	Uint16 i, j;
	Uint16 t_u16SciData;
	if( t_u32BinDataAddr == 0 )
	{ 	
		uiTry = 5;//FIRSTTRIES; //255
	}
	else 						
	{
		uiTry = TRIES;	//5
   	}
   	for(;uiTry--;) 
   	{
		StartTimer( TIME_1000mS );
		SendBlockRequest( BLOCKACKNOWLEDGE, t_u32BinDataAddr, uiHeaderSize );
		while( !TimeIsUp() ) 
		{
		    while( SciaRegs.SCIFFRX.bit.RXFFST >= 1 )
			{
			  	t_u16SciData = SciaRegs.SCIRXBUF.all & 0x00FF;
				g_u16Rxbuffer[ g_u16SciRxPoint++ ] = t_u16SciData;
				//确保帧起始码为0x7E，并且帧中间不会出现0x7E
				if( ( g_u16SciRxPoint == 0x01 ) || ( t_u16SciData == SCI_FIRST_CHAR ) )  	
				{
					if ( g_u16SciRxPoint != 0x01 )
					{
						g_u16SciRxPoint = 1;
					}
					if ( t_u16SciData != SCI_FIRST_CHAR ) 
					{
						g_u16SciRxPoint = 0;
					}
				}
				else if( t_u16SciData == SCI_LAST_CHAR )
				{
					g_u16SciRxEnd = 1;
				}		    
				//如果检测到SCI通讯错误，重新初始化SCI		
				if (mSciErrChk())
				{
					InitSci();
					g_u16SciRxPoint = 0; 
					g_u16SciRxEnd = 0;
				}
            }
 		    if( g_u16SciRxEnd )
			{
			    g_u16SciRxEnd = 0;
				g_u16SciCheckChar = g_u16Rxbuffer[1];
				for ( j = 2; j < g_u16SciRxPoint - 3; j++ )
				{
					g_u16SciCheckChar = g_u16SciCheckChar ^ g_u16Rxbuffer[j];
				}
				if ( g_u16SciCheckChar == ucAsc2Hex( g_u16Rxbuffer[g_u16SciRxPoint 
										- 3] , g_u16Rxbuffer[g_u16SciRxPoint - 2] ) )
				{
				    for( i = 2; i < g_u16SciRxPoint; i++ )
				    {
				       g_u16Rxbuffer[i >> 1] = ucAsc2Hex(g_u16Rxbuffer[i - 1],g_u16Rxbuffer[i] );
					   i++;
					}
				}
				if((g_u16Rxbuffer[6] == g_u16MdlAddr) && (g_u16Rxbuffer[5]== 0xE0))
				{
				    if ((((g_u16Rxbuffer[3]<<8) | g_u16Rxbuffer[4]) == 0x1D0) && (g_u16Rxbuffer[2] == uiHeaderSize))
				    {
					    Header->uiLoadAddress = (Uint16 *)((g_u16Rxbuffer[7]<<8) | g_u16Rxbuffer[8]);
						Header->uiLength = (g_u16Rxbuffer[9]<<8) | g_u16Rxbuffer[10];
						return(1);
				    }
				}
			}						
		}
		if( uiPassiveTriggerDownload == 0xF1 )
		{
			g_u16Txbuffer[0] = SCI_FIRST_CHAR;
			g_u16Txbuffer[1] = PROTNOSCI_BL;								//cid
			g_u16Txbuffer[2] = 2;											//data length
			g_u16Txbuffer[3] = 0x01;
	 	 	g_u16Txbuffer[4] = 0xCD;
	 	 	g_u16Txbuffer[5] = 0x00;
	   	 	g_u16Txbuffer[6] = 0x00;
	      	g_u16Txbuffer[7] = 0x81;
	     	g_u16Txbuffer[8] = 0xF1;
		 	g_u16SciTxLength = g_u16Txbuffer[2] + 6;						//sci协议号＋数据长度＋can协议号＋源、目的地址＝6
		 	g_u16SciDataSend = 1;
		 	vSciDataT( g_u16Txbuffer, g_u16SciTxLength );
		}
	}
	return(0);
}
/*****************************************************************************************************
函数名称 :	GetDataBlock
入口参数 :	*uiDestination(数据块存储单元)、t_u16Length(数据长度)、t_u32BinDataAddr(Bin文件中数据地址)
出口参数 :	1(接收到数据块数据)、0(未接收到数据块数据) 
函数功能 :	获取数据块数据 
子函数   :	vStartTimer()、vSendBlockRequest()、TimeIsUp()、ucAsc2Hex() 
******************************************************************************************************/
#pragma CODE_SECTION( GetDataBlock, "FlashBoot" );
Uint16 GetDataBlock( Uint16  *uiDestination, Uint16  t_u16Length, Uint32  t_u32BinDataAddr )
{
	UINT16 t_u16SciData;
	UINT16 t_u16Status = BLOCKACKNOWLEDGE;
	UINT16 uiTry, t_u16ProtoNo;
	UINT16 i, j;
	UINT16 t_u16RxDataCnt = 0;
	g_u16SciRxPoint = 0;	
	for ( uiTry = TRIES; uiTry--; ) 
	{
		StartTimer( TIME_1000mS );
		SendBlockRequest( t_u16Status, t_u32BinDataAddr, t_u16Length);
		while( !TimeIsUp() ) 
		{
			 while(SciaRegs.SCIFFRX.bit.RXFFST >= 1)
			{
			 	t_u16SciData = SciaRegs.SCIRXBUF.all & 0x00FF;
				g_u16Rxbuffer[ g_u16SciRxPoint++ ] = t_u16SciData;
				//确保帧起始码为0x7E，并且帧中间不会出现0x7E
				if( ( g_u16SciRxPoint == 0x01 ) || ( t_u16SciData == SCI_FIRST_CHAR ) )  	
				{
					if( g_u16SciRxPoint != 0x01 )
					{
						g_u16SciRxPoint = 1;
					}
					if( t_u16SciData != SCI_FIRST_CHAR ) 
					{
						g_u16SciRxPoint = 0;
					}
				}
				else if( t_u16SciData == SCI_LAST_CHAR )
				{
					g_u16SciRxEnd = 1;
				}		    
				//如果检测到SCI通讯错误，重新初始化SCI		
				if( mSciErrChk() )
				{
					InitSci();
					g_u16SciRxPoint = 0; 
					g_u16SciRxEnd = 0;
				}
	 		    if( g_u16SciRxEnd )
				{
				    g_u16SciRxEnd = 0;
					t_u16ProtoNo = ( g_u16Rxbuffer[ 3 ] << 8 ) + g_u16Rxbuffer[ 4 ];
					if( t_u16ProtoNo == 0x1D1 )
					{
						t_u16RxDataCnt = 0;
					}
					g_u16SciCheckChar = g_u16Rxbuffer[1];
					for( j = 2; j < g_u16SciRxPoint - 3; j++ )
					{
						g_u16SciCheckChar = g_u16SciCheckChar ^ g_u16Rxbuffer[j];
					}
					if( g_u16SciCheckChar == ucAsc2Hex( g_u16Rxbuffer[g_u16SciRxPoint - 3],
													    g_u16Rxbuffer[g_u16SciRxPoint - 2] ) )
					{
						j = 0;
					    for( i = 2; i < g_u16SciRxPoint; i++ )
					    {
					       g_u16Rxbuffer[i >> 1] = ucAsc2Hex(g_u16Rxbuffer[i - 1], g_u16Rxbuffer[i] );
						   i++;
						   j++;
						}
					}
					if( ( g_u16Rxbuffer[5] == 0xE0 )
					 && ( g_u16Rxbuffer[6] == g_u16MdlAddr ) )
					{
						for( i = 7; i < j; i++ )
						{
							*( uiDestination + t_u16RxDataCnt + i - 7 ) = *( g_u16Rxbuffer + i );
						}
						t_u16RxDataCnt += j - 7;
						if( t_u16RxDataCnt >= t_u16Length )
						{
						    for( i = 1; i < t_u16RxDataCnt; i++ )
						    {
						       uiDestination[i >> 1] = ( uiDestination[i - 1] << 8 ) | uiDestination[i];
							   i++;
							}
						    if( t_u16Length < 128 )
							{
								for( i = 0; i < 65535; i++ );
							}
							return(1);
						}
					}
				}
				StartTimer(TIME_1000mS);
            }			
		}
	}
   	return(0);
}
/**********************************************************************
函数名称 :	PRG_unlock
入口参数 :	无
出口参数 :	无 
函数功能 :	解密码 
子数   :	无 
***********************************************************************/
#pragma CODE_SECTION( PRG_unlock, "FlashBoot" );
void PRG_unlock( void )
{
    // Load the key registers with the current password	
	EALLOW;
	
	CsmRegs.KEY0 = PRG_key0;
	CsmRegs.KEY1 = PRG_key1;
	CsmRegs.KEY2 = PRG_key2;
	CsmRegs.KEY3 = PRG_key3;
	CsmRegs.KEY4 = PRG_key4;
	CsmRegs.KEY5 = PRG_key5;
	CsmRegs.KEY6 = PRG_key6;
	CsmRegs.KEY7 = PRG_key7;

	EDIS;
 	
}
/**********************************************************************
函数名称 :	Load_Code_And_Execute
入口参数 :	无
出口参数 :	无 
函数功能 :	执行SCI下载操作 
子函数   :	无 
***********************************************************************/
#pragma CODE_SECTION( Load_Code_And_Execute, "FlashBoot" );
void Load_Code_And_Execute( void )
{
	Uint16 ErrorType = 0;
	Uint32 t_u32BinDataAddr;
	APPLICATIONHEADER Header;
	PRG_unlock();	
	mWDLedOn();
	//mRedLedOn();
	//mGreenLedOn();
	//mYellowLedOn();		
	t_u32BinDataAddr = 0;
	g_u16MdlAddr = 0;
	for (;;) 
	{		
		if( !GetHeader( &Header, t_u32BinDataAddr, SIZE_OF_BOOTLOADERHEADER ) )
		{
			ErrorType = 0x33;
			goto Reboot;
		}
		t_u32BinDataAddr += SIZE_OF_BOOTLOADERHEADER;		
		if( !Header.uiLength ) 
		{
		   	StartTimer( TIME_1000mS );
		   	while ( !TimeIsUp() );
		    ((void (*)(void))Header.uiLoadAddress)();
	    }	
		if( ( Header.uiLength & 0x0001 ) || ( Header.uiLength > RAMBLOCKSIZE*2 ) )// length=1: 8 bits data 
		{
	    	SendBlockRequest(INVALIDAPPLICATION, t_u32BinDataAddr, Header.uiLength);
	    	goto WaitThenReboot;
		}		
		if( !GetDataBlock( Header.uiLoadAddress, Header.uiLength, t_u32BinDataAddr ) )
		{ 
			ErrorType = 0x66;
			goto Reboot;
		}
		t_u32BinDataAddr += Header.uiLength;		
		mWDLedTwink();
		mSCILedTwink();
		//mRedLedTwink();
		//mGreenLedTwink();
		//mYellowLedTwink();	
	}	
// If we get here, we bombed out on excessive retries.  Shut down the CAN 
// controller, return to the calling routine, and let him sort the mess out.
WaitThenReboot:
   	StartTimer( TIME_1000mS );
   	while ( !TimeIsUp() );
Reboot:
	vSciOtherHandle( ERROR_DCDCDOWN, ErrorType, Header.uiLength );					//发送导致错误的信息
    EALLOW;
    SysCtrlRegs.WDCR = 0;
	EDIS;
    return;
}
/**********************************************************************
函数名称 :	uiWaitPassiveTriggerCommand
入口参数 :	无
出口参数 :	0xF0(接收到下载触发命令)、0(未接收到下载触发命令) 
函数功能 :	等待强制下载触发 
子函数   :	StartTimer()、TimeIsUp()、mSciErrChk()、InitSci()、 
***********************************************************************/
#pragma CODE_SECTION( uiWaitPassiveTriggerCommand, "FlashBoot" );
Uint16 uiWaitPassiveTriggerCommand( void )
{
	Uint16 i;
	UINT16 t_u16SciData;
	StartTimer( TIME_1000mS );
	while( !TimeIsUp() ) 
	{
		 while( SciaRegs.SCIFFRX.bit.RXFFST >= 1 )
		 {
		  	t_u16SciData = SciaRegs.SCIRXBUF.all & 0x00FF;
			g_u16Rxbuffer[ g_u16SciRxPoint++ ] = t_u16SciData;
			//确保帧起始码为0x7E，并且帧中间不会出现0x7E
			if( ( g_u16SciRxPoint == 0x01 ) || ( t_u16SciData == SCI_FIRST_CHAR ) )  	
			{
				if ( g_u16SciRxPoint != 0x01 )
				{
					g_u16SciRxPoint = 1;
				}
				if ( t_u16SciData != SCI_FIRST_CHAR ) 
				{
					g_u16SciRxPoint = 0;
				}
			}
			else if( t_u16SciData == SCI_LAST_CHAR )
			{
				g_u16SciRxEnd = 1;
			}		    
			//如果检测到SCI通讯错误，重新初始化SCI		
			if (mSciErrChk())
			{
				InitSci();
				g_u16SciRxPoint = 0; 
				g_u16SciRxEnd = 0;
			}
         }
 		 if(g_u16SciRxEnd == 1)
		 {
			 g_u16SciRxEnd = 0;
			 for( i = 1; i < g_u16SciRxPoint; i++ )
			 {
			     g_u16Rxbuffer[( i >> 1 ) + 1] = ucAsc2Hex( g_u16Rxbuffer[i], g_u16Rxbuffer[i + 1] );
				 i++;
			 }
			 if( ( g_u16Rxbuffer[1] == PROTNOSCI_BL )
			  && ( g_u16Rxbuffer[2] == 2 )
			  && ( ( ( g_u16Rxbuffer[3] << 8 ) | g_u16Rxbuffer[4] ) == 0x01CD ) 
			  && ( ( ( g_u16Rxbuffer[5] << 8 ) | g_u16Rxbuffer[6] ) == 0xE000 )
			  && ( ( ( g_u16Rxbuffer[7] << 8 ) | g_u16Rxbuffer[8] ) == 0x00F1 ) )
			 {
			      g_u16Txbuffer[0] = SCI_FIRST_CHAR;
				  g_u16Txbuffer[1] = PROTNOSCI_BL;								//cid
            	  g_u16Txbuffer[2] = 2;											//data length
             	  g_u16Txbuffer[3] = 0x01;
             	  g_u16Txbuffer[4] = 0xCD;
             	  g_u16Txbuffer[5] = 0x00;
               	  g_u16Txbuffer[6] = 0x00;
                  g_u16Txbuffer[7] = 0x81;
                  g_u16Txbuffer[8] = 0xF1;
				  g_u16SciTxLength = g_u16Txbuffer[2] + 6;						//sci协议号＋数据长度＋can协议号＋源、目的地址＝6
				  g_u16SciDataSend = 1;
				  vSciDataT( g_u16Txbuffer, g_u16SciTxLength );				  
				  for( i = 100; i--; )											//延时100ms后进入下载数据处理
				  {
				  	DELAY_US(1000);
					Watch_Dog_Kick();
				  }
				  return( 0xF1 );
			 }
		 }	
	}	
	return(0);
}
/**********************************************************************
函数名称 :	BOOT_MAIN
入口参数 :	无
出口参数 :	无 
函数功能 :	程序入口函数 
子函数   :	StartTimer()、TimeIsUp()、mSciErrChk()、InitSci()、 
***********************************************************************/
#pragma CODE_SECTION(BOOT_MAIN,"FlashBoot");
void BOOT_MAIN (void)
{		
	//Initialize System Control: PLL,enable Dog,InitPeripheralClocks
	InitSysCtrl();
	
	// Initalize GPIO: detail info in the DSP280x_Gpio.c file 
	InitGpio();  

	// Clear all interrupts and initialize PIE vector table: Disable CPU interrupts 
	DINT;

	// Disable CPU interrupts and clear all CPU interrupt flags:
	IER = 0x0000;
	IFR = 0x0000;
	InitRAM();
	//Enable Watchdog
	EnableDog();		
	MemCopy(&BootRamfuncsLoadStart, &BootRamfuncsLoadEnd, &BootRamfuncsRunStart);
	
	InitFlash();
	
	InitSci();	
	// Initialize CPU Timers To default State:
	InitCpuTimers();

//	Application_Entry_Point();

	uiPassiveTriggerDownload = 0;	
	if(g_u16FromApplication)
	{
	      Load_Code_And_Execute();
	}
	else
	{
		if( Application_Valid())
		{
			uiPassiveTriggerDownload = uiWaitPassiveTriggerCommand();
			if(uiPassiveTriggerDownload == 0xF1)
			{
				Load_Code_And_Execute();
			}
			else
			{
				Application_Entry_Point();
			}
		}
		else
		{
			for(;;)
			{
				uiPassiveTriggerDownload = uiWaitPassiveTriggerCommand();
				mWDLedTwink();
				//mRedLedTwink();
				//mGreenLedTwink();
				//mYellowLedTwink();
				if(uiPassiveTriggerDownload == 0xF1)
				{
					Load_Code_And_Execute();
				}
			}
		}				
	}	
	return;
}


/*
//===========================================================================
// No more.
//===========================================================================
*/
