 /*=============================================================================*
 *         Copyright(c) 2004-2010, Emerson Network Power Co., Ltd.
 *                          ALL RIGHTS RESERVED
 *
 *  PRODUCT  : GBB Rectifiers HA415DZ
 *
 *  FILENAME : HA415FU111_main.h
 *  PURPOSE  : HA415FU111_main variables definitions.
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

#ifndef MAIN_H
#define MAIN_H

#ifdef __cplusplus
extern "C" {
#endif
/*******************************************************************************
*variables and functions for main and time treament 														  
*******************************************************************************/
extern ubitintc	g_u16RunFlag;		//run flag of all the functions

//the functions of interrupt
extern void pfc_init(void);
extern interrupt void pfc_isr(void);
extern interrupt void epwm4_tzint_isr(void);
extern void vCan_Isr(void);
extern void vCputoClaVar_init(void); //for cla
extern void	vDataInit(void);
//kick watch dog
extern void WatchDogKickPointer(void);

extern void vSendSciData(void);
extern void vGetSciData(void);
/*******************************************************************************
*variables  for sci 														  
*******************************************************************************/
extern Uint16 g_u16EpromWrAddr;    //the write addree from the CAN 
extern ubitfloat g_lq10EpromWrValue;     //the write value from the CAN

extern int g_u16EpromWrValue;
extern Uint16 g_u16SendCid;
extern unsigned char g_ucScisendFlag;
extern unsigned int g_u16EpromRdAddr;
extern unsigned int g_u16EpromRdValue;			

/*******************************************************************************
*variables and functions for soft start treatment (relay, pfc start, dcdc start) 														  
*******************************************************************************/
//extern UINT16 g_u16QuickTimer;      //isr.c pfc volt quick loop quit 
//extern UINT16 g_u16RelayCCloseTimer; //Relay Close timer
//extern UINT16 g_u16RelayACloseTimer; //Relay Close timer
//extern UINT16 g_u16RelayCCloseFlag; //Relay Close timer
//extern UINT16 g_u16RelayACloseFlag; //Relay Close timer
extern UINT16 g_u16PfcPwmPermit;    //Pfc volt Pwm soft start
//extern UINT16 g_u16PfcVoltRef;		//Pfc Volt Ref soft start
extern UINT16 g_u16SendCid;			//sci cid flag
//extern UINT16 g_u16SciSendFlag;		//sci send data after start
extern UINT16 g_u16ActionReady;		// rectifier soft start state
extern UINT16 g_u16FanEnable;		// Fan run enable flag
extern UINT16 g_u16SoftStartTimer;	//timing use for soft start
extern UINT16 g_u16PfcQuickLoopTimer;
extern UINT16 g_u16DcQuickLoopTimer;
//extern UINT16 g_u16NonOVPFlag;
extern UINT16 g_u16PfcSstDelayflag;
//soft start treatment
extern void	vSstartCtrl(void);	

//calculate max dcdc volt ref 
//extern INT32 i32CalDcVoltRef(ubitfloat iq10SetTemp, INT16 i16Delta);

//calculate max dcdc curr ref 
//extern INT32 i32CalDcCurrRef(ubitfloat iq10SetTemp);
  	
/*******************************************************************************
*variables and functions declare for CAN communication 														  
*******************************************************************************/
extern UINT16 g_u16AddIdentifyFlag;	//address auto-identifiication flag	
//extern UINT16 g_u16Identify;		//100a dc inform pfc scu call you	
extern UINT16 g_u16AddIdentifyNum;	//100a address auto-identifiication cnt
extern UINT16 g_u16MdlAddrBuff;		// rectifier address 
extern UINT16 g_u16AddressSmall;	//minnum  address on system
extern UINT16 g_u16VoltAdjDelta;	// volt adjust delta
//extern UINT16 g_u16MdlOnoff[MAX_NUM + 4];	// all rectifier on/off state
extern INT16  g_i16CurrDelta;   	// volt adjust delta cal by current adjust
extern ubitfloat g_iq10MdlAvgCurr;	// system average current
extern ubitfloat g_iq10RunTime;		// the whole time of module working (hour)
extern ubitfloat g_iq10MaintainTimes;// the Maintain times of module(times)
extern ubitinta  g_u16MdlCtrl;      //module control flag 

extern 	volatile	UINT16 g_u16MdlAddr;

//variables for module`s node id
extern UINT16 g_u16NodeId0H;		
extern UINT16 g_u16NodeId0L;	
extern UINT16 g_u16NodeId1H;
extern UINT16 g_u16NodeId1L;

//variables for module`s character data
extern UINT16 g_u16CharactData0H;		
extern UINT16 g_u16CharactData0L;

//variables for module`s hardware and software version
extern UINT16 g_u16VersionNoHw;	
extern UINT16 g_u16VersionNoSw;
extern UINT16 g_u16VersionNoSwTest1;
extern UINT16 g_u16VersionNoSwTest2;
// variables for module`s  firstly maintain time and contain 		
extern UINT16 g_u16MaintainData0H;	
extern UINT16 g_u16MaintainData0L;

// variables for module`s  secondly maintain time and contain 		
extern UINT16 g_u16MaintainData1H;	
extern UINT16 g_u16MaintainData1L;	

// variables for module`s  bar code 
extern UINT16 g_u16BarCode0H;	
extern UINT16 g_u16BarCode0L;	
extern UINT16 g_u16BarCode1H;	
extern UINT16 g_u16BarCode1L;	
extern UINT16 g_u16BarCode2H;	
extern UINT16 g_u16BarCode2L;	
extern UINT16 g_u16BarCode3H;	
extern UINT16 g_u16BarCode3L;

// variables for nor derating mixed
extern INT32  g_i32CurrChgFactor;
extern INT32  g_i32AvgCurrChgFactor;	

//variables for read memery
extern UINT16 g_u16RdNumSet;

extern struct ECAN_REGS g_ECana32Temp;

// CAN communication treatment 
extern void vCanDataParsing(void);

//Rrp protocol treatment
extern void	vRrpProtocol(void);	

//load sharing calcuation
extern void vAvgCurrCal(void);

/*******************************************************************************
*variables and functions declare for Circuit calculate 														  
*******************************************************************************/
extern ubitfloat g_lq10PfcVoltSet;				//Pfc Volt Set
extern ubitfloat g_lq10PfcVoltRef;				//Pfc Volt Ref
//extern ubitfloat g_lq10PfcVoltCal;
extern UINT16 g_u16DcDynamicFlag;			//dc load dyna flag
extern UINT16 g_u16PfcDynamicFlag;			//pfc dyna flag
extern UINT16 g_u16DcVolt;					//dc volt from sci
extern UINT16 g_u16DcVoltA;
extern UINT16 g_u16DcVoltA1;
//extern UINT16 g_u16DcVoltB;
extern UINT16 g_u16PfcDynamicTimer;
extern UINT16 g_u16uiVacHyst;
extern UINT16 g_u16PfcBusAdjDelayTimer;
extern ubitfloat g_lq10PfcCtrlSys;      // for 100a
extern ubitfloat g_lq10VacABDispOld;
extern ubitfloat g_lq10VacBCDispOld;
extern ubitfloat g_lq10VacCADispOld;

//extern UINT16 g_u16PfcDynamicFlag;

/*extern ubitfloat g_lq10VpfcVoltSet;     // for 100a
extern ubitfloat g_lq10VpfcVoltRef;     // for 100a
extern ubitfloat g_lq10PfcCtrlSys;      // for 100a
extern ubitfloat g_lq10DcCurr;     		// for 100a

extern ubitfloat g_iq10SetVoltTrue;     // actual dcvolt set by SCU+
extern ubitfloat g_iq10SetVolt;			// wanted dcvolt set by SCU+
extern ubitfloat g_iq10SetLimit;		// wanted curr limit set by SCU+
extern ubitfloat g_iq10SetLimitTrue;	// actual curr limit set by SCU+
extern ubitfloat g_iq10SetPower;		// wanted power limit set by SCU+
extern ubitfloat g_iq10SetPowerTrue;	// actual power limit set by SCU+
extern ubitfloat g_iq10AcCurrFt;        // AC input current limit default value
extern ubitfloat g_iq10SetPowerWant;// actual power limit coefficient of module	
extern ubitfloat g_iq10MdlLimit;		// actual rectifir current limit
                 
extern ubitfloat g_iq12VoltConSysa;		//DC volt refer adjust coefficient a
extern ubitfloat g_iq12VoltConSysb;		//DC volt refer adjust coefficient b
extern ubitfloat g_iq10CurrConSysa;		//dc curr limit adjust coefficient a
extern ubitfloat g_iq10CurrConSysb;		//dc curr limit coefficient b
extern ubitfloat g_iq10PowerConSysa;	//power  adjust coefficient a
extern ubitfloat g_iq10PowerConSysb;	//power adjust coefficient b
extern ubitfloat g_iq10VpfcConSys;      //pfc volt refer adjust coefficient a

extern UINT16 g_u16LimitStatus;			// rectifier current/power limit status

extern INT32     g_i32PowerRate;
extern INT32     g_i32CurrRate;
extern INT32     g_i32CurrDisMax;*/

//Vref, Iref, power limit calculation, draw back if short etc
extern void	vCircuitCal(void);		  

/*******************************************************************************
*variables and functions declare for adc treatment														  
*******************************************************************************/
//extern INT32 s_ai32AdcDataAcMax[31];  // adc data buffer for ac max volt 
//extern INT32 s_i32AdcSumAcMax;        // sum of the last several adc data of
                                      // ac max volt
//extern  INT32 s_ai32AdcDataAcRms[31];  // adc data buffer for ac rms volt
//extern INT32 s_i32AdcSumAcRms;        // sum of the last several adc data of
                                      // ac rms volt
//extern INT32 s_ai32DataPfcVolt[31];   // adc data buffer for pfc volt
extern UINT32 g_u32IaSum;
extern UINT32 g_u32IbSum;
extern UINT32 g_u32IcSum;
extern ubitfloat g_lq10TempAmbi;		// rectifier intake temperature
extern ubitfloat g_lq10TempAmbiDisp;	//rectifier intake temperature for display
extern ubitfloat g_lq10TempPfc;			// rectifier pfc temperature
extern UINT16 g_u16TempPfcDisp;		//rectifier pfc temperature for display
extern ubitfloat g_lq10TempDc;			// rectifier Dc temperature
extern ubitfloat g_lq10TempDcDisp;
extern ubitfloat g_lq10VAB;				// rectifier Vab Volt
extern ubitfloat g_lq10VacABDisp;       // rectifier Vab Volt
extern ubitfloat g_lq10VabRmsTemp1;			// rectifier Vab Volt
extern ubitfloat g_lq10VabRmsTemp;			// rectifier Vab Volt
extern ubitfloat g_lq10VBC;				// rectifier Vbc Volt
extern ubitfloat g_lq10VacBCDisp;       // rectifier Vbc Volt
extern ubitfloat g_lq10VbcRmsTemp1;			// rectifier Vbc Volt
extern ubitfloat g_lq10VbcRmsTemp;			// rectifier Vbc Volt
extern ubitfloat g_lq10VCA;				// rectifier Vca Volt
extern ubitfloat g_lq10VacCADisp;       // rectifier Vca Volt
extern ubitfloat g_lq10VcaRmsTemp1;			// rectifier Vca Volt
extern ubitfloat g_lq10VcaRmsTemp;			// rectifier Vca Volt
extern UINT16    g_u16AcChangeFlag; 	// ac change flag
extern ubitfloat g_lq10PfcVp;			// rectifier positive Vpfc Volt
extern ubitfloat g_lq10PfcVpDisp;		// rectifier positive Vpfc Volt
extern ubitfloat g_lq10PfcVn;			// rectifier negtive Vpfc Volt
extern ubitfloat g_lq10PfcVnDisp;			// rectifier negtive Vpfc Volt
extern ubitfloat g_lq10PfcOVpDisp;	    // rectifier p positive Vpfc Volt
extern ubitfloat g_lq10PfcOVnDisp;		// rectifier N negtive Vpfc Volt
extern ubitfloat g_lq10VacMaxA;			// rectifier A phase max Volt
extern ubitfloat g_lq10VacMaxB;			// rectifier B phase max Volt
extern ubitfloat g_lq10VacMaxC;			// rectifier c phase max Volt
extern UINT16    g_u16PfcVpDisp;		// communicate use pfc Vp
extern UINT16    g_u16PfcVnDisp;		// communicate use pfc Vn
//extern ubitfloat g_iq10AcVoltRef;			//1.6V sample
//extern ubitfloat g_iq10AcVoltRefUse;		//1.6V sample after filter
extern ubitfloat g_lq10FanVolt;				//fan volt sample
extern ubitfloat g_lq10FanVoltUse;			//fan volt sample after filter
extern ubitfloat g_lq10AcabSampSysa;		//ac vab volt samp sys a,b
extern ubitfloat g_lq10AcabSampSysb;
extern ubitfloat g_lq10AcbcSampSysa;		//ac vbc volt samp sys a,b
extern ubitfloat g_lq10AcbcSampSysb;
extern ubitfloat g_lq10AccaSampSysa;		//ac vca volt samp sys a,b
extern ubitfloat g_lq10AccaSampSysb;

//extern ubitfloat g_lq10DcUpSampSysa;
//extern ubitfloat g_lq10DcUpSampSysb;
//extern ubitfloat g_lq0DcUpSampSysa;
//extern ubitfloat g_lq0DcUpSampSysb;

//extern ubitfloat g_lq10DcDnSampSysa;
//extern ubitfloat g_lq10DcDnSampSysb;
//extern ubitfloat g_lq0DcDnSampSysa;
//extern ubitfloat g_lq0DcDnSampSysb;


//extern ubitfloat g_lq10DcUpConSysa;
//extern ubitfloat g_lq10DcUpConSysb;
//extern ubitfloat g_lq0DcUpConSysa;
//extern ubitfloat g_lq0DcUpConSysb;

//extern ubitfloat g_lq10DcDnConSysa;
//extern ubitfloat g_lq10DcDnConSysb;
//extern ubitfloat g_lq0DcDnConSysa;
//extern ubitfloat g_lq0DcDnConSysb;
extern FlagCtrl1 BitFlag;
extern FlagCtrl2 BitFlag2;




extern ubitfloat g_lq0AcabSampSysa;		//ac vab volt samp sys a,b
extern ubitfloat g_lq0AcabSampSysb;
extern ubitfloat g_lq0AcbcSampSysa;		//ac vbc volt samp sys a,b
extern ubitfloat g_lq0AcbcSampSysb;
extern ubitfloat g_lq0AccaSampSysa;		//ac vca volt samp sys a,b
extern ubitfloat g_lq0AccaSampSysb;
extern ubitfloat g_lq0IacaSampSysa;

extern ubitfloat g_lq10IacaSampSysa;
extern ubitfloat g_lq7IacaSampSysb;
extern ubitfloat g_lq10IacbSampSysa;
extern ubitfloat g_lq7IacbSampSysb;
extern ubitfloat g_lq10IaccSampSysa;
extern ubitfloat g_lq7IaccSampSysb;
extern ubitfloat g_lq10VpfcUpSampSys;
extern ubitfloat g_lq10VpfcDnSampSys;
extern ubitfloat g_lq10VpfcOUpSampSys;
extern ubitfloat g_lq10VpfcODnSampSys;
extern ubitfloat g_lq10IacProtectSys;
extern ubitfloat g_lq10VpfcAllSampSys;
extern ubitfloat g_lq10DcCurrMaxSys; 

//extern UINT16    g_u16PermitAdjust;			//calibrate mode
//extern ubitfloat g_lq10PfcRef;
extern ubitfloat g_lq10PfcPower;
extern ubitfloat g_lq10PfcPowerDisp;
//extern ubitfloat g_iq10MdlVoltDisp;//for GZBoard
//extern ubitfloat g_iq10MdlCurrDisp;//for GZBoard
extern ubitfloat g_lq10AcVoltMax;
extern ubitfloat g_lq10AcVoltMin;
extern ubitfloat g_lq2MdlCurr;
extern ubitfloat g_lq2MdlCurrMax;
extern ubitfloat g_lq10TempCtrl;
//extern ubitfloat g_lq10TempAmbiDisp;
//ADC input sample, filter, calculation--use for display and protect
extern void	vAdcTreatment(void);

//over level chk
extern void vUpDownLimit(INT32 *i32LimitData, INT32 i32LimitUp, INT32 i32LimitDown);
/*******************************************************************************
*variables and functions declare for warn treatment														  
*******************************************************************************/
extern UINT16 g_u16SciFailTime;          //sci comm fail timer
//extern UINT16 g_u16abACUV;				//rectifier Vab volt under Volt
//extern UINT16 g_u16abACOV;				//rectifier Vab volt under Volt
//extern UINT16 g_u16abACLowVoltFlag;		//rectifier Vab volt low Volt
//extern UINT16 g_u16bcACUV;				//rectifier Vbc volt under Volt
//extern UINT16 g_u16bcACOV;				//rectifier Vbc volt under Volt
//extern UINT16 g_u16bcACLowVoltFlag;		//rectifier Vbc volt low Volt
//extern UINT16 g_u16caACUV;				//rectifier Vca volt under Volt
//extern UINT16 g_u16caACOV;				//rectifier Vca volt under Volt
//extern UINT16 g_u16caACLowVoltFlag;		//rectifier Vca volt low Volt
extern UINT16 g_u16PfcPVoltOV;			//rectifier Pfc positive volt Over Volt
extern UINT16 g_u16PfcOPVoltOV;			//rectifier oPfc positive volt Over Volt
extern UINT16 g_u16PfcNVoltOV;			//rectifier Pfc negtive volt Over Volt
extern UINT16 g_u16PfcONVoltOV;			//rectifier oPfc negtive volt Over Volt
extern UINT16 g_u16OPfcUnblanceFlag;	//rectifier pfc bus  o volt unbalance flag
extern UINT16 g_u16PfcUnblanceFlag;		//rectifier pfc bus volt unbalance flag
extern UINT16 g_u16PfcVoltFaultFlag;	//rectifier pfc bus volt abnormal flag
extern UINT16 g_u16CurrUnBal;	        //count for current unbalance
extern UINT16 g_u16DcOV;				//DC inform pfc dc ov
//extern UINT16  g_u16FanPwm;				//fan pwm
extern UINT16 g_u1660sTimer;	        // count for AC over voltage 60S timing
extern UINT16 g_u16FanDutyNow;
extern UINT16 g_u16FanDutySet;
extern UINT16 g_u16FanDuty;
extern UINT16 g_u16SciRecoverFlag;
extern UINT16 g_u16SciErrFirstFlag;
extern UINT16 g_u16DcMosTemp;
extern UINT16 g_u16DcMosTempFanDelta;
extern ubitintb	g_u16MdlStatus;	      // rectifier status
extern ubitfloat	g_lq10FanVoltErr;
extern ubitfloat	g_lq10FanVoltErrOld;
extern ubitfloat	g_lq10FanPwm1;
extern ubitfloat	g_lq10FanPwm2;
extern ubitfloat	g_lq10FanPwm2Old;
//extern ubitfloat	g_lq10FanPwmKp;
//extern ubitfloat	g_lq10FanPwmKi;
extern ubitfloat 	g_lq10_VPFC_LowLmt;
extern ubitfloat	g_lq10SetVolt;
extern ubitfloat	g_lq10MdlVolt;
//extern ubitfloat	g_lq10PFCSetVoltTrue;



extern UINT16		g_u16MdlOpenBak;
//extern UINT16		g_u16PFCPwmPermit;
extern UINT32		g_u32ACDynamicuse;
extern ubitfloat	g_lq2MdlCurrFan;
extern ubitfloat	g_lq10MdlVoltFan;
//extern UINT16 g_u16CanFailTime;       // count for CAN comm with scu interrupt for gz
//extern UINT16 g_u16Box0FailTimer;     //count for can comm fail timer interrupt
//warning judge and treatment
extern void	vWarnCtrl(void);

extern int16 PRG_key0;        //   CSM Key values
extern int16 PRG_key1;
extern int16 PRG_key2;
extern int16 PRG_key3;
extern int16 PRG_key4;
extern int16 PRG_key5;
extern int16 PRG_key6;
extern int16 PRG_key7;

/*******************************************************************************
*variables and functions declare for eeprom													  
*******************************************************************************/
extern ubitintd	 g_u16EpromWr;      //eeprom write flag
//extern ubitfloat g_iq10MdlPowerFt;  //power limit default value	
//extern ubitfloat g_iq10MdlCurrFt;	//current limit default value
//extern ubitfloat g_iq10MdlVoltFt;	//dcvolt default value
//extern ubitfloat g_iq10ReonTime;	// rectifier restart time after HVSD
//extern ubitfloat g_iq10MdlVoltUp;	// dcvolt upper limit set by SCU+
extern ubitfloat g_iq10MdlTempUp;	// rectifier upper limit set by SCU+
extern UINT16 g_u16DcdcCurrRate;
//adjust parameters, rectifier operationparameters and information initialization			
extern void	vLimitInit(void);

//Write Data to EEPROM
extern UINT16 uiI2caWriteDataPointer(UINT16 u16Address, ubitfloat fTemp);

//Read Data from EEPROM
extern UINT16 uiI2caReadDataPointer(UINT16 u16Address);

//read float in three address and verify
extern ubitfloat fReadFloatDataThreePointer(UINT16 u16Address);

//write float in some one address
extern void	vWriteE2PROMSIG(void);


//write float in three address and verify
extern UINT16 ucWriteFloatDataThree(UINT16 u16Address, ubitfloat fTemp);

//Read default Data from EEPROM
//extern void ReadE2promPointer(void);
extern UINT16 uiI2caWriteData1Pointer(UINT16 u16Address, ubitfloat fTemp);
extern UINT16 uiI2caWriteData2Pointer(UINT16 u16Address, ubitfloat fTemp);
extern UINT16 uiI2caReadData1Pointer(UINT16 u16Address);
extern UINT16 uiI2caReadData2Pointer(UINT16 u16Address);
#ifdef __cplusplus
}
#endif 


#endif 


