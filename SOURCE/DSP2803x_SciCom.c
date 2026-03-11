/*=============================================================================*
 * 
 *
 *  PRODUCT  : 
 *
 *  FILENAME : DSP2803x_SciCom.c
 *  PURPOSE  : DSP28030 Sci communication file.It is used to Rx/Tx
                data with DC/DC.
 *				Running on TMS320LF28030   PFC part                 
 *				External clock is 20MHz, PLL * 6/2 , CPU-Clock 60 MHz	      
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *   2010-05-10      	B000                          Created.  
 *	 
 *----------------------------------------------------------------------------
 *  GLOBAL VARIABLES
 *    NAME                                    DESCRIPTION
 *    detail information refer to DSP280x_Device.h      
 *      
 *----------------------------------------------------------------------------
 *  GLOBAL FUNCTIONS
 *    NAME                                    DESCRIPTION
 *    
 *    
 *============================================================================*/
 
#include "DSP280x_Device.h"     // DSP280x Headerfile Include File 


/*******************************************************************************
*variables definition:these variables only can use in this file 														  
*******************************************************************************/
static Uint16 s_u16ScisendData;
static Uint16 s_u16Translate_length;
static Uint16 s_u16Tr_point;
static Uint16 s_u16Re_point;
static unsigned char s_ucSendCheckChar;
static unsigned char s_ucReceiveCheckChar;
static unsigned char ucCom_Txbuffer[40];///[30] ;
static unsigned char ucCom_Rxbuffer[40];///[30] ;
static unsigned char s_ucReceive_ok;
static unsigned char s_ucTest_ok ;

static UINT16 s_u16SysaTemp;
static INT16  s_i16SysbTemp;
static Uint16 s_u16MemWrAddr;
static Uint16 s_u16MemWrValue;
static Uint16 s_u16MemRdAddr0;
static Uint16 s_u16MemRdAddr1;
static Uint16 s_u16MemAddr0Value;
static Uint16 s_u16MemAddr1Value;


//ubitfloat g_u16SysaTemp;
//ubitfloat g_u16SysbTemp;
/*******************************************************************************
*globle variables definition:these variables  can use in all of the files 														  
*******************************************************************************/
extern Uint16 g_u16SendCid;
Uint16 g_u16EpromWrAddr;
int g_u16EpromWrValue;
ubitfloat g_lq10EpromWrValue; 
//Uint16  uiSciComFail;
int        iSciComFailCount;
//Uint16  uiSciComFailTime;
unsigned char g_ucScisendFlag = 0;


//unsigned char 	asc_hex(unsigned char ascl, unsigned char	asch);
//unsigned int 	hex_asc( unsigned char hex	);
void 	txd_asc(unsigned int len);	 


/*****************************************************************************
 *FUNCTION: vSendSciData  
 *PURPOSE:  send the data to DC/DC                                                    
 *INPUT:  void
 *global vars:  
 *RETURN: void
 *CALLS: 
 *CALLED BY: main()
 *Author:
 *Date:                                
 ****************************************************************************/
void  vSendSciData(void)		    
{
	Uint16 i;
	ubitint  com_int;
    
	if(g_ucScisendFlag == 1)//1: sci send; 0: clear;
	{		
		g_ucScisendFlag = 0;//1: sci send; 0: clear;				

	//---------------------------------------------------------------	
	//sci initiate:
		//---------------------------------------------------------------	
		//cid select:
		if (g_u16SendCid == 0x01)//cid
		{
			ucCom_Txbuffer[1] = 0x01;//cid
			ucCom_Txbuffer[2] = 11;//data length	
			s_u16Translate_length = ucCom_Txbuffer[2] + 2;//length

     		ucCom_Txbuffer[3] = (Uint16)((g_lq10VacABDisp.lData >> 5)/ 256);
     		ucCom_Txbuffer[4] = (Uint16)((g_lq10VacABDisp.lData >> 5) % 256);//32*Vab
			ucCom_Txbuffer[5] = (Uint16)((g_lq10VacBCDisp.lData >> 5)/ 256);
	       	ucCom_Txbuffer[6] = (Uint16)((g_lq10VacBCDisp.lData >> 5) % 256);//32*Vbc
			ucCom_Txbuffer[7] = (Uint16)((g_lq10VacCADisp.lData >> 5)/ 256);
			ucCom_Txbuffer[8] = (Uint16)((g_lq10VacCADisp.lData >> 5) % 256);//32*Vca
						
			ucCom_Txbuffer[9] = g_u16MdlStatus.all >> 8;		
			ucCom_Txbuffer[10] = g_u16MdlStatus.all & 0x00FF;//pfc status

//			ucCom_Txbuffer[11] = (Uint16)(g_lq10PfcPowerDisp.lData >> 17);	
			ucCom_Txbuffer[11] = (Uint16)((g_u16TempPfcDisp >> 5) + 50);
			ucCom_Txbuffer[12] = (Uint16)(g_lq10PfcVpDisp.lData >> 11);
			ucCom_Txbuffer[13] = (Uint16)(g_lq10PfcVnDisp.lData >> 11);
      	}
/*
      	else if (g_u16SendCid == 2)//cid
		{
			ucCom_Txbuffer[1] = 2;//cid
			ucCom_Txbuffer[2] = 9;//data length	
			s_u16Translate_length = ucCom_Txbuffer[2] + 2;//length

     		ucCom_Txbuffer[3] = (Uint16)(g_lq10PfcVpDisp.lData >> 13);  //send Vp with Q5
     		ucCom_Txbuffer[4] = (Uint16)((g_lq10PfcVpDisp.lData >> 5) & 0x00FF);
			ucCom_Txbuffer[5] = (Uint16)(g_lq10PfcVnDisp.lData >> 13);  //send Vn with Q5
	       	ucCom_Txbuffer[6] = (Uint16)((g_lq10PfcVnDisp.lData >> 5) & 0x00FF);
			ucCom_Txbuffer[7] = (Uint16)((g_lq10TempAmbiDisp.lData  + ((long)50 << 10)) >> 10); //send temp with Q8
			ucCom_Txbuffer[8] = (Uint16)(((g_lq10TempAmbiDisp.lData + ((long)50 << 10)) >> 2) & 0x00FF);			
			ucCom_Txbuffer[9] = (Uint16)((g_lq10TempDc.lData  + ((long)50 << 10)) >> 10);
			ucCom_Txbuffer[10] = (Uint16)(((g_lq10TempDc.lData + ((long)50 << 10)) >> 2) & 0x00FF);
			ucCom_Txbuffer[11] = (Uint16)((g_lq10TempPfcDisp.lData + ((long)50 << 10)) >> 10);
      	}
*/      	     			
		else if (g_u16SendCid == 0x0B)//cid
      	{
			ucCom_Txbuffer[1] = 0x0B;//cid
			ucCom_Txbuffer[2] = 4;//data length				
			s_u16Translate_length = ucCom_Txbuffer[2] + 2;//length

			ucCom_Txbuffer[3] = s_u16MemAddr0Value >> 8;		
			ucCom_Txbuffer[4] = s_u16MemAddr0Value & 0x00FF;//memory read address0
			ucCom_Txbuffer[5] = s_u16MemAddr1Value >> 8;		
			ucCom_Txbuffer[6] = s_u16MemAddr1Value & 0x00FF;//memory read address1
    	}
    	//ls 20130801
		else if (g_u16SendCid == 0x0C)//cid
      	{
			ucCom_Txbuffer[1] = 12;//cid
			ucCom_Txbuffer[2] = 2;//data length	//2<--1,for test,qiu			
			s_u16Translate_length = ucCom_Txbuffer[2] + 2;//length  
		
			ucCom_Txbuffer[3] = g_u16VersionNoSw >> 8;
			ucCom_Txbuffer[4] = g_u16VersionNoSw & 0x00FF;
			
    	}	 
/*
		else if (g_u16SendCid == 20)//cid
      	{
			ucCom_Txbuffer[1] = 20;//cid
			ucCom_Txbuffer[2] = 4;//data length				
			s_u16Translate_length = ucCom_Txbuffer[2] + 2;//length

			ucCom_Txbuffer[3] = g_u16EpromRdAddr >> 8;		
			ucCom_Txbuffer[4] = g_u16EpromRdAddr & 0x00FF;//eeprom read address
			ucCom_Txbuffer[5] = g_u16EpromRdValue >> 8;		
			ucCom_Txbuffer[6] = g_u16EpromRdValue & 0x00FF;//eeprom read containt
    	}	
*/
		//---------------------------------------------------------------	
       	//data convert:
       	txd_asc(s_u16Translate_length);//1 hex -> 2 ascii
		s_u16Translate_length = s_u16Translate_length * 2;//1 hex -> 2 ascii
		//---------------------------------------------------------------	
		//check code initiate:
		s_ucSendCheckChar = ucCom_Txbuffer[1];//check code
		for (i = 2;i < s_u16Translate_length + 1;i++)//data
		{
			s_ucSendCheckChar = s_ucSendCheckChar ^ ucCom_Txbuffer[i];//xor check code
		}
		com_int.id = uiHex2AscPointer(s_ucSendCheckChar);//check code -> 2 ascii
		ucCom_Txbuffer[s_u16Translate_length + 1] = com_int.bitdata.highchar; 		
		ucCom_Txbuffer[s_u16Translate_length + 2] = com_int.bitdata.lowchar;//check code 
		//---------------------------------------------------------------	
		//eoi,soi initiate:
   		ucCom_Txbuffer[s_u16Translate_length + 3] = 0x0d;//eoi (end of information) 
		ucCom_Txbuffer[0] = 0x7e;//soi (start of information)
		//---------------------------------------------------------------	
		s_u16Tr_point = 0;//address
		s_u16ScisendData = 1;//1: sci send; 0: clear;		
	//---------------------------------------------------------------	
	//sci led flash:
		if(s_ucTest_ok == 1)       
		{
//	       GpioDataRegs.GPASET.bit.GPIO11 = 1;//sci led off -> on
	       mSCILedOn();
	       s_ucTest_ok = 0;
		}
  		else
       	{
//			GpioDataRegs.GPACLEAR.bit.GPIO11 = 1;//sci led on -> off
	  		mSCILedOff();
	  		s_ucTest_ok = 1;
   		}	
	//---------------------------------------------------------------	
	}     
	
//---------------------------------------------------------------	
//sci send:
	if (s_u16ScisendData)//1: sci send; 0: clear;
	{
		if (SciaRegs.SCICTL2.all & 0x80)//TXRDY: 1: SCITXBUF is ready to receive the next character; 0: SCITXBUF is full;  
		{		  
			if ((s_u16Tr_point >= s_u16Translate_length + 4) || (s_u16Translate_length > 100))
			//length error
			{
				s_u16Tr_point = 0;//address	   
				s_u16ScisendData = 0;//1: sci send; 0: clear;
			}
/*			else if (s_u16Tr_point >= s_u16Translate_length + 4)
			//sci end
			{
				if(g_u16SendCid == 1)   //cid 2 will be sent after the cid 1 send over
				{
					g_u16SendCid = 2;
					g_ucScisendFlag = 1;
				}
				s_u16Tr_point = 0;//address	   
				s_u16ScisendData = 0;//1: sci send; 0: clear;
			}
*/
			else
			//sci send
			{
				SciaRegs.SCITXBUF = ucCom_Txbuffer[s_u16Tr_point++];//transmit data buffer register: TXDT0-7
			}		   				
		}
	}
//---------------------------------------------------------------	
}


/*****************************************************************************
 *FUNCTION: vGetSciData  
 *PURPOSE:  receive the data from DC/DC                                                    
 *INPUT:  void
 *global vars:  
 *RETURN: void
 *CALLS: 
 *CALLED BY: main()
 *Author:
 *Date:                                
 ****************************************************************************/

void  vGetSciData(void)		  
{   
	unsigned char data;
	Uint16 j;
	unsigned int  *  p;
	ubitfloat Temp;
	ubitfloat fTempa;
	ubitfloat fTempb;
	asm(" NOP");
	
//---------------------------------------------------------------	
//receive data:
    while(SciaRegs.SCIFFRX.bit.RXFFST >= 1)//x: receive fifo has x words;
	{
	//---------------------------------------------------------------	
	//receive all:
		data = SciaRegs.SCIRXBUF.all;//receive data buffer; RXDT7-0;
 		if (s_u16Re_point > 100)		 
     	//length error
   		{			
			s_u16Re_point = 0;//address  
			return; 
		}				    
 		ucCom_Rxbuffer[s_u16Re_point] = data;//receive data		    
 		s_u16Re_point++;	
	//---------------------------------------------------------------	
	//soi (start of information) address:   
 		if ( (s_u16Re_point == 0x01) || (data == 0x7e) )  
		{
			if (s_u16Re_point != 0x01)
			//data error
			{
				s_u16Re_point = 1;//head data address
           	}
        	if ( data != 0x7e ) 
           	//dress error
           	{
	      		s_u16Re_point = 0;//soi (start of information) address
           	}
   		} 
	//eoi (end of information) address: 
  		else if (data == 0x0d)		
   		{
	    	s_ucReceive_ok = 1;//1: receive secceed; 0: receive fail or clear;			    	
   		}  
	//---------------------------------------------------------------	
   	}
//---------------------------------------------------------------	
//receive fail:
	if (SciaRegs.SCIRXST.bit.RXERROR)//1: error flags set; 0: no error flags set;
	{
/*		SciaRegs.SCICCR.all = 0x0027;//one stop bits; odd parity; parity enabled; loop back test mode enabled; idle-line mode protocol selected; 8 bits character length;   
		SciaRegs.SCICTL1.all = 0x0003;//transmitter enabled; send received characters to SCIRXEMU and SCIRXBUF;   
		SciaRegs.SCICTL2.all = 0x0000;//disabled; 
		
		SciaRegs.SCIHBAUD = 0x0000;  		
		SciaRegs.SCILBAUD = 0x0030;//sci asynchronous baud = LSPCLK / ( ( 162 +1 ) *8 );		
		
		SciaRegs.SCIRXBUF.all= 0x00;//sci receive data buffer register; RXDT7-0;
		SciaRegs.SCITXBUF = 0x00;//transmit data buffer register; TXDT7-0;
		SciaRegs.SCICTL1.all = 0x0023;//sw reset;
*/
		///-change for PFC SCI BOOTLOADER
		InitSciPointer();
				
		s_u16Re_point = 0;//soi (start of information) address; 
		s_ucReceive_ok = 0;//1: receive secceed; 0: receive fail or clear;
	}
//---------------------------------------------------------------	
//receive succeed:
	if (s_ucReceive_ok)//1: receive secceed; 0: receive fail or clear;
   	{              
		s_ucReceive_ok = 0;//1: receive secceed; 0: receive fail or clear;			

		s_ucReceiveCheckChar = ucCom_Rxbuffer[1];//check code
		for (j = 2;j < s_u16Re_point - 3;j++)
		{
			s_ucReceiveCheckChar = s_ucReceiveCheckChar ^ ucCom_Rxbuffer[j];//xor check code
		}				
		//xor check code right:	
		if ( s_ucReceiveCheckChar == ucAsc2HexPointer( ucCom_Rxbuffer[s_u16Re_point - 3],ucCom_Rxbuffer[s_u16Re_point - 2]) )
		{
   			g_u16MdlStatus.bit.SCIFAIL = 0;
   			//uiSciComFailTime = 0;//sci fail clear; 5ms; 5ms*400=2s for one time;
			//iSciComFailCount = 0;//sci fail clear; 2s; 2s*10=20s for one time;
   			g_u16SciFailTime = 0;
		//---------------------------------------------------------------	
       	//data convert:
			for ( j = 2; j < s_u16Re_point;j++)
			{
				ucCom_Rxbuffer[j>>1] = ucAsc2HexPointer(ucCom_Rxbuffer[j-1], ucCom_Rxbuffer[j]);//2 ascii -> 1 hex
				j++ ;
			}
/*			//老架构测试用，新架构暂不加入。			
			if(ucCom_Rxbuffer[1]==8)
			{
				uitestflag=1;
			}
                    
*/	
       	//cid select:
			switch ( ucCom_Rxbuffer[1] )//cid;		
			{	
//				ubitfloat lq10Temp,lq10Temp1;
/*
				case 1://cid
					if(g_u16MdlCtrl.bit.INCALIBR == CALIBRA_RUN_MODE)
					{
						g_lq10PfcVoltSet.lData = ((long)(((ucCom_Rxbuffer[3] & 0x00FF)<<8) | (ucCom_Rxbuffer[4] & 0x00FF))) << 10;//pfc bus voltage set (come form dcdc);
					}
					g_u16DcVoltA1 = g_u16DcVoltA;
					g_u16MdlCtrl.all = ((ucCom_Rxbuffer[5] & 0x00FF)<<8) | (ucCom_Rxbuffer[6] & 0x00FF);//pfc control;								
					//g_u16DcVolt = (((ucCom_Rxbuffer[7] & 0x00FF) << 8) | (ucCom_Rxbuffer[8] & 0x00FF)) >> 8;//dc voltage;
//					g_u16DcVoltA = (((ucCom_Rxbuffer[7] & 0x00FF) << 8) | (ucCom_Rxbuffer[8] & 0x00FF));//dc voltage;
					g_lq10TempAmbiDisp.lData = ((ucCom_Rxbuffer[7] & 0x00FF) << 10);
					g_lq10TempDcDisp.lData = ((ucCom_Rxbuffer[8] & 0x00FF) << 10);
					g_lq10SetVolt.lData = (((ucCom_Rxbuffer[9] & 0x00FF)<<8) | (ucCom_Rxbuffer[10] & 0x00FF) << 5);
					
					g_lq2MdlCurr.lData = ucCom_Rxbuffer[11] & 0x00FF;//dc current;
					g_lq2MdlCurrMax.lData = ((ucCom_Rxbuffer[12] & 0x00FF) << 1);//dc current peak value;
					IsrVars.u16PermitOverAc = !g_u16MdlCtrl.bit.ALLOWACOV;	
					g_lq10MdlVolt.lData = (((ucCom_Rxbuffer[13] & 0x00FF)<<8) | (ucCom_Rxbuffer[14] & 0x00FF) << 5);
					g_u16DcdcCurrRate = ucCom_Rxbuffer[15] & 0x00FF;
					g_u16SendCid = 1;//cid
					g_ucScisendFlag = 1;//1: sci send; 0: clear;
*/					
				case 0x01://cid
					if(g_u16MdlCtrl.bit.INCALIBR == CALIBRA_RUN_MODE)
					{
						Temp.lData = (INT32)(((ucCom_Rxbuffer[3] & 0x00FF)<<8) | (ucCom_Rxbuffer[4] & 0x00FF));
						g_lq10PfcVoltSet.lData = (INT32)(Temp.lData << 10);//pfc bus voltage set (come form dcdc);
					}
//					g_u16DcVoltA1 = g_u16DcVoltA;
					g_u16MdlCtrl.all = ((ucCom_Rxbuffer[5] & 0x00FF)<<8) | (ucCom_Rxbuffer[6] & 0x00FF);//pfc control;								
					//g_u16DcVolt = (((ucCom_Rxbuffer[7] & 0x00FF) << 8) | (ucCom_Rxbuffer[8] & 0x00FF)) >> 8;//dc voltage;
//					g_u16DcVoltA = (((ucCom_Rxbuffer[7] & 0x00FF) << 8) | (ucCom_Rxbuffer[8] & 0x00FF));//dc voltage;
					Temp.lData = (INT32)(ucCom_Rxbuffer[7] & 0x00FF);
					g_lq10TempAmbiDisp.lData = (INT32)(Temp.lData << 10);
					Temp.lData = (INT32)(ucCom_Rxbuffer[8] & 0x00FF);
					g_lq10TempDcDisp.lData = (INT32)(Temp.lData << 10);
					Temp.lData = (INT32)((ucCom_Rxbuffer[9] & 0x00FF)<<8) | (ucCom_Rxbuffer[10] & 0x00FF);
					g_lq10SetVolt.lData = (INT32)(Temp.lData << 5);
					g_lq2MdlCurr.lData = ucCom_Rxbuffer[11] & 0x00FF;//dc current;
					g_lq2MdlCurrMax.lData = ((ucCom_Rxbuffer[12] & 0x00FF) << 1);//dc current peak value;
					IsrVars.u16PermitOverAc = !g_u16MdlCtrl.bit.ALLOWACOV;	
					Temp.lData = (INT32)((ucCom_Rxbuffer[13] & 0x00FF)<<8) | (ucCom_Rxbuffer[14] & 0x00FF);
					g_lq10MdlVolt.lData = (INT32)(Temp.lData << 5);
					g_u16DcdcCurrRate = ucCom_Rxbuffer[15] & 0x00FF;
					
					g_u16DcMosTemp = ((ucCom_Rxbuffer[16] & 0x00FF)<<8) | (ucCom_Rxbuffer[17] & 0x00FF);//dc mos temp control of fan;	

					//g_lq10PFCSetVoltTrue.lData = ((ucCom_Rxbuffer[18] & 0x00FF)<<8) | (ucCom_Rxbuffer[19] & 0x00FF);

					g_u16SendCid = 0x01;//cid
					g_ucScisendFlag = 1;//1: sci send; 0: clear;
										
					break;

//================= added by  =============================================================================
				case 0x02:// UP采样校准系数
					/*s_u16SysaTemp = (UINT16)((ucCom_Rxbuffer[3] & 0x00FF ) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);
					s_i16SysbTemp = (INT16)((((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF)));

					g_u16SendCid = 0x02;
																			
					fTempa.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10DcUpConSysa.lData);		
					fTempb.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10DcUpConSysb.lData) + 0.0078125 * ((float)s_i16SysbTemp);
					if((fTempa.fd > 0.7) && (fTempa.fd <1.2) && (fTempb.fd > (-40)) && (fTempb.fd <80))
					{
						g_lq0DcUpConSysa.fd = fTempa.fd;
						g_lq0DcUpConSysb.fd = fTempb.fd;
						g_lq10DcUpConSysa.lData = (long)(g_lq0DcUpConSysa.fd * 1024);
						g_lq10DcUpConSysb.lData = (long)(g_lq0DcUpConSysb.fd * 1024);
						g_u16EpromWr.bit.VPFCUPCONA = 1;
						g_u16EpromWr.bit.VPFCUPCONB = 1;
					}*/					
					break;
//==================================================================================================================	

//================= added by  =============================================================================
				case 0x03:// DN采样校准系数
					/*s_u16SysaTemp = (UINT16)((ucCom_Rxbuffer[3] & 0x00FF ) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);
					s_i16SysbTemp = (INT16)((((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF)));

					g_u16SendCid = 3;
																			
					fTempa.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10DcDnConSysa.lData);		
					fTempb.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10DcDnConSysb.lData) + 0.0078125 * ((float)s_i16SysbTemp);
					if((fTempa.fd > 0.7) && (fTempa.fd <1.2) && (fTempb.fd > (-40)) && (fTempb.fd <80))
					{
						g_lq0DcDnConSysa.fd = fTempa.fd;
						g_lq0DcDnConSysb.fd = fTempb.fd;
						g_lq10DcDnConSysa.lData = (long)(g_lq0DcDnConSysa.fd * 1024);
						g_lq10DcDnConSysb.lData = (long)(g_lq0DcDnConSysb.fd * 1024);
						g_u16EpromWr.bit.VPFCDNCONA = 1;
						g_u16EpromWr.bit.VPFCDNCONB = 1;
					}*/					
					break;
//==================================================================================================================	


				
				case 0x05://cid  0x03
					s_u16SysaTemp = (UINT16)((ucCom_Rxbuffer[3] & 0x00FF ) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);//input a phase voltage adjust coefficient a <<10;
					s_i16SysbTemp = (INT16)((((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF)) );//input a phase voltage adjust coefficient b <<7;

					g_u16SendCid = 5;//cid
																	
				//	s_u16SysbTemp.lData \
			    //	= _IQ10mpy(g_lq10AcabSampSysb.lData,s_u16SysaTemp.lData)\
			    // 	+  s_u16SysbTemp.lData;
				//	s_u16SysaTemp.lData =  _IQ10mpy(s_u16SysaTemp.lData,g_lq10AcabSampSysa.lData);
					
					//1>>10=0.0009765625; 1>>7=0.0078125;
					//1>>20=0.0000009537
					fTempa.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10AcabSampSysa.lData);//input a phase voltage adjust coefficient a; 			
					fTempb.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10AcabSampSysb.lData) + 0.0078125 * ((float)s_i16SysbTemp);//input a phase voltage adjust coefficient b;
					if((fTempa.fd > 0.7) && (fTempa.fd <1.2) && (fTempb.fd > (-40)) && (fTempb.fd <80))
//					if((s_u16SysaTemp.lData > (INT32)716) && (s_u16SysaTemp.lData < (INT32)1229) 
//						&& (s_u16SysbTemp.lData > (INT32)(-40960)) && (s_u16SysbTemp.lData < (INT32)81920))
					//0.8<a<1.2; -40<b<40;
					{
						g_u16EpromWr.bit.VOLTABSYSA = 1;//eeprom flag set;
						g_u16EpromWr.bit.VOLTABSYSB = 1;//eeprom flag set;
						g_lq0AcabSampSysa.fd = fTempa.fd;//input a phase voltage adjust coefficient a;
						g_lq0AcabSampSysb.fd = fTempb.fd;//input a phase voltage adjust coefficient b;
						g_lq10AcabSampSysa.lData = (long)(g_lq0AcabSampSysa.fd * 1024);//input a phase voltage adjust coefficient a;
						g_lq10AcabSampSysb.lData = (long)(g_lq0AcabSampSysb.fd * 1024);//input a phase voltage adjust coefficient b;
					}											
					break;						
														

				case 0x06:
					s_u16SysaTemp = (UINT16)((ucCom_Rxbuffer[3] & 0x00FF ) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);//input a phase voltage adjust coefficient a <<10;
					s_i16SysbTemp = (INT16)((((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF)) );//input a phase voltage adjust coefficient b <<7;

					g_u16SendCid = 6;

				//	s_u16SysbTemp.lData \
			    //	= _IQ10mpy(g_lq10AccaSampSysb.lData,s_u16SysaTemp.lData)\
			    // 	+  s_u16SysbTemp.lData;
				//	s_u16SysaTemp.lData =  _IQ10mpy(s_u16SysaTemp.lData,g_lq10AccaSampSysa.lData);
					
												
								
					fTempa.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10AcbcSampSysa.lData);//input a phase voltage adjust coefficient a; 			
					fTempb.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10AcbcSampSysb.lData) + 0.0078125 * ((float)s_i16SysbTemp);//input a phase voltage adjust coefficient b;
					if((fTempa.fd > 0.7) && (fTempa.fd <1.2) && (fTempb.fd > (-40)) && (fTempb.fd <80))
//					if((s_u16SysaTemp.lData > (INT32)716) && (s_u16SysaTemp.lData < (INT32)1229) 
//						&& (s_u16SysbTemp.lData > (INT32)(-40960)) && (s_u16SysbTemp.lData < (INT32)81920))
					{
						g_lq0AcbcSampSysa.fd = fTempa.fd;
						g_lq0AcbcSampSysb.fd = fTempb.fd;
						g_lq10AcbcSampSysa.lData = (long)(g_lq0AcbcSampSysa.fd * 1024);
						g_lq10AcbcSampSysb.lData = (long)(g_lq0AcbcSampSysb.fd * 1024);
		 				g_u16EpromWr.bit.VOLTBCSYSA = 1;
						g_u16EpromWr.bit.VOLTBCSYSB = 1;
					}			
					break;				
								
				case 0x07:
					s_u16SysaTemp = (UINT16)((ucCom_Rxbuffer[3] & 0x00FF ) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);//input a phase voltage adjust coefficient a <<10;
					s_i16SysbTemp = (INT16)((((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF)));//input a phase voltage adjust coefficient b <<7;

					g_u16SendCid = 7;
				//	s_u16SysbTemp.lData \
			    //	= _IQ10mpy(g_lq10AcbcSampSysb.lData,s_u16SysaTemp.lData)\
			    // 	+  s_u16SysbTemp.lData;
				//	s_u16SysaTemp.lData =  _IQ10mpy(s_u16SysaTemp.lData,g_lq10AcbcSampSysa.lData);
					
												
								
					fTempa.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10AccaSampSysa.lData);//input a phase voltage adjust coefficient a; 			
					fTempb.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10AccaSampSysb.lData) + 0.0078125 * ((float)s_i16SysbTemp);//input a phase voltage adjust coefficient b;
					if((fTempa.fd > 0.7) && (fTempa.fd <1.2) && (fTempb.fd > (-40)) && (fTempb.fd <80))
//					if((s_u16SysaTemp.lData > (INT32)716) && (s_u16SysaTemp.lData < (INT32)1229) 
//						&& (s_u16SysbTemp.lData > (INT32)(-40960)) && (s_u16SysbTemp.lData < (INT32)81920))
					{
						g_lq0AccaSampSysa.fd = fTempa.fd;
						g_lq0AccaSampSysb.fd = fTempb.fd;
						g_lq10AccaSampSysa.lData = (long)(g_lq0AccaSampSysa.fd * 1024);
						g_lq10AccaSampSysb.lData = (long)(g_lq0AccaSampSysb.fd * 1024);
		 				g_u16EpromWr.bit.VOLTCASYSA = 1;
						g_u16EpromWr.bit.VOLTCASYSB = 1;
					}					
					break;
//================= added by  =============================================================================
				case 8:// UP采样校准系数
					/*s_u16SysaTemp = (UINT16)((ucCom_Rxbuffer[3] & 0x00FF ) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);
					s_i16SysbTemp = (INT16)((((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF)));

					g_u16SendCid = 8;
																			
					fTempa.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10DcUpSampSysa.lData);		
					fTempb.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10DcUpSampSysb.lData) + 0.0078125 * ((float)s_i16SysbTemp);
					if((fTempa.fd > 0.7) && (fTempa.fd <1.2) && (fTempb.fd > (-40)) && (fTempb.fd <80))
					{
						g_lq0DcUpSampSysa.fd = fTempa.fd;
						g_lq0DcUpSampSysb.fd = fTempb.fd;
						g_lq10DcUpSampSysa.lData = (long)(g_lq0DcUpSampSysa.fd * 1024);
						g_lq10DcUpSampSysb.lData = (long)(g_lq0DcUpSampSysb.fd * 1024);
		 				g_u16EpromWr.bit.VPFCUPSYSA = 1;
						g_u16EpromWr.bit.VPFCUPSYSB = 1;
					}*/					
					break;
//==================================================================================================================	

//================= added by  =============================================================================
				case 9:// DN采样校准系数
					/*s_u16SysaTemp = (UINT16)((ucCom_Rxbuffer[3] & 0x00FF ) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);
					s_i16SysbTemp = (INT16)((((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF)));

					g_u16SendCid = 9;
																			
					fTempa.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10DcDnSampSysa.lData);		
					fTempb.fd = 0.0000009537 * ((float)s_u16SysaTemp) * ((float)g_lq10DcDnSampSysb.lData) + 0.0078125 * ((float)s_i16SysbTemp);
					if((fTempa.fd > 0.7) && (fTempa.fd <1.2) && (fTempb.fd > (-40)) && (fTempb.fd <80))
					{
						g_lq0DcDnSampSysa.fd = fTempa.fd;
						g_lq0DcDnSampSysb.fd = fTempb.fd;
						g_lq10DcDnSampSysa.lData = (long)(g_lq0DcDnSampSysa.fd * 1024);
						g_lq10DcDnSampSysb.lData = (long)(g_lq0DcDnSampSysb.fd * 1024);
						g_u16EpromWr.bit.VPFCDNSYSA = 1;
						g_u16EpromWr.bit.VPFCDNSYSB = 1;
					}*/					
					break;
//==================================================================================================================	

				//case8&case9变量在代码中没有用到,因此这部分不更改.								
/*				case 8://cid
					s_u16SysaTemp.lData = (INT32)((ucCom_Rxbuffer[3] & 0x00FF ) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);//PFC voltage adjust coefficient a <<10;
					
					g_u16SendCid = 8;

					s_u16SysaTemp.lData =  _IQ10mpy(s_u16SysaTemp.lData,g_lq10VpfcAllSampSys.lData);
					if((s_u16SysaTemp.lData > (INT32)819) && (s_u16SysaTemp.lData < (INT32)1229))
					{
						g_lq10VpfcAllSampSys.lData = s_u16SysaTemp.lData;
						g_u16EpromWr.bit.VPFCALLSYS = 1; 
					} 								
					break;
		*/

				case 0x0A://cid
					s_u16MemWrAddr = ((ucCom_Rxbuffer[3] & 0x00FF) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);//memory write address
					s_u16MemWrValue = ((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF);//memory write containt
					g_u16SendCid = 10;//cid								
					p = (unsigned int *)s_u16MemWrAddr;
					*p = s_u16MemWrValue;//memory write containt
					break;

				case 0x0B://cid
					s_u16MemRdAddr0 = ((ucCom_Rxbuffer[3] & 0x00FF) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);//memory read containt0
					s_u16MemRdAddr1 = ((ucCom_Rxbuffer[5] & 0x00FF) << 8) | (ucCom_Rxbuffer[6] & 0x00FF);//memory read containt1
					g_u16SendCid = 11;//cid
					g_ucScisendFlag = 1;//1: sci send; 0: clear; 
					p = (unsigned int *)s_u16MemRdAddr0;
					s_u16MemAddr0Value = *p;//memory read containt0
					p = (unsigned int *)s_u16MemRdAddr1;
					s_u16MemAddr1Value = *p;//memory read containt1
					break;
/*
				case 12://cid
					lq10Temp.lData = 0;
					lq10Temp1.lData = 0;
					lq10Temp.iData.iLD = ((ucCom_Rxbuffer[3] & 0x00FF) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);
					lq10Temp1.iData.iLD = ((ucCom_Rxbuffer[5] & 0x00FF)<<8) | (ucCom_Rxbuffer[6] & 0x00FF);						
					vUpDownLimit(&lq10Temp.lData,680,650);
  //					IsrVars.u16VpfcTBPRD = lq10Temp.iData.iLD;
					vUpDownLimit(&lq10Temp1.lData,10864,10384);
					//IsrVars.u16VpfcPWMMax = lq10Temp1.iData.iLD;
					if(g_u16ActionReady >= NORMAL_RUN_STATE)
					{
						IsrVars.u16VpfcPWMMax = lq10Temp1.iData.iLD;
//						EPwm1Regs.TBPRD = IsrVars.u16VpfcTBPRD;
//						EPwm2Regs.TBPRD = IsrVars.u16VpfcTBPRD;
//						EPwm3Regs.TBPRD = IsrVars.u16VpfcTBPRD;
//						EPwm4Regs.TBPRD = (UINT16)(IsrVars.u16VpfcTBPRD>>1);
//						CputoClaVar._u16PfcPWMMax = (UINT16)(IsrVars.u16VpfcPWMMax >> 4)+1;
						g_u16PfcPwmPermit = IsrVars.u16VpfcPWMMax;
						CputoClaVar._u16PfcPwmPermit = g_u16PfcPwmPermit;
					
					}
					else
					{
						IsrVars.u16VpfcPWMMax = 10640;
//						EPwm1Regs.TBPRD = EPWM1_TIMER_TBPRD;
//						EPwm2Regs.TBPRD = EPWM1_TIMER_TBPRD;
//						EPwm3Regs.TBPRD = EPWM1_TIMER_TBPRD;
//						EPwm4Regs.TBPRD = EPWM4_TIMER_TBPRD;
//						CputoClaVar._u16PfcPWMMax = 666;
						g_u16PfcPwmPermit = IsrVars.u16VpfcPWMMax;
						CputoClaVar._u16PfcPwmPermit = g_u16PfcPwmPermit;
					}
					break;						
														
*/
				//ls 2013.8.1
				case 0x0C:
					g_u16SendCid = 0x0C;//cid
					g_ucScisendFlag = 1;//1: sci send; 0: clear;
					break;
				case 0x10:
					
					break;				
								
				case 0x11:
			
					break;

				case 0x12:
		
					break;

				case 0x14://cid
					g_u16EpromWrAddr = ((ucCom_Rxbuffer[3] & 0x00FF) << 8) | (ucCom_Rxbuffer[4] & 0x00FF);//eeprom write address
					//g_lq10EpromWrValue.lData = (INT32)(((ucCom_Rxbuffer[5] & 0xFFFF)<<8) | (ucCom_Rxbuffer[6] & 0x00FF));// << 3;//eeprom write containt
					g_u16EpromWrValue = ((((ucCom_Rxbuffer[5] & 0x00FF)<<8) | (ucCom_Rxbuffer[6] & 0x00FF)));// << 3;//eeprom write containt
					g_lq10EpromWrValue.lData = (INT32)(g_u16EpromWrValue);
					g_u16SendCid = 20;//cid								
					g_u16EpromWr.bit.WRITEFLAG = 1;//eeprom flag set;
					break;
				case 0x16:

					mPfcOff();
					mRelayAOpen();	//Main relay A Open (defalt open)
					mRelayCOpen();	//Main relay C Open (defalt open)
					mPFCfailOn();
					mSCILedOff();
					mWDLedOff();

				//	mLEDClearOn();
				//	mRedLedOff();
				//	mYellowLedOff();
				//	mGreenLedOff();

				    DINT;
				    IER = 0x0000;
				    IFR = 0x0000;

				    EALLOW;
				    Cla1Regs.MCTL.bit.HARDRESET = 1;
				    EDIS;

				    DELAY_US(TIME5MS);
				    B1AppEntryPointer();
				    break;
				default:
					ucCom_Rxbuffer[2] = NOVCOM ;//f2; no effect;
					break ;
			}
		//---------------------------------------------------------------	
		}
   	}
//---------------------------------------------------------------	
}

/******************************************************************
	函数名称 :	txd_asc
	入口参数 :	len--需变换字节数 
	出口参数 :	无 
	函数功能 :	将len个数据变换为ASCII码，存储于通信缓冲区 
	子函数	  :	hex_asc  
	修改		  :	
******************************************************************/
void txd_asc(unsigned int len)// len: ucCom_buffer[]实际HEX个数:CID+LEN+DAT
{
	unsigned int i ;
	ubitint  com_int ;
//---------------------------------------------------------------	
//n hex 8 bits -> 2*n ascii (4 bits)
	for ( i = len; i > 0; i--)
	{
		com_int.id = uiHex2AscPointer(ucCom_Txbuffer[i]) ;
		ucCom_Txbuffer[i << 1] = com_int.bitdata.lowchar ;
		ucCom_Txbuffer[(i << 1) - 1] = com_int.bitdata.highchar ;
	}
//---------------------------------------------------------------	
}

