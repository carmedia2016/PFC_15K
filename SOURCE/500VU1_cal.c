/*=============================================================================*
 *                          ALL RIGHTS RESERVED
 * 
 *  PRODUCT  :
 *
 *  FILENAME : 
 *  PURPOSE  : power calculation              
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *  
 *      
 *============================================================================*/
 
 #include "DSP280x_Device.h"             // DSP280x Headerfile Include File

/*******************************************************************************
*variables definition:these variables only can use in this file                                                                                                                   
*******************************************************************************/

//static UINT16 s_u16AcHighVoltFlag;          //the flag for AC High Volt
//static UINT16 s_u16PfcDcOkFlag;
//static UINT32 s_u32VacToVpfc;
//static UINT32 s_u32VdcToVpfc;
static UINT16 s_u16FinalVpfc;

/*******************************************************************************
*globle variables definition:these variables  can use in all of the files                                                                                                                 
*******************************************************************************/
ubitfloat g_lq10PfcVoltSet;				//Pfc Volt Set
ubitfloat g_lq10PfcVoltRef;				//Pfc Volt Ref
//ubitfloat g_lq10PfcVoltCal;
UINT16 g_u16DcDynamicFlag;			//dc load dyna flag
UINT16 g_u16DcVolt;					//dc volt from sci
UINT16 g_u16DcVoltA;
UINT16 g_u16DcVoltA1;
//UINT16 g_u16DcVoltB;
ubitfloat g_lq10DcCurrMaxSys;
//ubitfloat g_lq10PfcRef;
UINT16 g_u16PfcBusAdjDelayTimer;
//UINT16 g_u16PfcBusAdjDelayTimer1;//zzc add

UINT16 g_u16RefTestFlag;//zzc test
UINT16 g_u16PfcDynamicTimer;
UINT16 g_u16PfcDynamicFlag;
UINT16 g_u16uiVacHyst;
ubitfloat g_lq10VacABDispOld;
ubitfloat g_lq10VacBCDispOld;
ubitfloat g_lq10VacCADispOld;
ubitfloat g_lq10VacToVpfc;
ubitfloat g_lq10VdcToVpfc;
//ubitfloat g_lq10FinalVpfc;
ubitfloat g_lq10SetVolt;

/*******************************************************************************
*functions declare:these functions only can use in this file                                    
*******************************************************************************/
//PFC voltage step regulate
static  void    vPfcVoltStepRegu(void);

static  void    vPfcDiffVoltParaRegu(void);

//PFC CURRENT PI parameter regulate  
//static  void    vPFCPIRegu(void);

//Pfc vector pwm out control
//static  void    vPfcTripRegu(void);




/*******************************************************************************
 *Function name: vCircuitCal()  
 *Description :  Vref, Iref, power limit calculation, draw back if short etc
 *input:         void                                
 *global vars:   g_u16RunFlag.bit.CAL: run flag of circuit cal,115ms once 
 *output:        void 
 *CALLED BY:    main() 
 *******************************************************************************/
void  vCircuitCal(void)
{       
	
    if((g_u16ActionReady == NORMAL_RUN_STATE) && g_u16RunFlag.bit.CAL)
    {
        g_u16RunFlag.bit.CAL = 0;
        
       	
//        g_u16DcDynamicTimer++;
//		g_u16PfcDynamicTimer++;
        //pfc volt regulate 
		vPfcVoltStepRegu();

		vPfcDiffVoltParaRegu();
        
        //PFC CURRENT PI parameter regulate                            
//        vPFCPIRegu();//for new 100a may be not need
                       
        
        
        //Pfc vector pwm out control
//        vPfcTripRegu();
	
        
    }

}

/*******************************************************************************
 *Function name: vPfcVoltStepRegu()  
 *Description:   Pfc voltage  regulate
 *input:         void
 *global vars:   g_u16PfcVoltSet,g_u16PfcVoltRef:                                 
 *output:        void
 *CALLED BY:     vCircuitCal() 
 ******************************************************************************/
void vPfcDiffVoltParaRegu(void)
{	
	if((g_lq10MdlVolt.lData < VDC_300V) && (g_lq2MdlCurr.lData < IQ2_DCCURR_0A5)
	//if((g_lq2MdlCurr.lData < IQ2_DCCURR_0A5)
		&& (g_u16MdlCtrl.bit.DCON)
		&& (g_u16MdlCtrl.bit.DCNORMAL))
	{
		CputoClaVar._f32CurrDiffCal = -(float)CputoClaVar._i16PfcVoltDiffPIOut0;
	}
	else
	{
		CputoClaVar._f32CurrDiffCal = 0.0;
	}
}

/*******************************************************************************
 *Function name: vPfcVoltStepRegu()  
 *Description:   Pfc voltage  regulate
 *input:         void
 *global vars:   g_u16PfcVoltSet,g_u16PfcVoltRef:                                 
 *output:        void
 *CALLED BY:     vCircuitCal() 
 ******************************************************************************/
void vPfcVoltStepRegu(void)
{
	ubitfloat	lCalTemp, lTempVpfc;

	//pfc bus voltage set (come from dc)limit
	//if(g_lq10PfcVoltSet.lData > VPFC_SET_420V)
	if(g_lq10PfcVoltSet.lData > VPFC_SET_410V)
	{
		//g_lq10PfcVoltSet.lData = VPFC_SET_420V;
		g_lq10PfcVoltSet.lData = VPFC_SET_410V;
	}
	else if(g_lq10PfcVoltSet.lData < VPFC_SET_50V)
	{
		g_lq10PfcVoltSet.lData = VPFC_SET_50V;
	}

	//1/10.24<<10=100.045, change true Vref to loop caculate Vpfc reference 
//	g_lq10PfcVoltRef.lData = _IQ10mpy(IsrVars.u16PfcVoltRef,VREF_TO_PFC);
	g_lq10PfcVoltRef.lData = (long)(IsrVars.u16PfcVoltRef * 100.045);
	
	//pfc bus voltage set soft change
	if(g_lq10PfcVoltRef.lData < (g_lq10PfcVoltSet.lData - VPFC_SET_2V))
	{
		g_lq10PfcVoltRef.lData = g_lq10PfcVoltRef.lData + VPFC_SET_2V;
	}
	else if(g_lq10PfcVoltRef.lData > (g_lq10PfcVoltSet.lData + VPFC_SET_2V))
	{
		g_lq10PfcVoltRef.lData = g_lq10PfcVoltRef.lData - VPFC_SET_2V;
	}
	else
	{
		g_lq10PfcVoltRef.lData = g_lq10PfcVoltSet.lData;
	}
	
	//pfc bus voltage set in monitor
	if(g_u16MdlCtrl.bit.INCALIBR == CALIBRA_RUN_MODE)//module in calibrate mode
	{
	//	lCalTemp.lData = _IQ10mpy(g_lq10PfcVoltRef.lData, g_lq10PfcCtrlSys.lData);
		lCalTemp.lData = _IQ10mpy(g_lq10PfcVoltRef.lData, g_lq10VpfcAllSampSys.lData);
		IsrVars.u16PfcVoltRef = (UINT16)((_IQ10mpy(IQ10_PFC_SET_FACTOR, lCalTemp.lData)) >> 10);
	
				
	}
	/*else if((g_lq10AcVoltMax.lData - g_lq10AcVoltMin.lData) > VAC_LINE_20V)
	{
		g_u16uiVacHyst = 1;
		g_lq10PfcVoltSet.lData = VPFC_SET_378V;
		//lCalTemp.lData = _IQ10mpy(g_lq10PfcVoltRef.lData, g_lq10PfcCtrlSys.lData);
		lCalTemp.lData = _IQ10mpy(g_lq10PfcVoltRef.lData, g_lq10VpfcAllSampSys.lData);
		IsrVars.u16PfcVoltRef = (UINT16)((_IQ10mpy(IQ10_PFC_SET_FACTOR, 
								lCalTemp.lData)) >> 10);
	}	
	else if(((g_lq10AcVoltMax.lData - g_lq10AcVoltMin.lData) > VAC_LINE_15V) && (g_u16uiVacHyst == 1))
	{
		g_lq10PfcVoltSet.lData = VPFC_SET_378V;
	//	lCalTemp.lData = _IQ10mpy(g_lq10PfcVoltRef.lData, g_lq10PfcCtrlSys.lData);
	       lCalTemp.lData = _IQ10mpy(g_lq10PfcVoltRef.lData, g_lq10VpfcAllSampSys.lData );
		IsrVars.u16PfcVoltRef = (UINT16)((_IQ10mpy(IQ10_PFC_SET_FACTOR, 
								lCalTemp.lData)) >> 10);
	}*/	
	else if((g_u16MdlCtrl.bit.DCON) && (g_u16MdlCtrl.bit.DCNORMAL))
	{
		g_u16uiVacHyst = 0;
		g_u16PfcBusAdjDelayTimer++;
		if(g_u16PfcBusAdjDelayTimer >= TIME_CAL_1S2)
		{
			g_u16PfcBusAdjDelayTimer = TIME_CAL_1S2;
			g_lq10VacToVpfc.lData =((_IQmpy(g_u32ACDynamicuse,IQ10_AC_PFC_FACTOR)) + VPFC_6V);
			vUpDownLimit(&g_lq10VacToVpfc.lData,VPFC_400V,VPFC_200V);

			/*if(g_lq10MdlVolt.lData < ((INT32)480<<10))
			{
				gStatus = 1;
			}
			else if((g_lq10MdlVolt.lData < ((INT32)525<<10)) && (g_lq10MdlVolt.lData > ((INT32)485<<10)))
			{
				gStatus = 0;
			}
			else if(g_lq10MdlVolt.lData > ((INT32)530<<10))
			{
				gStatus = 2;
			}

			if(gStatus == 1)
			{
				lTempVpfc.lData = ((INT32)290<<10);
			}
			else if(gStatus == 0)
			{
				lTempVpfc.lData	= (_IQmpy ((INT32)612, g_lq10MdlVolt.lData));
			}
			else if(gStatus == 2)
			{
				lTempVpfc.lData	= ((INT32)8<<10) + (_IQmpy((INT32)558, g_lq10MdlVolt.lData));
			}*/
			if(g_lq10MdlVolt.lData < ((INT32)485<<10))
			{
				BitFlag.bit.STATUSFLAG = 1;
			}
			else if((g_lq10MdlVolt.lData < ((INT32)520<<10)) && (g_lq10MdlVolt.lData > ((INT32)490<<10)))
			{
				BitFlag.bit.STATUSFLAG = 0;
			}
			else if(g_lq10MdlVolt.lData > ((INT32)525<<10))
			{
				BitFlag.bit.STATUSFLAG = 2;
			}

			if(BitFlag.bit.STATUSFLAG == 1)
			{
				lTempVpfc.lData = ((INT32)290<<10);
			}
			else if(BitFlag.bit.STATUSFLAG == 0)
			{
				lTempVpfc.lData	= (_IQmpy ((INT32)606, g_lq10MdlVolt.lData));
			}
			else if(BitFlag.bit.STATUSFLAG == 2)
			{
				lTempVpfc.lData	= (_IQmpy((INT32)558, g_lq10MdlVolt.lData));
			}

			//lTempVpfc.lData	= (_IQmpy((INT32)797, g_lq10MdlVolt.lData));
		
			//lTempVpfc.lData	= ((INT32)8<<10) + (_IQmpy((INT32)558, g_lq10MdlVolt.lData));
			
			//lTempVpfc.lData	= ((INT32)2<<10) + (_IQmpy((INT32)569, g_lq10MdlVolt.lData));

			//lTempVpfc.lData	= ((INT32)(-5)<<10) + (_IQmpy((INT32)558, g_lq10MdlVolt.lData));

			/*lTempVpfc.lData	= (_IQmpy((INT32)558, g_lq10MdlVolt.lData));
			
			if(g_u16MdlCtrl.bit.PFCVOLT)// 手动调压使能
			{
				g_lq10VdcToVpfc.lData = g_lq10PFCSetVoltTrue.lData;
			}
			else
			{
				g_lq10VdcToVpfc.lData = (UINT32)lTempVpfc.lData;
			}*/

			

			g_lq10VdcToVpfc.lData = (UINT32)lTempVpfc.lData;

			//vUpDownLimit(&g_lq10VdcToVpfc.lData,VPFC_420V, g_lq10_VPFC_LowLmt.lData);
			// 限幅290~410
			vUpDownLimit(&g_lq10VdcToVpfc.lData,VPFC_410V, g_lq10_VPFC_LowLmt.lData);

			if(g_lq10VdcToVpfc.lData > g_lq10VacToVpfc.lData)
			{
				s_u16FinalVpfc = (UINT16)(_IQmpy(g_lq10VdcToVpfc.lData,IQ10_PFC_SET_FACTOR) >>10);
			}
			else
			{
				s_u16FinalVpfc = (UINT16)(_IQmpy(g_lq10VacToVpfc.lData,IQ10_PFC_SET_FACTOR) >>10);
			}

			if(s_u16FinalVpfc > (IsrVars.u16PfcVoltRef + VPFC_STEP_4V88))
			{
				IsrVars.u16PfcVoltRef = IsrVars.u16PfcVoltRef + VPFC_STEP_4V88;
			}
			else if(s_u16FinalVpfc < (IsrVars.u16PfcVoltRef - VPFC_STEP_19V5))
			{
				IsrVars.u16PfcVoltRef = IsrVars.u16PfcVoltRef - VPFC_STEP_19V5;
			}
			else
			{
				IsrVars.u16PfcVoltRef = s_u16FinalVpfc;
			}

		}	
	}
	else
	{
		g_u16uiVacHyst = 0;
		//g_lq10PfcVoltSet.lData = VPFC_SET_378V;
		g_lq10PfcVoltSet.lData = VPFC_SET_340V;
	//	lCalTemp.lData = _IQ10mpy(g_lq10PfcVoltRef.lData, g_lq10PfcCtrlSys.lData);
		lCalTemp.lData = _IQ10mpy(g_lq10PfcVoltRef.lData, g_lq10VpfcAllSampSys.lData);
		IsrVars.u16PfcVoltRef = (UINT16)((_IQ10mpy(IQ10_PFC_SET_FACTOR, lCalTemp.lData)) >> 10);				
	}

}



//===========================================================================
// No more.
//===========================================================================

