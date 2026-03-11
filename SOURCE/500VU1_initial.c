/*=========================================================================*
 *
 *  PRODUCT  :
 *
 *  FILENAME :
 *  PURPOSE  : variables and parameters initialization	      
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *    
 *==========================================================================*/


#include "DSP280x_Device.h"		// DSP280x Headerfile Include File

//UINT16 g_u16MdlOnoff[64];
UINT16 g_u16VersionNoSw;
/***************************************************************************
 *Function name: vDataInit()  
 *Description :  All global variable initialization
 *input:         void                                
 *global vars:   void 
 *output:        void 
 *CALLED BY:    main() :only once after power on
 ****************************************************************************/			
void vDataInit(void)
{
	UINT16	i;
	UINT16 *addr;
	
	WatchDogKickPointer();

	// clear variable 
	for(i = MAIN_RAM_START; i < MAIN_RAM_END; i++)  
	{
		addr = (unsigned int *)i;
		*addr = 0;
	}

	// clear isr variable
	for(i = MAIN_ISR_RAM_START; i < MAIN_ISR_RAM_END; i++)
	{
		addr = (unsigned int *)i;
		*addr=0;
	}

	WatchDogKickPointer();
//	g_lq10FanPwmKp.lData = 0;
//	g_lq10FanPwmKi.lData = 256;
	
	g_lq10PfcVoltSet.lData = IQ10_VPFC_DEFAULT;
	g_lq10PfcVoltRef.lData = IQ10_VPFC_DEFAULT;
//	IsrVars.u16AcCurrTestFlag5 = 10640;
	g_lq2MdlCurr.lData = IQ2_DCCURR_52A;
	g_lq2MdlCurrFan.lData = 0;
	g_lq10MdlVoltFan.lData = VDC_378V;
	g_u16uiVacHyst = 0;
//	g_lq2MdlCurrMax.lData = 0;
	g_lq10PfcCtrlSys.lData = (INT32)1024;//VPFC_SAM_SYS_DF_VALUE;
//	g_u16DcVoltB = 13696;//53.5*256(Q8)
	g_lq10VpfcAllSampSys.lData = (INT32)1024;

//================== added by  ========================//
	//g_lq10DcUpSampSysa.lData = (INT32)1024;
	//g_lq10DcUpSampSysb.lData = (INT32)0;

	g_u16MdlCtrl.bit.FANOFF = 0;
//==============================================================//
	

	//g_u16RdNumSet = 0x0400;//can com use for gz
//	g_u16PermitAdjust = NORMAL_RUN_MODE;//normal or calibrate				
	IsrVars.u16PermitOverAc = FORBID_ACOVER;//be care
//	g_u16FanPwm = 1;
	//g_u16AddressSmall = MAX_NUM;	//can com use for gz defined to 62
//	IsrVars.u16VpfcTBPRD = EPWM1_TIMER_TBPRD;
	IsrVars.u16VpfcPWMMax = EPWM1_MAX_CMPA * 55;
//	IsrVars.u16AcCurrTestFlag6 = 674;
//	s_u16FanDutyNow = FAN3V;
	g_u16FanDuty = FAN3V;
	g_u16FanDutySet= FAN3V;
//	s_u16LowTemp_FanMax_Mark = 0;
	g_u16MdlOpenBak = 0;
	//g_u16NonOVPFlag = 0;20170307
	BitFlag.all = 0; // 20170307
	g_u32IaSum = 10;
	g_u32IbSum = 10;
	g_u32IcSum = 10;
	g_u16DcdcCurrRate = R336_CurrRate;
	g_lq0AcabSampSysa.fd = 0.9392;		//ac vab volt samp sys a,b
	g_lq0AcabSampSysb.fd = 22.64;
	g_lq0AcbcSampSysa.fd = 0.935;		//ac vbc volt samp sys a,b
	g_lq0AcbcSampSysb.fd = 23.68;
	g_lq0AccaSampSysa.fd = 0.937;		//ac vca volt samp sys a,b
	g_lq0AccaSampSysb.fd = 23.21;

	 g_u16DcMosTemp = 1800;
	pfc_init();
	vCputoClaVar_init();
	 //set the flag of request rectifier ID for address auto-identifiication
	//g_u16AddIdentifyFlag = REQUEST_ID;
	//g_u16VoltAdjDelta = 128;// for cr50a noload so no use in 100a pfc
	

	/*for (i = 0; i < MAX_NUM; i++)
	{
		g_u16MdlOnoff[i] = 0x03;
	}*/

	g_u16VersionNoSw = 101;		// 20110222 for prototype first board

}
/***************************************************************************
 *Function name: vCputoClaVar_init()  
 *Description :  Isr Vars initialization
 *input:         void                                
 *global vars:   void 
 *output:        void 
 *CALLED BY:    main() :only once after power on
 ****************************************************************************/	
void vCputoClaVar_init()
{
	//---------------------------------------------------------
	CputoClaVar._f32PfcIpiK2a=8.377;//8.754;//8.578;
	CputoClaVar._f32PfcIpiK3a=7.623;//7.246;//7.806;
	CputoClaVar._f32PfcIpiK2b=8.377;//8.754;//8.578;
	CputoClaVar._f32PfcIpiK3b=7.623;//7.246;//7.806;
	CputoClaVar._f32PfcIpiK2c=8.377;//8.754;//8.578;
	CputoClaVar._f32PfcIpiK3c=7.623;//7.246;//7.806;

	//---------------------------offset cal---------------------------
	CputoClaVar._u32VacRmsSqrInv = 6686.0;	     
	CputoClaVar._u16PfcCompenKc = 5;
	CputoClaVar._u32PfcCompenKc = 5.0;
	CputoClaVar._u16PfcCurrSampOffseta = 30;
	CputoClaVar._u16PfcCurrSampOffsetb = 30;
	CputoClaVar._u16PfcCurrSampOffsetc = 30;


	//CputoClaVar._u32VacARmsSqrInv = (UINT32)VAC_RMS2_INV_MIN;
	//CputoClaVar._u32VacBRmsSqrInv = (UINT32)VAC_RMS2_INV_MIN;

	//CputoClaVar._u16PfcOcpUp = (Uint16)845;
	//CputoClaVar._u16PfcOcpDn = (Uint16)147;

//	CputoClaVar._f32PfcIpiK1 = (float32)1.0;
//	CputoClaVar._f32PfcIpiK2 = (float32)0.055829;
//	CputoClaVar._f32PfcIpiK3 = (float32)0.050274;
	
//	CputoClaVar._f32ACurrK = (float32)160.0;
//    CputoClaVar._f32BCurrK = (float32)160.0;
//	CputoClaVar._f32CCurrK = (float32)160.0;
//	CputoClaVar._u16PfcCurrSampOffset = (Uint16)2100;
	
//	CputoClaVar._u16AcVoltOffset = (Uint16)0x07E2;
//	CputoClaVar._f32AIthdK = (float32)1.0;//1.745;
//	CputoClaVar._f32BIthdK = (float32)1.0;//1.35;
//	CputoClaVar._f32CIthdK = (float32)1.0;//1.35;

//	CputoClaVar._u16PfcPWMMax = 666;
}


//===========================================================================
// No more.
//===========================================================================
