/*============================================================================*
 
 *
 *  PRODUCT  :
 *
 *  FILENAME :
 *  PURPOSE  : relay control pfc, dcdc soft start	      
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE

 *===========================================================================*/

#include "DSP280x_Device.h"	    // DSP280x Headerfile Include File

/******************************************************************************
*variables definition:these variables only can use in this file 														  
******************************************************************************/
static INT32 s_i32PfcStart;
static INT32 s_i32PfcPwmStart;
/******************************************************************************
*globle variables definition:these variables  can use in all of the files 														  
******************************************************************************/
//UINT16 g_u16RelayCCloseTimer; //Relay Close timer
//UINT16 g_u16RelayACloseTimer; //Relay Close timer
//UINT16 g_u16RelayCCloseFlag; //Relay Close timer
//UINT16 g_u16RelayACloseFlag; //Relay Close timer
UINT16 g_u16PfcPwmPermit;    //Pfc volt Pwm soft start
//UINT16 g_u16PfcVoltRef;		//Pfc Volt Ref soft start
UINT16 g_u16SendCid;			//sci cid flag
//UINT16 g_u16SciSendFlag;		//sci send data after start
UINT16 g_u16ActionReady;		// rectifier soft start state
UINT16 g_u16FanEnable;		// Fan run enable flag
UINT16 g_u16SoftStartTimer;	//timing use for soft start 
//UINT16 g_u16NonOVPFlag;
UINT16 g_u16PfcSstDelayflag;
ubitfloat g_lq10PfcCtrlSys;

/******************************************************************************
*functions declare:these functions only can use in this file                                    
******************************************************************************/
//pfc software soft start initialization
void  vPfcSwSoftStartInitial(void);

//calculate max dcdc volt ref 
//INT32 i32CalDcVoltRef(ubitfloat iq10SetTemp, INT16 i16Delta);

//calculate max dcdc curr ref 
//INT32 i32CalDcCurrRef(ubitfloat iq10SetTemp);


/******************************************************************************
 *Function name: vSstartCtrl()  
 *Description :  Rectifier soft start treatment (relay, pfc start, dcdc start )                                                    
 *input:         void                                  
 *global vars:   void               
 *output:        void 
 *CALLED BY:    main()
 *****************************************************************************/
void   vSstartCtrl(void)
{		
		
	if (g_u16ActionReady == POWON_STATE)   
  	{		 
		
		//open main relay,begin soft start PFC by hardware
		//由于输入过压不切断继电器，因此在过压恢复时，此段断开继电器的处理使得继电器先断开，
		//再在软起下一阶段闭合，继电器有误触发，因此在断开继电器时判断是否过压恢复，
		//过压恢复-不执行该步，正常情况-执行断开继电器操作。
		if(BitFlag.bit.NONOVP == 0)
		{
			mRelayAOpen();		
			mRelayCOpen();	
		}
		else
		{
			BitFlag.bit.NONOVP = 0;
		}
				
		//disable PFC 
		mPfcOff();				// pfc off
						
		//set rectifier off flag		
		g_u16MdlStatus.bit.OFFSTAT = 0;			

		//clr timer cnt for 2s delay begin
		g_u16SoftStartTimer = 0;	

		//disable fan running
		g_u16FanEnable = FAN_RUN_DISABLE;

		g_u16PfcSstDelayflag = 0;
		//disable Relay running
//		IsrVars.u16RelayCCloseflag = 0;
//		IsrVars.u16RelayACloseflag = 0;
//		IsrVars.u16RelayC = 0;
//		IsrVars.u16RelayA = 0;	
		//to next step
		g_u16ActionReady = PFC_HWSOFT_START;
			
	}

	else if(g_u16ActionReady == PFC_HWSOFT_START)
	{
		//soft start delay 2s for capacitor charging,then to next step		
		if(g_u16SoftStartTimer >= TIME_MT_2500MS)
		{
			//to next step
			g_u16ActionReady = PFC_SWSOFT_START_INIT;
			//clr timer cnt 
			g_u16SoftStartTimer = 0;
			
			
		} 
	}
	
	else if (g_u16ActionReady == PFC_SWSOFT_START_INIT)
	{
		// AC voltage is normal  
		//完成开机约2S延时后，进行继电器软吸合  add ESTOP
		//输入高压535V上电，模块报出输入过压继电器不闭合，但是在断开输入后，输入继电器闭合又断开，为输入滤波较慢所致，
		//故添加相电压最大值判断条件,130根据155-15加上10V余量确定
		//s_u16MdlOpenBak-PFC无故障标志位，为防止欠压恢复继电器误动作以及其他保护下模块继电器先闭合再关断的误触发
		if ((g_u16MdlCtrl.bit.EStopFlag == 0)
			&& ((g_lq10PfcVpDisp.lData > VPFC_150V) 
			&& (g_lq10PfcVnDisp.lData > VPFC_150V) 
			&& (AcNoUV)
			&& ((g_u16MdlStatus.bit.ACOV == 0)
			|| (IsrVars.u16PermitOverAc == PERMIT_ACOVER))
			&& (AcMax130V)
			&& (g_u16MdlOpenBak == 0)))
	   	{	
			//Over AC permit timer clear
			g_u1660sTimer = 0;
			//control main relay close
			IsrVars.u16RelayC = 0;
			IsrVars.u16RelayCloseflag = 0;			
			//输入50Hz时，在t=9.57ms时输入线电压等于50V，线电压超前相电压30度，合1.67ms左右，中断延迟4ms
			while((IsrVars.u16AcBCVoltUse >= VAC_LINE_3XAD_3V)&&(IsrVars.u16RelayC <= TIME_ISR_250MS))// for gz >= to <= for start
			
			{
				asm(" NOP");
				//IsrVars.u16RelayC = 1;
				if(IsrVars.u16RelayCloseflag >= TIME_8ISR_10MS)
				{
					//mRelayCClose();
					IsrVars.u16RelayCloseflag = 0;
					IsrVars.u16RelayC ++;
				    //WatchDogKickPointer();
				}
				WatchDogKickPointer();				
			} 

			mRelayCClose();
			IsrVars.u16RelayA = 0;
			IsrVars.u16RelayCloseflag = 0;

			while((IsrVars.u16AcCAVoltUse >= VAC_LINE_3XAD_3V)&&(IsrVars.u16RelayA <= TIME_ISR_250MS))// for gz >= to <= for start
				
			{
				asm(" NOP");
				//IsrVars.u16RelayA = 1;
				if(IsrVars.u16RelayCloseflag >= TIME_8ISR_10MS)
				{
					//mRelayAClose();
					IsrVars.u16RelayCloseflag = 0;
					IsrVars.u16RelayA ++;
					//WatchDogKickPointer();
				}
				WatchDogKickPointer();				
			} 

			mRelayAClose();
//			IsrVars.u16RelayA = 0; 
//			IsrVars.u16RelayCloseflag = 0;
/*
			if((IsrVars.u16RelayACloseflag == 2) && (IsrVars.u16RelayCCloseflag == 2))
			{
				vPfcSwSoftStartInitial();
				g_u16ActionReady = PFC_SWSOFT_START;
			
			}  
*/
			vPfcSwSoftStartInitial();
			g_u16ActionReady = PFC_SWSOFT_START;	
		    
	   } 
	}
	
	else if ((g_u16ActionReady == PFC_SWSOFT_START) && (g_u16PfcSstDelayflag == 7))
	{
		ubitfloat lq10temp;
		//s_i32PfcStart = VPFC_START;//pfc volt ref soft start
		//s_i32PfcStart = (INT32)(IsrVars.u16PfcVoltFiltOut << 10);
		s_i32PfcStart = s_i32PfcStart + VPFC_STEP_4V88; //for test
		
		
		//s_i32PfcPwmStart = PWM_PER_MIN;//pwm soft start
		s_i32PfcPwmStart = s_i32PfcPwmStart + PWM_PER_STEP;
		
		if(s_i32PfcPwmStart > ((INT32)IsrVars.u16VpfcPWMMax  * PWM_PER_MIN))
		{
			s_i32PfcPwmStart = ((INT32)IsrVars.u16VpfcPWMMax  * PWM_PER_MIN);	
		}
		
		g_u16PfcPwmPermit = (UINT16)(s_i32PfcPwmStart >> 10);
		CputoClaVar._u16PfcPwmPermit = g_u16PfcPwmPermit;

		IsrVars.u16PfcVoltRef = (UINT16)(s_i32PfcStart >> 10);
		
		if(IsrVars.u16PfcVoltRef >= (UINT16)(_IQ10mpy(IQ10_PFC_SET_FACTOR, 
										VPFC_SET_378V) >> 10))//(UINT16)(_IQ10mpy(IQ10_PFC_SET_FACTOR, g_lq10PfcVoltRef.lData) >> 10))
		{
			
			lq10temp.lData = _IQ10mpy(IQ10_PFC_SET_FACTOR, 
									g_lq10PfcVoltRef.lData);

			IsrVars.u16PfcVoltRef = (UINT16)(_IQ10mpy(lq10temp.lData,  
									g_lq10PfcCtrlSys.lData) >> 10); //for 350V start(UINT16)(_IQ10mpy(IQ10_PFC_SET_FACTOR, 
										//VPFC_SET_400V) >> 10)

			g_u16PfcPwmPermit = IsrVars.u16VpfcPWMMax;
			CputoClaVar._u16PfcPwmPermit = g_u16PfcPwmPermit;
			g_u16ActionReady = PFC_START;
//			CputoClaVar._u16ActionReady = g_u16ActionReady;
			//g_u16FanEnable = FAN_RUN_ENABLE;
			
			
		}
		
		
	}
	
	else if (g_u16ActionReady == PFC_START)
  	{
	//	if ((g_lq10PfcVpDisp.lData > VPFC_335V) && (g_lq10PfcVnDisp.lData > VPFC_335V))		//320<<--360V,q	
		if ((g_lq10PfcVpDisp.lData > (g_lq10PfcVoltRef.lData- VPFC_15V)) && (g_lq10PfcVnDisp.lData > (g_lq10PfcVoltRef.lData- VPFC_15V)))
		{
		
			g_u16MdlStatus.bit.OFFSTAT = 1;//on,off state,0:on;1:off
			mPFCfailOff();
			g_u16SendCid = 1;
			g_ucScisendFlag = 1;
			g_u16ActionReady = NORMAL_RUN_STATE;
//			CputoClaVar._u16ActionReady = g_u16ActionReady;
		}

	}
}
/*******************************************************************
 *Function name: vPfcSwSoftStartInitial()  
 *Description :  pfc software soft start initialization                                                    
 *input:         void                                  
 *global vars:   void               
 *output:        void 
 *CALLED BY:     vSstartCtrl()
 *********************************************************************/
void vPfcSwSoftStartInitial(void)
{

	EPwm1Regs.TBPRD = EPWM1_TIMER_TBPRD;
	EPwm2Regs.TBPRD = EPWM1_TIMER_TBPRD;
	EPwm3Regs.TBPRD = EPWM1_TIMER_TBPRD;
	EPwm4Regs.TBPRD = EPWM4_TIMER_TBPRD;
	IsrVars.u16VpfcPWMMax = 62700;//hvdc 55*1024=62700//10640;

	Cla1ForceTask1();
	CputoClaVar._u16PfcVoltPiOutTmp = 0;
	CputoClaVar._i16PfcVoltDiffPIOut0 = 0;
	
	CputoClaVar._i16PfcCurrOffset = -100;
//	CputoClaVar._u16PfcPWMMax = 666;


//	CputoClaVar._i16PfcCurrOffset = -100;// for test
	
	//(3.2*7.5/12.61)*(4096/3.2)=2436-->0x0984
//	IsrVars.u16AcVoltOffset = 0x07E2;//AC VIN samole offset
//	CputoClaVar._u16AcVoltOffset = (Uint16)0x07E2;
//	IsrVars.u16PfcVpiMax = 0x7FF0;//Vpi_max;32752

	//IsrVars.u16PfcVoltCompensate = 20;//becare cal.c

	//--------------------------------------------
	//voltage loop Initial
	IsrVars.i16PfcVoltErr0 = 0;
	IsrVars.i16PfcVoltErr1 = 0;
	
	IsrVars.i32PfcVoltOut0 = 0;
	IsrVars.u16PfcVoltPiOutTmp = 0;

	//--------------------------------------------
	//voltage unblance loop Initial
	IsrVars.i16PfcVoltDiffPIOut1 = 0;
	IsrVars.i16PfcVoltDiffPIOut0 = 0;
	IsrVars.i16PfcVoltDiffErr0 = 0;
	IsrVars.i16PfcVoltDiffErr1 = 0;
	IsrVars.i16PfcVoltDiffErr2 = 0;
	IsrVars.i16PfcVoltDiffErr3 = 0;
	
	//--------------------------------------------
	//Voltage and Current Set initialize
	IsrVars.u16PfcVoltRef = 0;
	
	//--------------------------------------------
	g_u16PfcPwmPermit = 55;//be care old 100a 64
	CputoClaVar._u16PfcPwmPermit = g_u16PfcPwmPermit;
	//--------------------------------------------
	//s_i32PfcStart = VPFC_START;//pfc start 320v
	//s_i32PfcStart = (INT32)(IsrVars.u16PfcVoltFiltOut << 10);
	s_i32PfcStart = (INT32)IsrVars.u16PfcVoltFiltOut << 10;
	s_i32PfcPwmStart = (INT32)(64*PWM_PER_MIN);//pwm soft start

	g_u16SciErrFirstFlag = 0;
	g_u16SciRecoverFlag = 0;
	g_u16PfcBusAdjDelayTimer = 0;
	g_lq10PfcVoltRef.lData = IQ10_VPFC_DEFAULT;
	g_u16PfcSstDelayflag = 1;		//20110716 s93082 add for delay between relay on and pwm on
									// PfcSstflag=1,count to 7 (about 35ms)  
							

	//--------------------------------------------
	mPfcOn();				// pfc drive on
		
}


//=============================================================================
// No more.
//=============================================================================

