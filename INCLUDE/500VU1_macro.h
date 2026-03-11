 /*=============================================================================*
 *         Copyright(c) 2004-2010, Emerson Network Power Co., Ltd.
 *                          ALL RIGHTS RESERVED
 *
 *  PRODUCT  : GBB Rectifiers
 *
 *  FILENAME : GBB_macro.h
 *  PURPOSE  : Define the io assignment the macro from the hardware of dsp
 *				     
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *  2010-1-10         OOA            mhp           Created.    
 *	
 *----------------------------------------------------------------------------
 *  GLOBAL VARIABLES
 *    NAME                                    DESCRIPTION
 *      
 *----------------------------------------------------------------------------
 *  GLOBAL FUNCTIONS
 *    NAME                                    DESCRIPTION
 *    
 *============================================================================*/

/******************************************************************************/
/*macro definition															  */
/*This part defines the macro from hardware of DSP 							  */
/******************************************************************************/

#ifdef GZBoard	

//#define liFanFail  		    GpioDataRegs.GPADAT.bit.GPIO13 
//#define hiHvsd				COMP3Regs.COMPSTS.bit.COMPSTS	// use Idc_P8

// PFC PWM control
#define mPfcOff()			{EPwm1Regs.AQCSFRC.all = 0x0A;\
							 EPwm2Regs.AQCSFRC.all = 0x0A;\
							 EPwm3Regs.AQCSFRC.all = 0x0A;}

#define mPfcOn()			{EPwm1Regs.AQCSFRC.all = 0x00;\
							 EPwm2Regs.AQCSFRC.all = 0x00;\
							 EPwm3Regs.AQCSFRC.all = 0x00;}

// Pfc voltage adjust control
#define mPFCfailOn()		(GpioDataRegs.GPACLEAR.bit.GPIO27 = 1)
#define mPFCfailOff()		(GpioDataRegs.GPASET.bit.GPIO27 = 1)

// relay control
#define mRelayAClose()		(GpioDataRegs.GPASET.bit.GPIO25 = 1)
#define mRelayAOpen()		(GpioDataRegs.GPACLEAR.bit.GPIO25 = 1)

#define mRelayCClose()	(GpioDataRegs.GPASET.bit.GPIO26 = 1)
#define mRelayCOpen()	(GpioDataRegs.GPACLEAR.bit.GPIO26 = 1)

// panel Led control
#define mRedLedOn()			(GpioDataRegs.GPASET.bit.GPIO22 = 1)	
#define mRedLedOff()		(GpioDataRegs.GPACLEAR.bit.GPIO22 = 1)	
#define mRedLedTwink()		(GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1)

#define mGreenLedOn()		(GpioDataRegs.GPASET.bit.GPIO21 = 1)	
#define mGreenLedOff()		(GpioDataRegs.GPACLEAR.bit.GPIO21 = 1)	
#define mGreenLedTwink()	(GpioDataRegs.GPATOGGLE.bit.GPIO21 = 1)

#define mYellowLedOn()		(GpioDataRegs.GPASET.bit.GPIO20 = 1)	
#define mYellowLedOff()		(GpioDataRegs.GPACLEAR.bit.GPIO20 = 1)
#define mYellowLedTwink()	(GpioDataRegs.GPATOGGLE.bit.GPIO20 = 1)

// watchdog led control
#define mWDLedOn()			(GpioDataRegs.GPASET.bit.GPIO23 = 1)
#define mWDLedTwink()		(GpioDataRegs.GPATOGGLE.bit.GPIO23 = 1)

//eeprom write control
#define mWrEnable()			(GpioDataRegs.GPACLEAR.bit.GPIO18 = 1)
#define mWrDisable()		(GpioDataRegs.GPASET.bit.GPIO18 = 1)

//a/d test and led conctrl test pin control

#define mS0S1S2ClearS0()	(GpioDataRegs.GPACLEAR.bit.GPIO12 = 1)
#define mS0S1S2ChooseS0()	(GpioDataRegs.GPASET.bit.GPIO12 = 1)

#define mS0S1S2ClearS1()	(GpioDataRegs.GPACLEAR.bit.GPIO13 = 1)
#define mS0S1S2ChooseS1()	(GpioDataRegs.GPASET.bit.GPIO13 = 1)

#define mS0S1S2ClearS2()	(GpioDataRegs.GPACLEAR.bit.GPIO14 = 1)
#define mS0S1S2ChooseS2()	(GpioDataRegs.GPASET.bit.GPIO14 = 1)

#define mLEDClearOn()		(GpioDataRegs.GPASET.bit.GPIO15 = 1)
#define mLEDClearOff()		(GpioDataRegs.GPACLEAR.bit.GPIO15 = 1)

#define mLEDSRClkOn()		(GpioDataRegs.GPASET.bit.GPIO16 = 1)
#define mLEDSRClkOff()		(GpioDataRegs.GPACLEAR.bit.GPIO16 = 1)

#define mLEDRClkOn()		(GpioDataRegs.GPASET.bit.GPIO17 = 1)
#define mLEDRClkOff()		(GpioDataRegs.GPACLEAR.bit.GPIO17 = 1)

#define mLEDLAOn()			(GpioDataRegs.GPBSET.bit.GPIO40 = 1)
#define mLEDLAOff()			(GpioDataRegs.GPBCLEAR.bit.GPIO40 = 1)

#define mLED9On()			(GpioDataRegs.GPASET.bit.GPIO10 = 1)
#define mLED9Off()			(GpioDataRegs.GPACLEAR.bit.GPIO10 = 1)

#define mLED10On()			(GpioDataRegs.GPASET.bit.GPIO11 = 1)
#define mLED10Off()			(GpioDataRegs.GPACLEAR.bit.GPIO11 = 1)
#define mLED10Twink()		(GpioDataRegs.GPATOGGLE.bit.GPIO11 = 1)

#endif

/*
#define liFan1Fail  		((g_i16Fan1BADPro >= VFAN_BAD_AD_FAULT)\
							&& (g_i16FanGndVolt <= VFAN_AD_FAULT))
#define liFan2Fail  		((g_i16Fan2BADPro >= VFAN_BAD_AD_FAULT)\
							&& (g_i16FanGndVolt <= VFAN_AD_FAULT))

#define AcNoUV              ((g_lq10VCA.lData > VAC_LLOSS)\
							&& (g_lq10VBC.lData > VAC_LLOSS)\
							&& (g_lq10VAB.lData > VAC_LLOSS))

#define AcMax130V			((g_lq10VacMaxA.lData > VAC_130V)\
							&& (g_lq10VacMaxB.lData > VAC_130V)\
							&& (g_lq10VacMaxC.lData > VAC_130V))
*/
#ifdef HVDC15K
//PFC OCP
#define IAocp				COMP1Regs.COMPSTS.bit.COMPSTS
#define IBocp				COMP2Regs.COMPSTS.bit.COMPSTS
#define ICocp				COMP3Regs.COMPSTS.bit.COMPSTS

//pfc pwm control


#define mPfcOff()			{EPwm1Regs.AQCSFRC.all = 0x05;\
							 EPwm2Regs.AQCSFRC.all = 0x05;\
							 EPwm3Regs.AQCSFRC.all = 0x05;}

#define mPfcOn()			{EPwm1Regs.AQCSFRC.all = 0x00;\
							 EPwm2Regs.AQCSFRC.all = 0x00;\
							 EPwm3Regs.AQCSFRC.all = 0x00;}


#define mPfcshort()			{EPwm1Regs.AQCSFRC.all = 0x0A;\
							 EPwm2Regs.AQCSFRC.all = 0x0A;\
							 EPwm3Regs.AQCSFRC.all = 0x0A;}

#define AcNoUV              ((g_lq10VCA.lData > VAC_LLOSS)\
							&& (g_lq10VBC.lData > VAC_LLOSS)\
							&& (g_lq10VAB.lData > VAC_LLOSS))

#define AcMax130V			((g_lq10VacMaxA.lData > VAC_130V)\
							&& (g_lq10VacMaxB.lData > VAC_130V)\
							&& (g_lq10VacMaxC.lData > VAC_130V))
// Pfc fan,temppfc,tempdc,vref sample choose control

#define mFanPWMLow()		(GpioDataRegs.GPACLEAR.bit.GPIO7 = 1)
#define mFanPWMHigh()		(GpioDataRegs.GPASET.bit.GPIO7 = 1)
/*
#define mS0S1S2ClearS1()	(GpioDataRegs.GPACLEAR.bit.GPIO8 = 1)
#define mS0S1S2ChooseS1()	(GpioDataRegs.GPASET.bit.GPIO8 = 1)

#define mS0S1S2ClearS2()	(GpioDataRegs.GPACLEAR.bit.GPIO9 = 1)
#define mS0S1S2ChooseS2()	(GpioDataRegs.GPASET.bit.GPIO9 = 1)
*/
// relay control
#define mRelayAClose()		(GpioDataRegs.GPASET.bit.GPIO21 = 1)
#define mRelayAOpen()		(GpioDataRegs.GPACLEAR.bit.GPIO21 = 1)

#define mRelayCClose()		(GpioDataRegs.GPASET.bit.GPIO20 = 1)
#define mRelayCOpen()		(GpioDataRegs.GPACLEAR.bit.GPIO20 = 1)

// panel current Led control
/*
#define mLED9On()			(GpioDataRegs.GPASET.bit.GPIO10 = 1)
#define mLED9Off()			(GpioDataRegs.GPACLEAR.bit.GPIO10 = 1)

#define mLED10On()			(GpioDataRegs.GPASET.bit.GPIO11 = 1)
#define mLED10Off()			(GpioDataRegs.GPACLEAR.bit.GPIO11 = 1)
#define mLED10Twink()		(GpioDataRegs.GPATOGGLE.bit.GPIO11 = 1)

#define mLEDClearOn()		(GpioDataRegs.GPASET.bit.GPIO12 = 1)
#define mLEDClearOff()		(GpioDataRegs.GPACLEAR.bit.GPIO12 = 1)

#define mLEDSRClkOn()		(GpioDataRegs.GPASET.bit.GPIO18 = 1)
#define mLEDSRClkOff()		(GpioDataRegs.GPACLEAR.bit.GPIO18 = 1)

#define mLEDRClkOn()		(GpioDataRegs.GPASET.bit.GPIO17 = 1)
#define mLEDRClkOff()		(GpioDataRegs.GPACLEAR.bit.GPIO17 = 1)

#define mLEDLAOn()			(GpioDataRegs.GPASET.bit.GPIO16 = 1)
#define mLEDLAOff()			(GpioDataRegs.GPACLEAR.bit.GPIO16 = 1)

// panel function Led control exchange gpio 21 and 22 for first U1 board
#define mRedLedOn()			(GpioDataRegs.GPASET.bit.GPIO21 = 1)	
#define mRedLedOff()		(GpioDataRegs.GPACLEAR.bit.GPIO21 = 1)	
#define mRedLedTwink()		(GpioDataRegs.GPATOGGLE.bit.GPIO21 = 1)

#define mGreenLedOn()		(GpioDataRegs.GPASET.bit.GPIO20 = 1)	
#define mGreenLedOff()		(GpioDataRegs.GPACLEAR.bit.GPIO20 = 1)	
#define mGreenLedTwink()	(GpioDataRegs.GPATOGGLE.bit.GPIO20 = 1)

#define mYellowLedOn()		(GpioDataRegs.GPASET.bit.GPIO22 = 1)	
#define mYellowLedOff()		(GpioDataRegs.GPACLEAR.bit.GPIO22 = 1)
#define mYellowLedTwink()	(GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1)
*/
//SCI led control
#define mSCILedOff()		(GpioDataRegs.GPACLEAR.bit.GPIO9 = 1)
#define mSCILedOn()			(GpioDataRegs.GPASET.bit.GPIO9 = 1)
#define mSCILedTwink()		(GpioDataRegs.GPATOGGLE.bit.GPIO9 = 1)
 
// watchdog led control
#define mWDLedOff()			(GpioDataRegs.GPACLEAR.bit.GPIO8 = 1)
#define mWDLedOn()			(GpioDataRegs.GPASET.bit.GPIO8 = 1)
#define mWDLedTwink()		(GpioDataRegs.GPATOGGLE.bit.GPIO8 = 1)

//eeprom write control
#define mWrEnable()			(GpioDataRegs.GPACLEAR.bit.GPIO23 = 1)
#define mWrDisable()		(GpioDataRegs.GPASET.bit.GPIO23 = 1)

//PFCPAIL_PFC control
#define mPFCfailOn()		{GpioDataRegs.GPACLEAR.bit.GPIO6 = 1;\
								g_u16MdlStatus.bit.OFFSIGNAL = 1;}
									
#define mPFCfailOff()		{GpioDataRegs.GPASET.bit.GPIO6 = 1;\
								g_u16MdlStatus.bit.OFFSIGNAL = 0;}

#define PfcFanFail			GpioDataRegs.GPADAT.bit.GPIO18

#endif


//Fanpwm control for reset before eCAP initialization
//#define mFanPwmLow()		(GpioDataRegs.GPACLEAR.bit.GPIO24 = 1)

/*#define mStartADConvert()	(AdcRegs.ADCTRL2.bit.SOC_SEQ1 = 1)
#define mADCBusyFlag		 AdcRegs.ADCST.bit.SEQ1_BSY
#define mResetADConverter()	(AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1)*/

//main 5ms timer
#define h5msTimingGet		 CpuTimer0Regs.TCR.bit.TIF
#define mClr5msTimFlag()	(CpuTimer0Regs.TCR.bit.TIF = 1)

/*============================================================================*
 * ADCRESULT definition, please design according to define of Adc.h
 *============================================================================*/
#define adValueTemPFC		AdcMirror.ADCRESULT5
#define adValuePfcVa		AdcMirror.ADCRESULT4
#define adValuePfcVb		AdcMirror.ADCRESULT7
#define adValuePfcVc		AdcMirror.ADCRESULT8
#define adValuePfcIa		AdcMirror.ADCRESULT3
#define adValuePfcIb		AdcMirror.ADCRESULT6
#define adValuePfcIc		AdcMirror.ADCRESULT9
#define adValuePfcVp		AdcMirror.ADCRESULT1
#define adValuePfcVn		AdcMirror.ADCRESULT2
#define adValueVpOvp		AdcMirror.ADCRESULT10
#define adValueVnOvp		AdcMirror.ADCRESULT11
//#define adValueVref			AdcMirror.ADCRESULT11
//#define adValueS0S1S2		AdcMirror.ADCRESULT12



