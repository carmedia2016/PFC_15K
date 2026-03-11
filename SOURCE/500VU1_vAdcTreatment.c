/*===========================================================================*

 *
 *  PRODUCT  : 
 *
 *  FILENAME : 
 *  PURPOSE  : analog sample, filter,calculation       
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *
 *----------------------------------------------------------------------------
 *  GLOBAL VARIABLES
 *    NAME                                    DESCRIPTION
 *    see variables definition for detail information     
 *      
 *----------------------------------------------------------------------------
 *  GLOBAL FUNCTIONS
 *    NAME                                    DESCRIPTION
 *    see functions declare for detail information 
 *   
 *==========================================================================*/

#include "DSP280x_Device.h"		// DSP280x Headerfile Include File

/*****************************************************************************
*variables definition:these variables only can use in this file 														  
*****************************************************************************/
//static INT32 s_ai32AdcDataAcVoltRef[16];  // adc data buffer for ac Ref volt 
//static INT32 s_i32AdcSumAcVoltRef;        // sum of the last several adc data 
                                      
//static INT32 s_ai32AdcData3V2Ref[16];  // adc data buffer for ac Ref volt 
//static INT32 s_i32AdcSum3V2Ref;        // sum of the last several adc data

//static INT32 s_ai32AdcDataFanVolt[16];  // adc data buffer for fan volt
//static INT32 s_i32AdcSumFanVolt;        // sum of the last several adc data 
                                      
//static INT32 s_ai32AdcDataTempPfc[16];  // adc data buffer for temp pfc
//static INT32 s_i32AdcSumTempPfc;       // sum of the last several adc data 

//static INT32 s_ai32AdcDataFanGndVoltM[16];	//adc data buffer for fan gnd volt
//static INT32 s_i32AdcSumFanGndVoltM;   // sum of the last several adc data

static INT32 s_ai32AdcDataAcab[31];
static INT32 s_i32AdcSumAcab;

static INT32 s_ai32AdcDataAcbc[31]; 
static INT32 s_i32AdcSumAcbc; 

static INT32 s_ai32AdcDataAcca[31]; 
static INT32 s_i32AdcSumAcca;

static INT32 s_ai32AdcDataacA[16];
static INT32 s_i32AdcSumacA;

static INT32 s_ai32AdcDataacB[16];
static INT32 s_i32AdcSumacB;

static INT32 s_ai32AdcDataacC[16];
static INT32 s_i32AdcSumacC;

static INT32 s_ai32AdcDataPfcVp[31];
static INT32 s_i32AdcSumPfcVp;

//static INT32 s_ai32AdcDataPfcPower[31];
//static INT32 s_i32AdcSumPfcPower;

static INT32 s_ai32AdcDataPfcVn[31];
static INT32 s_i32AdcSumPfcVn;      

static INT32 s_ai32AdcDataPfcOVp[16];
static INT32 s_i32AdcSumPfcOVp;

static INT32 s_ai32AdcDataPfcOVn[16];
static INT32 s_i32AdcSumPfcOVn;

static INT32 s_ai32AdcDataTempU[31];  // adc data buffer for U1 board temp 
static INT32 s_i32AdcSumTempU;	 	  // sum of the last several adc data of
                                      // U1 board temp

static UINT16 s_u16AdcPoint;          //the point for ADC cal
static UINT16 s_u16AdcPoint1; 

//static UINT16 s_u16SOS1S2Choose;	  // S0,S1,S2 choose flag
static UINT16 s_u16NochangeDelay;		// ac filter
//static UINT16 s_u16LoadOffSetDelay;  // delay for load off Set if AC>280V

/*****************************************************************************
*globle variables definition:these variables  can use in all of the files 														  
*****************************************************************************/

UINT32 g_u32ACDynamicuse;
UINT32 g_u32IaSum;
UINT32 g_u32IbSum;
UINT32 g_u32IcSum;

ubitfloat g_lq10TempAmbi;		// rectifier intake temperature
//ubitfloat g_lq10TempAmbiDisp;	//rectifier intake temperature for display
ubitfloat g_lq10TempPfc;			// rectifier pfc temperature
//UINT16 g_u16TempPfcDisp;		//rectifier pfc temperature for display
ubitfloat g_lq10TempDc;			// rectifier Dc temperature
ubitfloat g_lq10TempDcDisp;			// rectifier Dc temperature + 50
ubitfloat g_lq10VAB;				// rectifier Vab Volt
ubitfloat g_iq10VacABDisp;       // rectifier Vab Volt
ubitfloat g_lq10VabRmsTemp1;			// rectifier Vab Volt
ubitfloat g_lq10VabRmsTemp;			// rectifier Vab Volt
ubitfloat g_lq10VBC;				// rectifier Vbc Volt
ubitfloat g_iq10VacBCDisp;       // rectifier Vbc Volt
ubitfloat g_lq10VbcRmsTemp1;			// rectifier Vbc Volt
ubitfloat g_lq10VbcRmsTemp;			// rectifier Vbc Volt
ubitfloat g_lq10VCA;				// rectifier Vca Volt
ubitfloat g_lq10VacCADisp;       // rectifier Vca Volt
ubitfloat g_lq10VcaRmsTemp1;			// rectifier Vca Volt
ubitfloat g_lq10VcaRmsTemp;			// rectifier Vca Volt
UINT16    g_u16AcChangeFlag; 	// ac change flag
ubitfloat g_lq10PfcVp;			// rectifier positive Vpfc Volt
ubitfloat g_lq10PfcVpDisp;		// rectifier positive Vpfc Volt
ubitfloat g_lq10PfcVn;			// rectifier negtive Vpfc Volt
ubitfloat g_lq10PfcVnDisp;			// rectifier negtive Vpfc Volt
ubitfloat g_lq10PfcOVpDisp;	    // rectifier p positive Vpfc Volt
ubitfloat g_lq10PfcOVnDisp;		// rectifier N negtive Vpfc Volt
ubitfloat g_lq10VacMaxA;			// rectifier A phase max Volt
ubitfloat g_lq10VacMaxB;			// rectifier B phase max Volt
ubitfloat g_lq10VacMaxC;			// rectifier c phase max Volt
UINT16    g_u16PfcVpDisp;		// communicate use pfc Vp
UINT16    g_u16PfcVnDisp;		// communicate use pfc Vn
//ubitfloat g_iq10AcVoltRef;			//1.6V sample
//ubitfloat g_iq10AcVoltRefUse;		//1.6V sample after filter
ubitfloat g_lq10FanVolt;				//fan volt sample
ubitfloat g_lq10FanVoltUse;			//fan volt sample after filter
ubitfloat g_lq10AcabSampSysa;		//ac vab volt samp sys a,b
ubitfloat g_lq10AcabSampSysb;
ubitfloat g_lq10AcbcSampSysa;		//ac vbc volt samp sys a,b
ubitfloat g_lq10AcbcSampSysb;
ubitfloat g_lq10AccaSampSysa;		//ac vca volt samp sys a,b
ubitfloat g_lq10AccaSampSysb;

//ubitfloat g_lq10DcUpSampSysa;
//ubitfloat g_lq10DcUpSampSysb;
//ubitfloat g_lq0DcUpSampSysa;
//ubitfloat g_lq0DcUpSampSysb;

//ubitfloat g_lq10DcDnSampSysa;
//ubitfloat g_lq10DcDnSampSysb;
//ubitfloat g_lq0DcDnSampSysa;
//ubitfloat g_lq0DcDnSampSysb;

//ubitfloat g_lq10DcUpConSysa;
//ubitfloat g_lq10DcUpConSysb;
//ubitfloat g_lq0DcUpConSysa;
//ubitfloat g_lq0DcUpConSysb;

//ubitfloat g_lq10DcDnConSysa;
//ubitfloat g_lq10DcDnConSysb;
//ubitfloat g_lq0DcDnConSysa;
//ubitfloat g_lq0DcDnConSysb;









ubitfloat g_lq0AcabSampSysa;		//ac vab volt samp sys a,b
ubitfloat g_lq0AcabSampSysb;
ubitfloat g_lq0AcbcSampSysa;		//ac vbc volt samp sys a,b
ubitfloat g_lq0AcbcSampSysb;
ubitfloat g_lq0AccaSampSysa;		//ac vca volt samp sys a,b
ubitfloat g_lq0AccaSampSysb;


//UINT16    g_u16PermitAdjust;			//calibrate mode
ubitfloat g_lq10VacABDisp;
ubitfloat g_lq10VacBCDisp;
ubitfloat g_lq10PfcPower;
ubitfloat g_lq10PfcPowerDisp;
//ubitfloat g_iq10MdlVoltDisp;//for GZBoard
//ubitfloat g_iq10MdlCurrDisp;//for GZBoard 
ubitfloat g_lq10AcVoltMax;
ubitfloat g_lq10AcVoltMin;



/*****************************************************************************
*functions declare:these functions only can use in this file                                    
*****************************************************************************/
//PFC HEAT sensor cal 
void vPFCTemperatureCal(void);

//AC ab line volt cal
void vAcabVoltCal(void);

//AC bc line volt cal
void vAcbcVoltCal(void);

//AC ca line volt cal
void vAccaVoltCal(void);

//AC phase volt cal
void vAcPhaseVoltCal(void);

//AC max and min volt cal
void vAcMaxMinVoltCal(void);

//AC BUS volt cal
void vPfcVoltCal(void);

//AC OVER BUS volt cal
void vPfcOverVoltCal(void);
//change PI parameter and VacRmsSqrInv
void vPIandVacSqrInvCal(void);

//input current filter, for input current adjust
void vVacCurrFilterCal(void); 

/*****************************************************************************
 *FUNCTION: vAdcTreatment  
 *PURPOSE:  ADC input sample, filter, calculation--use for display and protect                                                   
 *INPUT:    g_u16RunFlag.bit.ADC ;  25ms once                                  
 *global vars: g_u16RunFlag
 *RETURN:   void
 *CALLS: 
 *CALLED BY: main()
 *Author:
 *Date:   
 *****************************************************************************/

void vAdcTreatment(void)
{
	if(g_u16RunFlag.bit.ADC) 	 
	{
		// 25mS ad samp & filter calculation flag
		g_u16RunFlag.bit.ADC = 0;
		
		//VAD_COMM conctrl
//		vS0S1S2Ctrl();

		//PFC temperature protect sample
		vPFCTemperatureCal();
				
		//ab,bc,ca line volt cal
		vAcabVoltCal();
		vAcbcVoltCal();
		vAccaVoltCal();

		
		//AC phase volt cal
		vAcPhaseVoltCal();

		//AC max and min caculate
		vAcMaxMinVoltCal();

		//pfc volt cal  and filter 
		vPfcVoltCal();
	    vPfcOverVoltCal();
		//pfc power cal  and filter 
//		vPfcPowerCal();

		//U1 board temperature cal and filter
//		vU1TemperatureCal();
//		vU1TemperatureFilter();
//	    v3V2VoltCal();

		//change PI parameter and VacRmsSqrInv
		vPIandVacSqrInvCal();

		//input current filter, for input current adjust
		vVacCurrFilterCal();

		// count add 1, max 30 
		s_u16AdcPoint++;
		if( s_u16AdcPoint >= 30)
		{
			s_u16AdcPoint = 0;
		}

		s_u16AdcPoint1++;
		if( s_u16AdcPoint1 >= 15)
		{
			s_u16AdcPoint1 = 0;
		}
		
	}
}


/*****************************************************************************
 *FUNCTION: vPFCTemperatureCal()  
 *PURPOSE:  PFC Temprature cal                                                     
 *INPUT:     void
 *global vars:   g_lq10TempPfc.lData            
 *output:        void  
 *CALLED BY:     vS0S1S2Ctrl()
 *Author:
 *Date:               
 ****************************************************************************/
void vPFCTemperatureCal(void)
{

	ubitfloat	lq10Temp;

	//U1 temp sample
	lq10Temp.lData = (INT32)adValueTemPFC;

	//cal U1 temperature  sum for filter ,1C -> 1024cnt(Q10)
	s_ai32AdcDataTempU[30] = lq10Temp.lData;//g_lq10TempAmbi.lData;
	s_i32AdcSumTempU += s_ai32AdcDataTempU[30] 
	                    - s_ai32AdcDataTempU[s_u16AdcPoint];
	s_ai32AdcDataTempU[s_u16AdcPoint] = s_ai32AdcDataTempU[30];

	//cal U1 temperture ave/
	lq10Temp.lData = _IQ10mpy(s_i32AdcSumTempU,IQ10_TEMP_ADC_FACTOR) + 163840; // ²¹³¥5¶È20170301

	//filter with Volt*0.95+Tmp*0.05	
//	lq10Temp.lData = (g_lq10TempAmbiDisp.lData * IQ10_ADC_TEMP_FILTA 
//	                  + lq10Temp.lData * IQ10_ADC_TEMP_FILTB) >> 10;
	
	//limit the temp value
	vUpDownLimit(&lq10Temp.lData,TEMP_4096AD,TEMP_0AD);
	g_lq10TempPfc.lData = lq10Temp.lData;
	g_u16TempPfcDisp = (UINT16)(g_lq10TempPfc.lData>>10);

                    
}

/*****************************************************************************
 *FUNCTION: vAcabVoltCal  
 *PURPOSE:  AB Line volt cal and filter                                                    
 *INPUT:  IsrVars.u16AcABVoltRmsUse  
 *global vars:  
 *RETURN:   g_lq10VAB.lData,:  g_iq10VacABDisp.lData
 *CALLS: 
 *CALLED BY: vAdcTreatment()
 *Author:
 *Date:                                
 ****************************************************************************/
void vAcabVoltCal(void)
{
    ubitfloat lCalTemp,lq10Temp;//lq10RmsTmp;
  
	s_ai32AdcDataAcab[30] = IsrVars.u16AcABVoltRmsUse;
	s_i32AdcSumAcab += s_ai32AdcDataAcab[30] - s_ai32AdcDataAcab[s_u16AdcPoint];
	s_ai32AdcDataAcab[s_u16AdcPoint] = s_ai32AdcDataAcab[30];
	   
    // AC AB calculation
	lCalTemp.lData = _IQ10mpy(s_i32AdcSumAcab,IQ10_VAC_ADC_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_LINE_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_SUM_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,g_lq10AcabSampSysa.lData) + g_lq10AcabSampSysb.lData;
	
	g_lq10VabRmsTemp1.lData = g_lq10VabRmsTemp.lData;
	g_lq10VabRmsTemp.lData = (INT32)IsrVars.u16AcABVoltRmsUse;
    
        		
//	if (((labs(g_lq10VabRmsTemp.lData - g_lq10VabRmsTemp1.lData) > VAC_24V)
//		||(g_u16AcChangeFlag == 1))&&(g_u16MdlCtrl.bit.INCALIBR == 0))
	if ((labs(g_lq10VabRmsTemp.lData - g_lq10VabRmsTemp1.lData) > VAC_24V)
		||(g_u16AcChangeFlag == 1)||(g_u16ActionReady < NORMAL_RUN_STATE))
	{
		lq10Temp.lData = _IQ10mpy(g_lq10VabRmsTemp.lData, IQ10_VAC_ADC_FACTOR);

		lq10Temp.lData = _IQ10mpy(lq10Temp.lData, IQ10_VAC_LINE_FACTOR);

		g_lq10VAB.lData =_IQ10mpy(lq10Temp.lData,g_lq10AcabSampSysa.lData) + g_lq10AcabSampSysb.lData;

		g_u16AcChangeFlag = 1;
	}
	else
	{
		g_lq10VAB.lData = _IQ10mpy(g_lq10VAB.lData,IQ10_ADC_VAC_FILTA) + _IQ10mpy(lCalTemp.lData,IQ10_ADC_VAC_FILTB);
	}

	vUpDownLimit(&g_lq10VAB.lData,VAC_LINE_605V,VAC_LINE_0V);
	g_lq10VacABDisp.lData = g_lq10VAB.lData;

}

/*****************************************************************************
 *FUNCTION: vAcbcVoltCal  
 *PURPOSE:  BC Line volt cal and filter                                                    
 *INPUT:  IsrVars.u16AcBCVoltRmsUse  
 *global vars:  
 *RETURN:   g_lq10VBC.lData,:  g_iq10VacBCDisp.lData
 *CALLS: 
 *CALLED BY: vAdcTreatment()
 *Author:
 *Date:                                
 ****************************************************************************/
void vAcbcVoltCal(void)
{
    ubitfloat	lCalTemp,lq10Temp;//lq10RmsTmp;
   
	s_ai32AdcDataAcbc[30] = IsrVars.u16AcBCVoltRmsUse;
	s_i32AdcSumAcbc += s_ai32AdcDataAcbc[30] 
	                 - s_ai32AdcDataAcbc[s_u16AdcPoint];
	s_ai32AdcDataAcbc[s_u16AdcPoint] = s_ai32AdcDataAcbc[30];
	   
    // AC AB calculation
	lCalTemp.lData = _IQ10mpy(s_i32AdcSumAcbc,IQ10_VAC_ADC_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_LINE_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_SUM_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,g_lq10AcbcSampSysa.lData)
					+ g_lq10AcbcSampSysb.lData;
	
	g_lq10VbcRmsTemp1.lData = g_lq10VbcRmsTemp.lData;
	g_lq10VbcRmsTemp.lData = (INT32)IsrVars.u16AcBCVoltRmsUse;
    
        		
//	if (((labs(g_lq10VbcRmsTemp.lData - g_lq10VbcRmsTemp1.lData) > VAC_24V)
//		||(g_u16AcChangeFlag == 1))&&(g_u16MdlCtrl.bit.INCALIBR == 0))
	if ((labs(g_lq10VbcRmsTemp.lData - g_lq10VbcRmsTemp1.lData) > VAC_24V)
		||(g_u16AcChangeFlag == 1)||(g_u16ActionReady < NORMAL_RUN_STATE))
	{
		lq10Temp.lData = _IQ10mpy(g_lq10VbcRmsTemp.lData,
									  IQ10_VAC_ADC_FACTOR);

		lq10Temp.lData = _IQ10mpy(lq10Temp.lData,
									  IQ10_VAC_LINE_FACTOR);

		g_lq10VBC.lData =_IQ10mpy(lq10Temp.lData,g_lq10AcbcSampSysa.lData)
								+ g_lq10AcbcSampSysb.lData;

		g_u16AcChangeFlag = 1;
	}
	else
	{
		g_lq10VBC.lData = _IQ10mpy(g_lq10VBC.lData,IQ10_ADC_VAC_FILTA)
						+ _IQ10mpy(lCalTemp.lData,IQ10_ADC_VAC_FILTB);
	
	}

	vUpDownLimit(&g_lq10VBC.lData,VAC_LINE_605V,VAC_LINE_0V);
	g_lq10VacBCDisp.lData = g_lq10VBC.lData;
	
}
/*****************************************************************************
 *FUNCTION: vAccaVoltCal  
 *PURPOSE:  CA Line volt cal and filter                                                    
 *INPUT:  IsrVars.u16AcCAVoltRmsUse  
 *global vars:  
 *RETURN:   g_lq10VCA.lData,:  g_lq10VacCADisp.lData
 *CALLS: 
 *CALLED BY: vAdcTreatment()
 *Author:
 *Date:                                
 ****************************************************************************/
void vAccaVoltCal(void)
{
    ubitfloat	lCalTemp,lq10Temp;//lq10RmsTmp;
   
	s_ai32AdcDataAcca[30] = IsrVars.u16AcCAVoltRmsUse;
	s_i32AdcSumAcca += s_ai32AdcDataAcca[30] 
	                 - s_ai32AdcDataAcca[s_u16AdcPoint];
	s_ai32AdcDataAcca[s_u16AdcPoint] = s_ai32AdcDataAcca[30];
	   
    // AC AB calculation
	lCalTemp.lData = _IQ10mpy(s_i32AdcSumAcca,IQ10_VAC_ADC_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_LINE_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_SUM_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,g_lq10AccaSampSysa.lData)
					+ g_lq10AccaSampSysb.lData;
	
	g_lq10VcaRmsTemp1.lData = g_lq10VcaRmsTemp.lData;
	g_lq10VcaRmsTemp.lData = (INT32)IsrVars.u16AcCAVoltRmsUse;
    
        		
//	if (((labs(g_lq10VcaRmsTemp.lData - g_lq10VcaRmsTemp1.lData) > VAC_24V)
//		||(g_u16AcChangeFlag == 1))&&(g_u16MdlCtrl.bit.INCALIBR == 0))
	if ((labs(g_lq10VcaRmsTemp.lData - g_lq10VcaRmsTemp1.lData) > VAC_24V)
		||(g_u16AcChangeFlag == 1)||(g_u16ActionReady < NORMAL_RUN_STATE))

	{
		lq10Temp.lData = _IQ10mpy(g_lq10VcaRmsTemp.lData,
									  IQ10_VAC_ADC_FACTOR);

		lq10Temp.lData = _IQ10mpy(lq10Temp.lData,
									  IQ10_VAC_LINE_FACTOR);

		g_lq10VCA.lData =_IQ10mpy(lq10Temp.lData,g_lq10AccaSampSysa.lData)
								+ g_lq10AccaSampSysb.lData;

		g_u16AcChangeFlag = 1;
	}
	else
	{
		g_lq10VCA.lData = _IQ10mpy(g_lq10VCA.lData,IQ10_ADC_VAC_FILTA)
						+ _IQ10mpy(lCalTemp.lData,IQ10_ADC_VAC_FILTB);
	
	}

	 
	if(g_u16AcChangeFlag)
	{
		s_u16NochangeDelay++;
		if (s_u16NochangeDelay >= TIME_AD_200MS)
		{
			s_u16NochangeDelay = 0;
			g_u16AcChangeFlag = 0;
		}		
	}	

	vUpDownLimit(&g_lq10VCA.lData,VAC_LINE_605V,VAC_LINE_0V);
	g_lq10VacCADisp.lData = g_lq10VCA.lData;

}

/*****************************************************************************
 *FUNCTION: vAcMaxMinVoltCal  
 *PURPOSE:  phase volt max and min voltage caculate                                                    
 *INPUT:  g_lq10VacABDisp.lData; g_lq10VacBCDisp.lData; g_lq10VacCADisp.lData  
 *global vars:  
 *RETURN:  g_lq10AcVoltMax.lData; g_lq10AcVoltMin.lData
 *CALLS: 
 *CALLED BY: vAdcTreatment()
 *Author:
 *Date:                                
 ****************************************************************************/
void vAcMaxMinVoltCal(void)
{
	g_lq10AcVoltMax.lData =  g_lq10VacABDisp.lData;
	g_lq10AcVoltMin.lData =  g_lq10VacABDisp.lData;

	if(g_lq10VacBCDisp.lData < g_lq10AcVoltMin.lData)
	{
		g_lq10AcVoltMin.lData = g_lq10VacBCDisp.lData;
	}
	else
	{
		g_lq10AcVoltMax.lData = g_lq10VacBCDisp.lData;
	}

	if(g_lq10VacCADisp.lData < g_lq10AcVoltMin.lData)
	{
		g_lq10AcVoltMin.lData = g_lq10VacCADisp.lData;
	}
	if(g_lq10VacCADisp.lData > g_lq10AcVoltMax.lData)
	{
		g_lq10AcVoltMax.lData = g_lq10VacCADisp.lData;
	}

}


/*****************************************************************************
 *FUNCTION: vAcPhaseVoltCal  
 *PURPOSE:  phase volt cal and filter                                                    
 *INPUT:  IsrVars.u16VcaRmsUse  
 *global vars:  
 *RETURN:   g_lq10VCA.lData,:  g_iq10VacCADisp.lData
 *CALLS: 
 *CALLED BY: vAdcTreatment()
 *Author:
 *Date:                                
 ****************************************************************************/
void vAcPhaseVoltCal(void)
{
    ubitfloat	lCalTemp;
   
    // AC A calculation
	s_ai32AdcDataacA[15] = IsrVars.u16VacAMax;
	s_i32AdcSumacA += s_ai32AdcDataacA[15] 
	                 - s_ai32AdcDataacA[s_u16AdcPoint1];
	s_ai32AdcDataacA[s_u16AdcPoint1] = s_ai32AdcDataacA[15];
	   
    lCalTemp.lData = _IQ10mpy(s_i32AdcSumacA,IQ10_VAC_ADC_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_PHASE_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_PHASE_SUM_FACTOR);
	
	g_lq10VacMaxA.lData = lCalTemp.lData;

	
	// AC B calculation
	s_ai32AdcDataacB[15] = IsrVars.u16VacBMax;
	s_i32AdcSumacB += s_ai32AdcDataacB[15] 
	                 - s_ai32AdcDataacB[s_u16AdcPoint1];
	s_ai32AdcDataacB[s_u16AdcPoint1] = s_ai32AdcDataacB[15];
	   
    lCalTemp.lData = _IQ10mpy(s_i32AdcSumacB,IQ10_VAC_ADC_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_PHASE_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_PHASE_SUM_FACTOR);
	
	g_lq10VacMaxB.lData = lCalTemp.lData;
	

	// AC C calculation
	s_ai32AdcDataacC[15] = IsrVars.u16VacCMax;
	s_i32AdcSumacC += s_ai32AdcDataacC[15] 
	                 - s_ai32AdcDataacC[s_u16AdcPoint1];
	s_ai32AdcDataacC[s_u16AdcPoint1] = s_ai32AdcDataacC[15];
	   
    lCalTemp.lData = _IQ10mpy(s_i32AdcSumacC,IQ10_VAC_ADC_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_VAC_PHASE_FACTOR);
	lCalTemp.lData = _IQ10mpy(lCalTemp.lData,IQ10_PHASE_SUM_FACTOR);
	
	g_lq10VacMaxC.lData = lCalTemp.lData;

	IsrVars.u16VacAMax = 0;
	IsrVars.u16VacBMax = 0;
	IsrVars.u16VacCMax = 0;
	

}
/*****************************************************************************
 *FUNCTION: vPfcVoltCal()  
 *PURPOSE:  pfc volt cal and adjust                                                    
 *INPUT:    void
 *global vars:                 
 *RETURN:       void
 *CALLS:  
 *CALLED BY:    vAdcTreatment()
 *Author:
 *Date: 
 ****************************************************************************/	
void vPfcVoltCal(void)
{
	ubitfloat	lCalTemp;
	ubitfloat	lq10Temp;

	//pfc volt sample
	lq10Temp.lData = (INT32)IsrVars.u16PfcVp;			
	
	//PFC volt cal 1v -> 1024cnt(Q10)
	lq10Temp.lData = _IQ10mpy(lq10Temp.lData,IQ10_VPFC_ADC_FACTOR);

	//pfc volt adjust
	g_lq10PfcVp.lData = _IQ10mpy(lq10Temp.lData,g_lq10VpfcAllSampSys.lData);	
	// PFC VP calculation
	s_ai32AdcDataPfcVp[30] = g_lq10PfcVp.lData;
	s_i32AdcSumPfcVp += s_ai32AdcDataPfcVp[30] 
	                 - s_ai32AdcDataPfcVp[s_u16AdcPoint];
	s_ai32AdcDataPfcVp[s_u16AdcPoint] = s_ai32AdcDataPfcVp[30];
		
	lCalTemp.lData = _IQ10div(s_i32AdcSumPfcVp,(INT32)30 << 10);	
		
	if (labs(lCalTemp.lData - g_lq10PfcVpDisp.lData) < VPFC_0V3)
	{
		lCalTemp.lData = _IQ10mpy(g_lq10PfcVpDisp.lData,IQ10_ADC_VPFC_FILTA) + _IQ10mpy(lCalTemp.lData,IQ10_ADC_VPFC_FILTB);
	}
	
	//limit display pfc volt
	vUpDownLimit(&lCalTemp.lData,VPFC_510V,VPFC_60V);
	g_lq10PfcVpDisp.lData = lCalTemp.lData;
	
	// PFC Vn calculation
	
	//pfc volt sample
	lq10Temp.lData = (INT32)IsrVars.u16PfcVn;
	//PFC volt cal 1v -> 1024cnt(Q10)
	lq10Temp.lData = _IQ10mpy(lq10Temp.lData,IQ10_VPFC_ADC_FACTOR);

	//pfc volt adjust
	g_lq10PfcVn.lData = _IQ10mpy(lq10Temp.lData,g_lq10VpfcAllSampSys.lData);

	s_ai32AdcDataPfcVn[30] = g_lq10PfcVn.lData;
	s_i32AdcSumPfcVn += s_ai32AdcDataPfcVn[30] 
	                 - s_ai32AdcDataPfcVn[s_u16AdcPoint];
	s_ai32AdcDataPfcVn[s_u16AdcPoint] = s_ai32AdcDataPfcVn[30];
	   
    lCalTemp.lData = _IQ10div(s_i32AdcSumPfcVn,(INT32)30 << 10);	
		
	if (labs(lCalTemp.lData - g_lq10PfcVnDisp.lData) < VPFC_0V3)
	{
		lCalTemp.lData = _IQ10mpy(g_lq10PfcVnDisp.lData,IQ10_ADC_VPFC_FILTA) 
		                 + _IQ10mpy(lCalTemp.lData,IQ10_ADC_VPFC_FILTB);
	}
	
	//limit display pfc volt
	vUpDownLimit(&lCalTemp.lData,VPFC_510V,VPFC_60V);
	g_lq10PfcVnDisp.lData = lCalTemp.lData;
	
   
}
/*****************************************************************************
 *FUNCTION: vPfcOverVoltCal()  
 *PURPOSE:  Over pfc volt cal and adjust                                                    
 *INPUT:    void
 *global vars:                 
 *RETURN:       void
 *CALLS:  
 *CALLED BY:    vAdcTreatment()
 *Author:
 *Date: 
 ****************************************************************************/	
void vPfcOverVoltCal(void)
{
	ubitfloat	lCalTemp;

	// PFC OVP calculation
	s_ai32AdcDataPfcOVp[15] = IsrVars.u16PfcOVp;
	s_i32AdcSumPfcOVp += s_ai32AdcDataPfcOVp[15] 
	                 - s_ai32AdcDataPfcOVp[s_u16AdcPoint1];
	s_ai32AdcDataPfcOVp[s_u16AdcPoint1] = s_ai32AdcDataPfcOVp[15];
	   
   
	lCalTemp.lData = _IQ10mpy(s_i32AdcSumPfcOVp,IQ10_OVPFC_ADC_FACTOR);
		
		
	if (labs(lCalTemp.lData - g_lq10PfcOVpDisp.lData) < VPFC_0V3)
	{
		lCalTemp.lData = _IQ10mpy(g_lq10PfcOVpDisp.lData,IQ10_ADC_VPFC_FILTA) 
		                 + _IQ10mpy(lCalTemp.lData,IQ10_ADC_VPFC_FILTB);
	}
	

	g_lq10PfcOVpDisp.lData = lCalTemp.lData;

	// PFC OVn calculation
	s_ai32AdcDataPfcOVn[15] = IsrVars.u16PfcOVn;
	s_i32AdcSumPfcOVn += s_ai32AdcDataPfcOVn[15] 
	                 - s_ai32AdcDataPfcOVn[s_u16AdcPoint1];
	s_ai32AdcDataPfcOVn[s_u16AdcPoint1] = s_ai32AdcDataPfcOVn[15];
	   
   
	lCalTemp.lData = _IQ10mpy(s_i32AdcSumPfcOVn,IQ10_OVPFC_ADC_FACTOR);
	
		
	if (labs(lCalTemp.lData - g_lq10PfcOVnDisp.lData) < VPFC_0V3)
	{
		lCalTemp.lData = _IQ10mpy(g_lq10PfcOVnDisp.lData,IQ10_ADC_VPFC_FILTA) 
		                 + _IQ10mpy(lCalTemp.lData,IQ10_ADC_VPFC_FILTB);
	}
	
	g_lq10PfcOVnDisp.lData = lCalTemp.lData;
   
}

/*****************************************************************************
 *FUNCTION: vPIandVacSqrInvCal()  
 *PURPOSE:  change PI parameter and VacRmsSqrInv                                                     
 *INPUT:     void
 *global vars:   g_lq10VAB.lData; g_lq10Vbc.lData; g_lq10VCA.lData
 *              CputoClaVar._u32VacCRmsSqrInv: for current loop
 *				CputoClaVar._u32PfcCompenKc: for current loop             
 *output:        void  
 *CALLED BY:     vAdcTreatment()
 *Author:
 *Date:               
 ****************************************************************************/
void vPIandVacSqrInvCal(void)
{
	ubitfloat	lq10Temp;
	ubitfloat	lq10InvTemp;
    lq10Temp.lData = g_lq10VAB.lData + g_lq10VBC.lData + g_lq10VCA.lData;
	lq10Temp.lData = _IQ10mpy(lq10Temp.lData, IQ10_One_Third);
	
	g_u32ACDynamicuse = lq10Temp.lData;

	if(g_u32ACDynamicuse > VAC_LINE_462V)
	{
		CputoClaVar._u16PfcCurrSampOffseta = 2;
		CputoClaVar._u16PfcCurrSampOffsetb = 2;
		CputoClaVar._u16PfcCurrSampOffsetc = 2;
	}
	else if((g_u32ACDynamicuse > VAC_LINE_455V)&&(CputoClaVar._u16PfcCurrSampOffseta == 2))
	{
		CputoClaVar._u16PfcCurrSampOffseta = 2;
		CputoClaVar._u16PfcCurrSampOffsetb = 2;
		CputoClaVar._u16PfcCurrSampOffsetc = 2;
	}
	else
	{
		CputoClaVar._u16PfcCurrSampOffseta = 30;
		CputoClaVar._u16PfcCurrSampOffsetb = 30;
		CputoClaVar._u16PfcCurrSampOffsetc = 30;
	}

	CputoClaVar._u32PfcCompenKc = CputoClaVar._u16PfcCompenKc;

	//cal Vrms * Vrms
	if(g_u32ACDynamicuse > VAC_LINE_50V)
	{ 
		lq10InvTemp.lData = (_IQ10mpy(g_u32ACDynamicuse, g_u32ACDynamicuse) >> 10);
		IsrVars.u32VacRmsSqrInv = (INT32)VAC_RMS2_INV_CON / lq10InvTemp.lData;
//		vUpDownLimit(IsrVars.u32VacCRmsSqrInv,VAC_RMS2_INV_MAX,VAC_RMS2_INV_MIN);			
		if(IsrVars.u32VacRmsSqrInv > 10490)	
		{
			IsrVars.u32VacRmsSqrInv = 10490;
		}
		else if(IsrVars.u32VacRmsSqrInv < 3470)	
		{
			IsrVars.u32VacRmsSqrInv = 3470;
		}

		CputoClaVar._u32VacRmsSqrInv = IsrVars.u32VacRmsSqrInv;
	}

	else
	{
		IsrVars.u32VacRmsSqrInv = VAC_RMS2_INV_MAX;
		CputoClaVar._u32VacRmsSqrInv = IsrVars.u32VacRmsSqrInv;//VAC_RMS2_INV_220;
	}

}

/*****************************************************************************
 *FUNCTION: vVacCurrFilterCal()  
 *PURPOSE: input current filter, for input current adjust                                                     
 *INPUT:     void
 *global vars:   adValuePfcIa; adValuePfcIb; adValuePfcIc

 *output:        void  
 *CALLED BY:     vAdcTreatment()
 *Author:
 *Date:               
 ****************************************************************************/
void vVacCurrFilterCal(void)
{

	g_u32IaSum = g_u32IaSum + adValuePfcIa + adValuePfcIa - (IsrVars.u16PfcAdcAvgIa<<1);
	g_u32IbSum = g_u32IbSum + adValuePfcIb + adValuePfcIb - (IsrVars.u16PfcAdcAvgIb<<1);
	g_u32IcSum = g_u32IcSum + adValuePfcIc + adValuePfcIc - (IsrVars.u16PfcAdcAvgIc<<1);

	IsrVars.u16PfcAdcAvgIa = (g_u32IaSum>>3);
	IsrVars.u16PfcAdcAvgIb = (g_u32IbSum>>3);
	IsrVars.u16PfcAdcAvgIc = (g_u32IcSum>>3);

}

/*****************************************************************************
 *FUNCTION: vUpDownLimit()  
 *PURPOSE:  up/down limit                                                    
 *INPUT:    i32LimitData: Data to be limit
 * 	        i32LimitUp: up limit data
 *          i32LimitDown: down limit data     
 *global vars:   void             
 *RETURN:   i32LimitData: Data to be limit     
 *CALLS:
 *CALLED BY:     vAdcTreatment()
 *Author:
 *Date:                
 ****************************************************************************/
void vUpDownLimit(INT32 *i32LimitData, INT32 i32LimitUp, INT32 i32LimitDown)
{
	if ((*i32LimitData) >= i32LimitUp)
	{
		(*i32LimitData) = i32LimitUp;
	}
	else if ((*i32LimitData) <= i32LimitDown)
	{
		(*i32LimitData) = i32LimitDown;
	}
}
//===========================================================================
// No more.
//===========================================================================



