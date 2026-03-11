/*=============================================================================*

 *
 *  PRODUCT  : 
 *
 *  FILENAME :warnctrl.c
 *  PURPOSE  : warn judge and on/off control, panel led, fan control	      
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *   
 *	
 *============================================================================*/

#include "DSP280x_Device.h"		// DSP280x Headerfile Include File

/*******************************************************************************
*variables definition:these variables only can use in this file 														  
*******************************************************************************/

static UINT16 s_u16Dcdccurr_Refresh_Flag;//输出电流刷新标志位
static UINT16 s_u16LowTemp_FanMax_Flag;//低温突卸载风扇满转标志位

//static UINT16 s_u16DeepLimitCurrCont;//深度限流状态计数器
static UINT16 s_u16FanFullFlag;//1-normal fan speed, 2-fan full
static UINT16 g_u16FanDutyDelta;//快速调风扇时，根据环境温度计算的风扇调节量
//static UINT16 g_u16FanDuty;//风扇调速策略最终得到的风扇占空比，考虑了风扇基准调速策略和输入输出关系
static UINT16 s_u16FanDeltaVdc;//根据输出电压调节的风扇叠加量
static UINT16 s_u16DeepLmtCurrFlag;//深度限流标志位
static UINT16 s_u16DeepLmtCurrCnt;//深度限流计数器
static UINT16 s_u16FanDeltaVac;//根据输入电压调节的风扇叠加量
static UINT16 s_u16FanDeltaCpt;//根据输入输出调节风扇量的较大值
static UINT16 s_u16FanPfcDelta;//根据偏压量得到的风扇偏置量，最终要叠加在g_u16FanDuty上
static UINT16 s_u16FanPfcDeltaTmp;//根据偏压量得到的风扇偏置量临时值
static UINT16 s_u16FanPfcDelta;//根据偏压量得到的风扇偏置量，最终要叠加在g_u16FanDuty上
static UINT16 s_u16FanPfcDeltaOld;//根据偏压量得到的风扇偏置量旧值
///130515 sj
static ubitfloat s_iq10DcMosTempFana;
static ubitfloat s_iq10DcMosTempFanb;
/*******************************************************************************
*global variables definition:these variables can use in all of the files 														  
*******************************************************************************/
UINT16 g_u16DcMosTempFanDelta;
UINT16 g_u16MdlOpenBak;		// module on/off control flag
UINT16 g_u16SciFailTime;          //sci comm fail timer
//UINT16 g_u16abACUV;				//rectifier Vab volt under Volt
//UINT16 g_u16abACOV;				//rectifier Vab volt under Volt
//UINT16 g_u16abACLowVoltFlag;		//rectifier Vab volt low Volt
//UINT16 g_u16bcACUV;				//rectifier Vbc volt under Volt
//UINT16 g_u16bcACOV;				//rectifier Vbc volt under Volt
//UINT16 g_u16bcACLowVoltFlag;		//rectifier Vbc volt low Volt
//UINT16 g_u16caACUV;				//rectifier Vca volt under Volt
//UINT16 g_u16caACOV;				//rectifier Vca volt under Volt
//UINT16 g_u16caACLowVoltFlag;		//rectifier Vca volt low Volt
UINT16 g_u16PfcPVoltOV;			//rectifier Pfc positive volt Over Volt
UINT16 g_u16PfcOPVoltOV;			//rectifier oPfc positive volt Over Volt
UINT16 g_u16PfcNVoltOV;			//rectifier Pfc negtive volt Over Volt
UINT16 g_u16PfcONVoltOV;			//rectifier oPfc negtive volt Over Volt
UINT16 g_u16OPfcUnblanceFlag;	//rectifier pfc bus  o volt unbalance flag
UINT16 g_u16PfcUnblanceFlag;		//rectifier pfc bus volt unbalance flag
UINT16 g_u16PfcVoltFaultFlag;	//rectifier pfc bus volt abnormal flag
UINT16 g_u16CurrUnBal;	        //count for current unbalance
UINT16 g_u16DcOV;				//DC inform pfc dc ov
UINT16	g_u1660sTimer;			//count for AC over voltage 60S timing
UINT16 g_u16DcdcCurrRate;		//dc/dc current rate, distinguish from 336 to 240

UINT16 g_u16FanDutyNow;			//当前风扇转速
UINT16 g_u16FanDutySet;			//风扇设定转速
UINT16 g_u16FanDuty;			//风扇调速策略最终得到的风扇占空比，考虑了风扇基准调速策略和输入输出关系

UINT16 g_u16SciRecoverFlag;		//SCI initial count flag
UINT16 g_u16SciErrFirstFlag;	//SCI first error flag
UINT16 g_u16DcMosTemp;

UINT16 g_u16DelayFanCnt;
UINT16 g_u16DelayFanCnt1;
UINT16 g_u16DelayFanCnt2;
ubitfloat	g_lq2MdlCurrFan;	//output current for fan speed adjust only
ubitfloat	g_lq2MdlCurrMax;	//output max current
ubitfloat	g_lq2MdlCurr;		//output current
ubitfloat	g_lq10MdlVoltFan;	//output voltage for fan speed adjust only
ubitfloat	g_lq10MdlVolt;		//output voltage

//ubitfloat		g_lq10PFCSetVoltTrue;      // actual dcvolt set by SCU+




ubitfloat 	g_lq10_VPFC_LowLmt;
ubitfloat 	g_lq10TempPfcLmt;
ubitfloat 	g_lq10_VPFC_DnPrtLmt;
ubitfloat	g_lq10FanVoltErrOld;
ubitfloat	g_lq10FanPwm1;
ubitfloat	g_lq10FanPwm2;
//ubitfloat	g_lq10FanPwmKp;
//ubitfloat	g_lq10FanPwmKi;
ubitfloat	g_lq10MdlVolt;
ubitfloat	g_lq10_PfcOVP_OffsetHyst;
ubitfloat	g_lq10_PfcOVP_Offset;
ubitfloat	g_lq10TempCtrl;
ubitfloat	g_lq10TempAmbiDisp;

/*******************************************************************************
*functions declare: these functions only can use in this file                                    
*******************************************************************************/
//fan fault check
static	void  vFanFaultCheck(void);	

//Pfc fault check
static	void  vNegtivePfcFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack);
static	void  vPositivePfcFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack);
static	void  vPfcUbalanceFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack);

//Vac fault check
static	void  vAcABFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack);
static	void  vAcBCFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack);
static	void  vAcCAFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack);

static void vAcABLimitCheck();
static void vAcBCLimitCheck();
static void vAcCALimitCheck();
static	void vAcLimitDeal(void);
FlagCtrl1 BitFlag;
FlagCtrl2 BitFlag2;







//pfc board temperature check
static	void  vPfcTempCheck(UINT16 u16Filter);	


//sci fail check
static	void  vSciFailChk(void);	

//pfc fail inform dc
//static	void  vPfcOnFaultCheck(void);			

//AC UV or OV or CUT or LACK check
static	void  vAcFaultCheck(void);  

//Pfc bus volt abnormal check
static	void  vPFCFaultCheck(void);     

//output current display on panel  
//static	void  vCurrentLedCtrl(void);//zzc

//pfc on/off control
static	void  vOnOffCtrl(void);					

//fan speed control
static	void  vFanCtrl(void);					

//fan call
static	void  vFanCal(void);

//panel led control
static	void  vLedCtrl(void);

//permit ac volt over handle 
static	void  vPermitOverAcHandle(void);

//module rate judge, to define the PFC voltage low limit and PFC
static	void  vMdlRateJudge(void);

static	void  vFanCtrlFast(void);
static	void  vFanCtrlNormal(void);
static	void  vFanCtrlDelta(void);

//over level chk
UINT16	uiOverLevelChk(INT32 lCompareData, INT32 lHighLever, UINT16 u16Filter,
                       UINT16 *pCounter);

//under level chk
UINT16	uiUnderLevelChk(INT32 lCompareData, INT32 lLowLever, UINT16 u16Filter,
                        UINT16 *pCounter);

/*******************************************************************************
 *Function name: vWarnCtrl()  
 *Description :  IO port state sample, filter, warning judge and treatment                                                    
 *input:         void                                 
 *global vars:   g_u16RunFlag.bit.WARN: run flag, 10ms once               
 *output:        void 
 *CALLED BY:     main()
 ******************************************************************************/

void  vWarnCtrl(void)
{

	if (g_u16RunFlag.bit.WARN)
	{
		//clear count flag for next time
		g_u16RunFlag.bit.WARN = 0; //10ms   
		
		
		//fan fault check
		vFanFaultCheck();//for gz for start
        
		//module rate judge, to define the PFC voltage low limit and PFC		
		vMdlRateJudge();
						
		//pfc  temperature protect  check
		vPfcTempCheck(TIME_IO_70MS);

		
		//Sci fault check
		vSciFailChk();		
		
		//Vac fault check
		vAcABFaultCheck(TIME_IO_70MS,TIME_IO_70MS);

		vAcBCFaultCheck(TIME_IO_70MS,TIME_IO_70MS);

		vAcCAFaultCheck(TIME_IO_70MS,TIME_IO_70MS);	
		
		//Vpfc Fault Check
		vPositivePfcFaultCheck(TIME_IO_70MS,TIME_IO_70MS);	
		vNegtivePfcFaultCheck(TIME_IO_70MS,TIME_IO_70MS);
    	vPfcUbalanceFaultCheck(TIME_IO_70MS,TIME_IO_70MS);

		// ac limit,  20170307
		vAcABLimitCheck();
		vAcBCLimitCheck();
		vAcCALimitCheck();
		vAcLimitDeal();
		
		//pfc fail inform dc
//		vPfcOnFaultCheck();
	
		//AC UV or OV or CUT or LACK check
		vAcFaultCheck();//for gz for start

		//Pfc bus volt abnormal check
		vPFCFaultCheck();

		//pfc on/off control		
		vOnOffCtrl();	
		
		// FAN speed control
		//vFanCtrl();				

		//fan call
		vFanCal();

		//Led control
		vLedCtrl();

		//permit ac volt over handle 
        vPermitOverAcHandle();
	
	}
}

/*******************************************************************************
 *Function name: vFanFaultCheck()  
 *Description :  fan fault judge                                                    
 *input:         void                                  
 *global vars:   liFan1Fail, liFan2Fail              
 *output:        void 
 *CALLED BY:     void vWarnCtrl(void)               
 ******************************************************************************/
static	void	vFanFaultCheck(void)
{
	static UINT16	s_u16FanFailTimer;
	static UINT16	s_u16FanFault;	

	if((g_u16MdlCtrl.bit.ACOFF==0)&&(g_u16MdlStatus.bit.ACOV==0)&&(g_u16MdlStatus.bit.ACUV==0))
	{
		g_u16DelayFanCnt=0;
		g_u16DelayFanCnt1=0;
		g_u16DelayFanCnt2=0;
		//FAN fault judge start
		s_u16FanFailTimer ++;
		//280ms once 		
		if(s_u16FanFailTimer % TIME_IO_1S == 0)	
		{
			//从软起第一步开始就判断风扇故障，防止因风扇故障起机再关机，
			//但这样的话关机状态风扇速度不能小于说明书最小工作电压。
			if((PfcFanFail == 1) && (g_u16ActionReady >= PFC_HWSOFT_START))
			{
				s_u16FanFault = (s_u16FanFault << 1) | FAN_ERR_ONCE;
			}
			else
			{
				s_u16FanFault = s_u16FanFault << 1;
			}
		}
	}
	else 
	{
		s_u16FanFailTimer= 0;
		s_u16FanFault = FAN_OK;
	}

	if((g_u16FanEnable != FAN_RUN_ENABLE)||g_u16MdlStatus.bit.ACOV||g_u16MdlStatus.bit.ACUV)
	{
		s_u16FanFailTimer=0;
		s_u16FanFault =FAN_OK;
	}
	// fan fault judge mask when fan stop
/*	if(g_u16FanEnable == FAN_RUN_DISABLE)
	{
		s_u16FanFault = FAN_OK;	
	}
*/
	//fan fault filter
	if((s_u16FanFault & FAN_FAULT) == FAN_FAULT)			//280m*10	
	{	
		g_u16MdlStatus.bit.FANFAIL = 1;	
	}
	else if (s_u16FanFault == FAN_OK)		//280m*10
	{	
		g_u16MdlStatus.bit.FANFAIL = 0;	
	}  	

	//FAN fault judge end
}

/******************************************************************************
 *Function name: vMdlRateJudge()  
 *Description :  module rate judge, to define the PFC voltage low limit and PFC
 *               temp protect point by the rate.                                                    
 *input:         g_u16DcdcCurrRate                                  
 *global vars:   g_lq10TempPfcLmt: Pfc temperature protect point
 *               g_lq10_VPFC_LowLmt: Pfc voltage low limit point
 *				 g_lq10_VPFC_DnPrtLmt:Pfc voltage low protect point		        
 *output:        void
 *CALLED BY:     vWarnCtrl()                
 *******************************************************************************/
static	void  vMdlRateJudge(void)
{
//add for 336/240 type judge
		if((g_u16DcdcCurrRate >= (R336_CurrRate - 1))&&(g_u16DcdcCurrRate <= (R336_CurrRate + 1)))
		{
			g_lq10TempPfcLmt.lData = R336_PFC_TempProtect;
			g_lq10_VPFC_LowLmt.lData = VPFC_290V;
//			uiPFCLowLmtAD = 3277;
			g_lq10_VPFC_DnPrtLmt.lData = VPFC_260V;
		}
		else if((g_u16DcdcCurrRate >= (R240_CurrRate - 1))&&(g_u16DcdcCurrRate <= (R240_CurrRate + 1)))
		{
			g_lq10TempPfcLmt.lData = R240_PFC_TempProtect;
			g_lq10_VPFC_LowLmt.lData = VPFC_290V;
//			uiPFCLowLmtAD = 2970;
			g_lq10_VPFC_DnPrtLmt.lData = VPFC_260V;
		
		}
		else
		{
			g_lq10TempPfcLmt.lData = R336_PFC_TempProtect;	
			g_lq10_VPFC_LowLmt.lData = VPFC_290V;
//			uiPFCLowLmtAD = 3277;
			g_lq10_VPFC_DnPrtLmt.lData = VPFC_260V;
	
		}
}


/******************************************************************************
 *Function name: vPfcTempCheck()  
 *Description :  pfc temperature check                                                    
 *input:         u16Filter:chk times                                  
 *global vars:   g_lq10TempPfc: Pfc temperature 
 *               g_u16MdlStatus: module status 
 *               g_u16MdlStatus.bit.PFCOT: Pfc temperature over flag              
 *output:        void
 *CALLED BY:     vWarnCtrl()                
 *******************************************************************************/
static	void  vPfcTempCheck(UINT16 u16Filter)
{
	static UINT16 s_u16PfcTempChkCnt;

    if(g_u16MdlStatus.bit.PFCOT == 0)
    {
        //if(g_lq10TempPfc.lData > TEMP_85C,for 60ms),set over temp flag 2828
        if(uiOverLevelChk(g_lq10TempPfc.lData, g_lq10TempPfcLmt.lData, u16Filter, &s_u16PfcTempChkCnt))
        {
            g_u16MdlStatus.bit.PFCOT = 1;
        }
    }
    else
    {
        //if(g_lq10TempPfc.lData < TEMP_75C),clr over temp flag  1800
        if(uiUnderLevelChk(g_lq10TempPfc.lData,TEMP_PFC_HBACK,u16Filter, &s_u16PfcTempChkCnt))
        {
            g_u16MdlStatus.bit.PFCOT = 0;
        }
    }
}

/*******************************************************************************
 *Function name: vPositivePfcFaultCheck()  
 *Description :  Pfc over voltage and under voltage check                                                    
 *input:         u16Filter: chk times                                 
 *global vars:   g_u16MdlStatus:  module status 
 *               g_u16MdlStatus.bit.PFCOV: Pfc over voltage flag 
 *				 g_u16MdlStatus.bit.PFCUV: Pfc under voltage flag
 *                            
 *output:        void
 *CALLED BY:     void vWarnCtrl(void)               
 ******************************************************************************/
static	void  vPositivePfcFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack)
{
	static UINT16 s_u16PfcPOVChkCnt,s_u16PfcOPOVChkCnt;
	static UINT16 s_u16PfcPUVChkCnt;
   
    if(g_u16PfcPVoltOV == 0)//positive pfc volt >PFC REF +30V for 70ms
    {   
        if(uiOverLevelChk(g_lq10PfcVpDisp.lData, VPFC_440V, u16FilterLoss,  &s_u16PfcPOVChkCnt))
        {
            g_u16PfcPVoltOV = 1;
			
        }
    }
    else//positive pfc volt <PFC REF +20V for 70ms
    {
    
        if(uiUnderLevelChk(g_lq10PfcVpDisp.lData,VPFC_410V, u16FilterBack, &s_u16PfcPOVChkCnt))
        {
            g_u16PfcPVoltOV = 0;
        }
    }
	//Pfc VP over voltage judge end

	//pfc OVP  over voltage judge start
	if(g_u16PfcOPVoltOV == 0)//o positive pfc volt >PFC REF +30V for 70ms
    {
    
        if(uiOverLevelChk(g_lq10PfcOVpDisp.lData, VPFC_450V, u16FilterLoss, &s_u16PfcOPOVChkCnt))
        {
            g_u16PfcOPVoltOV = 1;//for test the AD port
        }
    }
    
    else//o positive pfc volt <PFC REF +20V for 70ms
    {
    
        if(uiUnderLevelChk(g_lq10PfcOVpDisp.lData,VPFC_440V, u16FilterBack, &s_u16PfcOPOVChkCnt))
        {
            g_u16PfcOPVoltOV = 0;
        }
    }
	//pfc OVP over voltage judge end
	
	//pfc positive over voltage judge start
	if ((g_u16PfcPVoltOV == 1)||(g_u16PfcOPVoltOV == 1))
	{
		
		g_u16MdlStatus.bit.PFCPOV = 1;
		g_u16MdlStatus.bit.PFCPUV = 0;
	}
	else
	{
		g_u16MdlStatus.bit.PFCPOV = 0;
	}
	//pfc  positive over voltage judge end
	
	//pfc VP under voltage judge start
	
	
	if((g_u16ActionReady >= NORMAL_RUN_STATE) //5
//		&& (IsrVars.u16AcCurrLimitFlag == 0)
		&& (g_u16MdlStatus.bit.OFFSTAT == 1))
 	{
		if(g_u16MdlStatus.bit.PFCPUV == 0)
		{
			if(uiUnderLevelChk(g_lq10PfcVpDisp.lData, g_lq10_VPFC_DnPrtLmt.lData, 
								u16FilterLoss, &s_u16PfcPUVChkCnt))
			{
        		g_u16MdlStatus.bit.PFCPUV = 1;
				//PFC under voltage  mask PFC over voltage
				g_u16MdlStatus.bit.PFCPOV = 0;
			
			}
		}
		else
		{
 	    	if(uiOverLevelChk(g_lq10PfcVpDisp.lData, (g_lq10_VPFC_DnPrtLmt.lData + VPFC_30V),
 	    						u16FilterBack, &s_u16PfcPUVChkCnt))
			{
				g_u16MdlStatus.bit.PFCPUV = 0;
				
       		} 
       	}     
	}
    else
	{
		g_u16MdlStatus.bit.PFCPUV = 0;
		
	}
	//pfc VP under voltage judge end
}

/*******************************************************************************
 *Function name: vNegtivePfcFaultCheck()  
 *Description :  Pfc over voltage and under voltage check                                                    
 *input:         u16Filter: chk times                                 
 *global vars:   g_u16MdlStatus:  module status 
 *               g_u16MdlStatus.bit.PFCOV: Pfc over voltage flag 
 *				 g_u16MdlStatus.bit.PFCUV: Pfc under voltage flag
 *                             
 *output:        void
 *CALLED BY:     void vWarnCtrl(void)               
 ******************************************************************************/
static	void  vNegtivePfcFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack)
{
	static UINT16 s_u16PfcNOVChkCnt,s_u16PfcONOVChkCnt;
	static UINT16 s_u16PfcNUVChkCnt;

    if(g_u16PfcNVoltOV == 0)
    {
    
        if(uiOverLevelChk(g_lq10PfcVnDisp.lData, VPFC_440V,
         					u16FilterLoss, &s_u16PfcNOVChkCnt))
        {
            g_u16PfcNVoltOV = 1;
			
        }
    }
    
    else
    {
    
        if(uiUnderLevelChk(g_lq10PfcVnDisp.lData,VPFC_410V,
        					u16FilterBack, &s_u16PfcNOVChkCnt))
        {
            g_u16PfcNVoltOV = 0;
        }
    }
	//Pfc VN over voltage judge end

	//pfc OVN  over voltage judge start

	if(g_u16PfcONVoltOV == 0)
    {
    
        if(uiOverLevelChk(g_lq10PfcOVnDisp.lData, VPFC_450V,
        				u16FilterLoss, &s_u16PfcONOVChkCnt))
        {
            g_u16PfcONVoltOV = 1;
        }
    }
    
    else
    {
    
        if(uiUnderLevelChk(g_lq10PfcOVnDisp.lData,VPFC_440V,
        				u16FilterBack, &s_u16PfcONOVChkCnt))
        {
            g_u16PfcONVoltOV = 0;
        }
    }
	//pfc OVN over voltage judge end
	
	//pfc negtive over voltage judge start
	
	
	if ((g_u16PfcNVoltOV == 1)||(g_u16PfcONVoltOV == 1))
	{
		
		g_u16MdlStatus.bit.PFCNOV = 1;
		g_u16MdlStatus.bit.PFCNUV = 0;
	}
	else
	{
		g_u16MdlStatus.bit.PFCNOV = 0;
	}
	//pfc  negtive over voltage judge end
	
	//pfc VN under voltage judge start


	if((g_u16ActionReady >= NORMAL_RUN_STATE) 
//  		&& (IsrVars.u16AcCurrLimitFlag == 0)
		&& (g_u16MdlStatus.bit.OFFSTAT == 1))
 	{
		if(g_u16MdlStatus.bit.PFCNUV == 0)//Pfc volt <350 for 70ms
		{
			if(uiUnderLevelChk(g_lq10PfcVnDisp.lData,  g_lq10_VPFC_DnPrtLmt.lData,
			 					u16FilterLoss, &s_u16PfcNUVChkCnt))
			{
        		g_u16MdlStatus.bit.PFCNUV = 1;
				//PFC under voltage  mask PFC over voltage
				g_u16MdlStatus.bit.PFCNOV = 0;
			
			}
		}
		else//Pfc volt >365 for 70ms
		{
 	    	if(uiOverLevelChk(g_lq10PfcVnDisp.lData, (g_lq10_VPFC_DnPrtLmt.lData + VPFC_30V),
 	    	 				u16FilterBack, &s_u16PfcNUVChkCnt))
			{
				g_u16MdlStatus.bit.PFCNUV = 0;
				
       		} 
       	}     
	}
    else
	{
		g_u16MdlStatus.bit.PFCNUV = 0;
		
	}
	//pfc VN under voltage judge end
}
/*******************************************************************************
 *Function name: vPfcUbalanceFaultCheck()  
 *Description :  Pfc vp voltage and vn voltage Ubalance check                                                    
 *input:         u16Filter: chk times                                 
 *global vars:   g_u16MdlStatus:  module status 
 *               g_u16MdlStatus.bit.PFCUNBALANCE: Pfc bus voltage unbalance flag 
 *				             
 *output:        void
 *CALLED BY:     void vWarnCtrl(void)               
 ******************************************************************************/
static	void  vPfcUbalanceFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack)
{
	static UINT16 s_u16PfcUblanceChkCnt;
	ubitfloat	lq10Temp1;

	//Pfc  unblance voltage judge start
	// PFC输出电压不平衡
	lq10Temp1.lData = labs(g_lq10PfcVpDisp.lData - g_lq10PfcVnDisp.lData);

	if((g_lq10MdlVolt.lData <= VDC_336V) 
		&& (g_u16MdlCtrl.bit.DCON == 1) 
		&& (g_lq10_PfcOVP_OffsetHyst.lData == VPFC_40V))
	{
		g_lq10_PfcOVP_Offset.lData = VPFC_100V;
		g_lq10_PfcOVP_OffsetHyst.lData = VPFC_50V;
	}
	else if((g_lq10MdlVolt.lData <= VDC_350V) 
		&& (g_u16MdlCtrl.bit.DCON == 1) 
		&& (g_lq10_PfcOVP_OffsetHyst.lData == VPFC_50V))
	{
		g_lq10_PfcOVP_Offset.lData = VPFC_100V;
		g_lq10_PfcOVP_OffsetHyst.lData = VPFC_50V;	
	}
	else
	{
		g_lq10_PfcOVP_Offset.lData = VPFC_80V;
		g_lq10_PfcOVP_OffsetHyst.lData = VPFC_40V;
	}

	if(g_lq10_PfcOVP_OffsetHyst.lData == VPFC_50V)
	{
		s_u16FanPfcDeltaTmp = (UINT16)(4*(lq10Temp1.lData>>10));
		if(s_u16FanPfcDeltaTmp > s_u16FanPfcDeltaOld)
		{
			s_u16FanPfcDeltaOld = s_u16FanPfcDeltaTmp;
		}
		else if(s_u16FanPfcDeltaTmp < (s_u16FanPfcDeltaOld - 4))
		{
			s_u16FanPfcDeltaOld = s_u16FanPfcDeltaTmp;
		}

		s_u16FanPfcDelta = s_u16FanPfcDeltaOld;

		if(s_u16FanPfcDeltaOld <= 5)
		{
			s_u16FanPfcDeltaOld = 5;
		}
	}
	else
	{
		s_u16FanPfcDeltaOld = 0;
		s_u16FanPfcDeltaTmp = 0;
		s_u16FanPfcDelta = 0;
	}
	
    if(g_u16MdlStatus.bit.PFCUNBALANCE == 0)//unbalance volt >50 for 70ms
    {
    
        if(uiOverLevelChk(lq10Temp1.lData, g_lq10_PfcOVP_Offset.lData, u16FilterLoss, &s_u16PfcUblanceChkCnt))
        {
            if(g_u16ActionReady >= NORMAL_RUN_STATE)
            {
            	g_u16MdlStatus.bit.PFCUNBALANCE = 1;
			}
        }
    }
    
    else//unbalance volt <30 for 70ms
    {
    
        if(uiUnderLevelChk(lq10Temp1.lData,g_lq10_PfcOVP_OffsetHyst.lData, u16FilterBack, &s_u16PfcUblanceChkCnt))
        {
            g_u16MdlStatus.bit.PFCUNBALANCE = 0;
        }
    }
	//Pfc  unblance voltage judge end

    
}

/*******************************************************************************
 *Function name: vAcABFaultCheck()  
 *Description :  Vac over voltage and under voltage check                                                    
 *input:         u16Filter: chk times                                  
 *global vars:   g_lq10VAB.lData: input voltage Vab
 *                BitFlag.bit.ABUV: Vab under voltage flag
 * 				 BitFlag.bit.ABUV:  Vab over voltage flag               
 *output:        void
 *CALLED BY:     void vWarnCtrl(void)               
 ******************************************************************************/
static void vAcABFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack)
{
	static UINT16 s_u16AcabUnChkCnt, s_u16AcabOVChkCnt;
	static UINT16 s_u16AcabNoChkCnt;
	
	//Vac over voltage judge start
	if(BitFlag.bit.ABOV == 0)//over 535V for 70ms
	{
		if(uiOverLevelChk(g_lq10VAB.lData, VAC_HLOSS, u16FilterLoss, &s_u16AcabOVChkCnt))
		{
			BitFlag.bit.ABOV = 1;

			//Vac over voltage  mask Vac under voltage
			BitFlag.bit.ABUV = 0;
		} 
	}
	else//under 520V for 70ms
	{
		if(uiUnderLevelChk(g_lq10VAB.lData, VAC_HBACK, u16FilterBack, &s_u16AcabOVChkCnt))
		{
			BitFlag.bit.ABOV = 0;
   	 	}
    } 
	//Vac ab over voltage judge end

	//Vac ab under voltage judge start
	if(g_u16ActionReady >= PFC_SWSOFT_START_INIT)//2
 	{
		if(BitFlag.bit.ABUV == 0)//under 255V for 70ms
		{
			if(uiUnderLevelChk(g_lq10VAB.lData, VAC_LLOSS, u16FilterLoss, &s_u16AcabUnChkCnt))
			{
        		BitFlag.bit.ABUV = 1;
				//Vac under voltage  mask Vac over voltage
				BitFlag.bit.ABOV = 0;
				
				if(g_lq10VAB.lData <= VAC_80V)
				{
					BitFlag.bit.ABLOW = 1;
				}
			}
		}
		else//over 275V for 70ms
		{
 	    	if(uiOverLevelChk(g_lq10VAB.lData, VAC_LBACK, u16FilterBack, &s_u16AcabUnChkCnt))
			{
				BitFlag.bit.ABUV = 0;
				BitFlag.bit.ABLOW = 0;
       		} 
       	}     
	}
    else
	{
		BitFlag.bit.ABUV = 0;
		BitFlag.bit.ABLOW = 0;
	}
		
	//Vac under  voltage judge end

	//mask Vac over voltage and pfc over voltage 
	//if setting permit on when ac over volt
	if((IsrVars.u16PermitOverAc == PERMIT_ACOVER) && (g_u1660sTimer < TIME_IO_60S))
	{
		BitFlag.bit.ABOV = 0;
		//g_u16MdlStatus.bit.PFCOV = 0;
	}

	// AC under voltage, mask PFC under voltage
	/*if( g_u16MdlStatus.bit.ACUV)
	{
		g_u16MdlStatus.bit.PFCUV = 0;
	}*/

	//-----------------------------------------------------------------------------------------------
	// 掉电判断20170307	
	if(g_u16ActionReady >= PFC_SWSOFT_START_INIT)//2
 	{
		if(BitFlag2.bit.ABNO == 0)//under 100V for 70ms
		{
			if(uiUnderLevelChk(g_lq10VAB.lData, VAC_NO, u16FilterLoss, &s_u16AcabNoChkCnt))
			{
        		BitFlag2.bit.ABNO = 1;
			}
		}
		else//over 150V for 70ms
		{
 	    	if(uiOverLevelChk(g_lq10VAB.lData, VAC_HAVE, u16FilterBack, &s_u16AcabNoChkCnt))
			{
				BitFlag2.bit.ABNO = 0;
       		} 
       	}     
	}
    else
	{
		BitFlag2.bit.ABNO = 0;
	}
//-----------------------------------------------------------------------------------------------
}

/*******************************************************************************
 *Function name: vAcBCFaultCheck()  
 *Description :  Vac over voltage and under voltage check                                                    
 *input:         u16Filter: chk times                                  
 *global vars:   g_lq10VBC.lData: input voltage Vbc
 *                BitFlag.bit.BCUV: Vbc under voltage flag
 * 				 BitFlag.bit.BCUV:  Vbc over voltage flag               
 *output:        void
 *CALLED BY:     void vWarnCtrl(void)               
 ******************************************************************************/
static	void  vAcBCFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack)
{
	static UINT16 s_u16AcbcUnChkCnt, s_u16AcbcOVChkCnt;
	static UINT16 s_u16AcbcNoChkCnt;
	
	//Vac over voltage judge start
	if(BitFlag.bit.BCOV == 0)
	{
		if(uiOverLevelChk(g_lq10VBC.lData, VAC_HLOSS, u16FilterLoss, 
					  	  &s_u16AcbcOVChkCnt))
		{
			BitFlag.bit.BCOV = 1;

			//Vac over voltage  mask Vac under voltage
			BitFlag.bit.BCUV = 0;
		} 
	}
	else
	{
		if(uiUnderLevelChk(g_lq10VBC.lData, VAC_HBACK, u16FilterBack, 
						   &s_u16AcbcOVChkCnt))
		{
			BitFlag.bit.BCOV = 0;
   	 	}
    } 
	//Vac bc over voltage judge end

	//Vac bc under voltage judge start
	if(g_u16ActionReady >= PFC_SWSOFT_START_INIT)
 	{
		if(BitFlag.bit.BCUV == 0)
		{
			if(uiUnderLevelChk(g_lq10VBC.lData, VAC_LLOSS, u16FilterLoss, 
		                       &s_u16AcbcUnChkCnt))
			{
        		BitFlag.bit.BCUV = 1;
				//Vac under voltage  mask Vac over voltage
				BitFlag.bit.BCOV = 0;
				
				if(g_lq10VBC.lData <= VAC_80V)
				{
					BitFlag.bit.BCLOW = 1;
				}
			}
		}
		else
		{
 	    	if(uiOverLevelChk(g_lq10VBC.lData, VAC_LBACK, u16FilterBack,
 						       &s_u16AcbcUnChkCnt))
			{
				BitFlag.bit.BCUV = 0;
				BitFlag.bit.BCLOW = 0;
       		} 
       	}     
	}
    else
	{
		BitFlag.bit.BCUV = 0;
		BitFlag.bit.BCLOW = 0;
	}
		
	//Vac under  voltage judge end

	

	//mask Vac over voltage and pfc over voltage 
	//if setting permit on when ac over volt
	if ((IsrVars.u16PermitOverAc == PERMIT_ACOVER)
		&& (g_u1660sTimer < TIME_IO_60S))
	{
		BitFlag.bit.BCOV = 0;
		//g_u16MdlStatus.bit.PFCOV = 0;
	}

	// AC under voltage, mask PFC under voltage
	/*if( g_u16MdlStatus.bit.ACUV)
	{
		g_u16MdlStatus.bit.PFCUV = 0;
	}*/

	//-----------------------------------------------------------------------------------------------
	// 掉电判断20170307	
	if(g_u16ActionReady >= PFC_SWSOFT_START_INIT)//2
 	{
		if(BitFlag2.bit.BCNO == 0)//under 100V for 70ms
		{
			if(uiUnderLevelChk(g_lq10VBC.lData, VAC_NO, u16FilterLoss, &s_u16AcbcNoChkCnt))
			{
        		BitFlag2.bit.BCNO = 1;
			}
		}
		else//over 150V for 70ms
		{
 	    	if(uiOverLevelChk(g_lq10VBC.lData, VAC_HAVE, u16FilterBack, &s_u16AcbcNoChkCnt))
			{
				BitFlag2.bit.BCNO = 0;
       		} 
       	}     
	}
    else
	{
		BitFlag2.bit.BCNO = 0;
	}
//-----------------------------------------------------------------------------------------------

}
/*******************************************************************************
 *Function name: vAcCAFaultCheck()  
 *Description :  Vac over voltage and under voltage check                                                    
 *input:         u16Filter: chk times                                  
 *global vars:   g_lq10VCA.lData: input voltage Vbc
 *                BitFlag.bit.CAUV: Vbc under voltage flag
 * 				 BitFlag.bit.CAUV:  Vbc over voltage flag               
 *output:        void
 *CALLED BY:     void vWarnCtrl(void)               
 ******************************************************************************/
static	void  vAcCAFaultCheck(UINT16 u16FilterLoss,UINT16 u16FilterBack)
{
	static UINT16 s_u16AccaUnChkCnt, s_u16AccaOVChkCnt;
	static UINT16 s_u16AccaNoChkCnt;
	
	//Vac over voltage judge start
	if(BitFlag.bit.CAOV == 0)
	{
		if(uiOverLevelChk(g_lq10VCA.lData, VAC_HLOSS, u16FilterLoss, 
					  	  &s_u16AccaOVChkCnt))
		{
			BitFlag.bit.CAOV = 1;

			//Vac over voltage  mask Vac under voltage
			BitFlag.bit.CAUV = 0;
		} 
	}
	else
	{
		if(uiUnderLevelChk(g_lq10VCA.lData, VAC_HBACK, u16FilterBack, 
						   &s_u16AccaOVChkCnt))
		{
			BitFlag.bit.CAOV = 0;
   	 	}
    } 
	//Vac ca over voltage judge end

	//Vac ca under voltage judge start
	if(g_u16ActionReady >= PFC_SWSOFT_START_INIT)
 	{
		if(BitFlag.bit.CAUV == 0)
		{
			if(uiUnderLevelChk(g_lq10VCA.lData, VAC_LLOSS, u16FilterLoss, 
		                       &s_u16AccaUnChkCnt))
			{
        		BitFlag.bit.CAUV = 1;
				//Vac under voltage  mask Vac over voltage
				BitFlag.bit.CAOV = 0;
				
				if(g_lq10VCA.lData <= VAC_80V)
				{
					BitFlag.bit.CALOW = 1;
				}
			}
		}
		else
		{
 	    	if(uiOverLevelChk(g_lq10VCA.lData, VAC_LBACK, u16FilterBack,
 						       &s_u16AccaUnChkCnt))
			{
				BitFlag.bit.CAUV = 0;
				BitFlag.bit.CALOW = 0;
       		} 
       	}     
	}
    else
	{
		BitFlag.bit.CAUV = 0;
		BitFlag.bit.CALOW = 0;
	}
		
	//Vac under  voltage judge end

	

	//mask Vac over voltage and pfc over voltage 
	//if setting permit on when ac over volt
	if ((IsrVars.u16PermitOverAc == PERMIT_ACOVER)
		&& (g_u1660sTimer < TIME_IO_60S))
	{
		BitFlag.bit.CAOV = 0;
		//g_u16MdlStatus.bit.PFCOV = 0;
	}

	// AC under voltage, mask PFC under voltage
	/*if( g_u16MdlStatus.bit.ACUV)
	{
		g_u16MdlStatus.bit.PFCUV = 0;
	}*/

	//-----------------------------------------------------------------------------------------------
	// 掉电判断20170307	
	if(g_u16ActionReady >= PFC_SWSOFT_START_INIT)//2
 	{
		if(BitFlag2.bit.CANO == 0)//under 100V for 70ms
		{
			if(uiUnderLevelChk(g_lq10VCA.lData, VAC_NO, u16FilterLoss, &s_u16AccaNoChkCnt))
			{
        		BitFlag2.bit.CANO = 1;
			}
		}
		else//over 150V for 70ms
		{
 	    	if(uiOverLevelChk(g_lq10VCA.lData, VAC_HAVE, u16FilterBack, &s_u16AccaNoChkCnt))
			{
				BitFlag2.bit.CANO = 0;
       		} 
       	}     
	}
    else
	{
		BitFlag2.bit.CANO = 0;
	}
//-----------------------------------------------------------------------------------------------

}

// 
static void vAcABLimitCheck()
{
	static UINT16 s_u16AcabUnChkCnt;
	
	if(g_u16ActionReady >= NORMAL_RUN_STATE)
	{
		if(0 == BitFlag.bit.ABLIMIT)
		{
			if(g_lq10VAB.lData < (((INT32)323) << 10)) // 相电压低于323
			{
				s_u16AcabUnChkCnt++;
			}
			else
			{
				s_u16AcabUnChkCnt = 0;
			}

			if(s_u16AcabUnChkCnt > TIME_IO_70MS) // 超过2s
			{
				BitFlag.bit.ABLIMIT = 1;
				s_u16AcabUnChkCnt = 0;
			}
		}
		else
		{
			if(g_lq10VAB.lData > (((INT32)343) << 10))
			{
				s_u16AcabUnChkCnt++;
			}
			else
			{
				s_u16AcabUnChkCnt = 0;
			}

			if(s_u16AcabUnChkCnt > TIME_IO_70MS)
			{
				BitFlag.bit.ABLIMIT = 0;
				s_u16AcabUnChkCnt = 0;
			}
		}
	}
	else
	{
		BitFlag.bit.ABLIMIT = 0;
	}

}

static void vAcBCLimitCheck()
{
	static UINT16 s_u16AcbcUnChkCnt;
	
	if(g_u16ActionReady >= NORMAL_RUN_STATE)
	{
		if(0 == BitFlag.bit.BCLIMIT)
		{
			if(g_lq10VBC.lData < (((INT32)323) << 10)) // 相电压低于323
			{
				s_u16AcbcUnChkCnt++;
			}
			else
			{
				s_u16AcbcUnChkCnt = 0;
			}

			if(s_u16AcbcUnChkCnt > TIME_IO_70MS) // 超过2s
			{
				BitFlag.bit.BCLIMIT = 1;
				s_u16AcbcUnChkCnt = 0;
			}
		}
		else
		{
			if(g_lq10VBC.lData > (((INT32)343) << 10))
			{
				s_u16AcbcUnChkCnt++;
			}
			else
			{
				s_u16AcbcUnChkCnt = 0;
			}

			if(s_u16AcbcUnChkCnt > TIME_IO_70MS)
			{
				BitFlag.bit.BCLIMIT = 0;
				s_u16AcbcUnChkCnt = 0;
			}
		}
	}
	else
	{
		BitFlag.bit.BCLIMIT = 0;
	}

}

static void vAcCALimitCheck()
{
	static UINT16 s_u16AccaUnChkCnt;
	
	if(g_u16ActionReady >= NORMAL_RUN_STATE)
	{
		if(0 == BitFlag.bit.CALIMIT)
		{
			if(g_lq10VCA.lData < (((INT32)323) << 10)) // 相电压低于323
			{
				s_u16AccaUnChkCnt++;
			}
			else
			{
				s_u16AccaUnChkCnt = 0;
			}

			if(s_u16AccaUnChkCnt > TIME_IO_70MS) // 超过2s
			{
				BitFlag.bit.CALIMIT = 1;
				s_u16AccaUnChkCnt = 0;
			}
		}
		else
		{
			if(g_lq10VCA.lData > (((INT32)343) << 10))
			{
				s_u16AccaUnChkCnt++;
			}
			else
			{
				s_u16AccaUnChkCnt = 0;
			}

			if(s_u16AccaUnChkCnt > TIME_IO_70MS)
			{
				BitFlag.bit.CALIMIT = 0;
				s_u16AccaUnChkCnt = 0;
			}
		}
	}
	else
	{
		BitFlag.bit.CALIMIT = 0;
	}

}




static	void vAcLimitDeal(void)
{
	if(g_u16MdlStatus.bit.ACUV || g_u16MdlStatus.bit.ACCUT)
	{
		g_u16MdlStatus.bit.CALIBRFAIL = 0;
	}
	else if(BitFlag.bit.ABLIMIT && BitFlag.bit.BCLIMIT && BitFlag.bit.CALIMIT)
	{
		g_u16MdlStatus.bit.CALIBRFAIL = 1;
	}
	else
	{
		g_u16MdlStatus.bit.CALIBRFAIL = 0;
	}
}




/******************************************************************************
 *Function name: vAcFaultCheck()  
 *Description :  judge AC OV or UV or CUT or LACK                                                     
 *input:         void                                 
 *global vars:   g_u16MdlStatus.bit.ACOV : AC OV
		        g_u16MdlStatus.bit.ACCUT : NO AC
		        g_u16MdlStatus.bit.ACUV : AC UV
		        g_u16MdlStatus.bit.ACLACK: One  ac line was lack
 *                              
 *output:        void   				 
 *CALLED BY:     vWarnCtrl(void)               
 ******************************************************************************/
static	void     vAcFaultCheck(void)
{
	//judge if AC OV , if AC CUT, if AC UV,  if AClack
	if ((BitFlag.bit.ABOV && (! BitFlag.bit.ABUV))
		 || (BitFlag.bit.BCOV && (! BitFlag.bit.BCUV))
		 || (BitFlag.bit.CAOV && (! BitFlag.bit.CAUV)))
	{
		g_u16MdlStatus.bit.ACOV = 1;
		g_u16MdlStatus.bit.ACCUT = 0;
		g_u16MdlStatus.bit.ACUV = 0;
		g_u16MdlStatus.bit.ACLACK = 0;
	}
	else if(((! BitFlag.bit.ABOV) && /*BitFlag.bit.ABUV*/BitFlag2.bit.ABNO)
		 && ((! BitFlag.bit.BCOV) && /*BitFlag.bit.BCUV*/BitFlag2.bit.BCNO)
		 && ((! BitFlag.bit.CAOV) && /*BitFlag.bit.CAUV*/BitFlag2.bit.CANO))
	{
		g_u16MdlStatus.bit.ACOV =  0;
		g_u16MdlStatus.bit.ACCUT = 1;
		g_u16MdlStatus.bit.ACUV = 0;
		g_u16MdlStatus.bit.ACLACK = 0;
	}
/*	else if((BitFlag.bit.ABLOW) || (BitFlag.bit.BCLOW)
		 || (BitFlag.bit.CALOW) || (g_lq10VacMaxA.lData < VAC_110V)
		 || (g_lq10VacMaxB.lData < VAC_110V) 
	     || (g_lq10VacMaxC.lData < VAC_110V))*/
	else if((IsrVars.u16PhaseloseFlagA) 
		|| (IsrVars.u16PhaseloseFlagB) 
		|| (IsrVars.u16PhaseloseFlagC))//need test
	{
		g_u16MdlStatus.bit.ACOV = 0;
		g_u16MdlStatus.bit.ACCUT = 0;
		g_u16MdlStatus.bit.ACUV = 0;
		g_u16MdlStatus.bit.ACLACK = 1;
	}
	else if((BitFlag.bit.ABUV + BitFlag.bit.BCUV + BitFlag.bit.CAUV) == 2)
	{
		g_u16MdlStatus.bit.ACOV = 0;
		g_u16MdlStatus.bit.ACCUT = 0;
		g_u16MdlStatus.bit.ACUV = 1;
		g_u16MdlStatus.bit.ACLACK = 0;
		

	}
	else if((BitFlag.bit.ABUV && (! BitFlag.bit.ABOV))
		 || (BitFlag.bit.BCUV && (! BitFlag.bit.BCOV))
		 || (BitFlag.bit.CAUV && (! BitFlag.bit.CAOV)))
	{
		
		g_u16MdlStatus.bit.ACOV = 0;
		g_u16MdlStatus.bit.ACCUT = 0;
		g_u16MdlStatus.bit.ACUV = 1;
		g_u16MdlStatus.bit.ACLACK = 0;
	}
	else
	{
		g_u16MdlStatus.bit.ACOV = 0;
		g_u16MdlStatus.bit.ACCUT = 0;
		g_u16MdlStatus.bit.ACUV = 0;
		g_u16MdlStatus.bit.ACLACK = 0;
	}

	if((!BitFlag2.bit.ABNO) && (!BitFlag2.bit.BCNO) && (!BitFlag2.bit.CANO))
	{
		g_u16MdlStatus.bit.ACCUT = 0;
	}

	if(g_u16MdlStatus.bit.ACOV == 1)
	{
		BitFlag.bit.NONOVP = 1;
	}
}
/******************************************************************************
 *Function name: vPFCFaultCheck()  
 *Description :  pfc bus volt abnormal                                                   
 *input:         void                                 
 *global vars:   g_u16PfcVoltFaultFlag 
 *                             
 *output:        void   				 
 *CALLED BY:     vWarnCtrl(void)               
 ******************************************************************************/
static void vPFCFaultCheck(void)
{
	//judge if PFC BUS VOLTAGE normal
	if (   g_u16MdlStatus.bit.PFCPOV || g_u16MdlStatus.bit.PFCPUV
		|| g_u16MdlStatus.bit.PFCNOV || g_u16MdlStatus.bit.PFCNUV
		|| g_u16MdlStatus.bit.PFCUNBALANCE)
	{
		g_u16PfcVoltFaultFlag = 1;
		g_u16MdlStatus.bit.PFCFAIL = 1;
	}
	else
	{
		g_u16PfcVoltFaultFlag = 0;
		g_u16MdlStatus.bit.PFCFAIL = 0;
	}
	
}


/******************************************************************************
 *Function name: vSciFailChk()  
 *Description :  Sci fail chk,communication interrupt if 2s do not receive any
 *               information from dc.                                                    
 *input:         void 
 *global vars:   g_u16MdlStatus: module status               
 *output:        void
 *CALLED BY:     vWarnCtrl()
 ******************************************************************************/
static void vSciFailChk(void)
{
	//comm with dc interrupt cnt add
	g_u16SciFailTime ++;
	
	//communication interrupt after 10s for non adjust state
	if(g_u16SciFailTime >= TIME_IO_10S) 
	{
		//set rectifier communication interrupt bit 
		g_u16MdlStatus.bit.SCIFAIL = 1;
		
		//
		g_u16SciRecoverFlag ++;

		//clr the timer count
		g_u16SciFailTime = TIME_IO_10S;	
		
		if(g_u16SciErrFirstFlag == 0)
		{
			g_u16SciErrFirstFlag = 1;
		}					
	}
	else
	{
		g_u16MdlStatus.bit.SCIFAIL = 0;
		g_u16SciRecoverFlag = 0;
		g_u16SciErrFirstFlag = 0;
	}

	if((g_u16SciRecoverFlag >= TIME_IO_10S)&&(g_u16SciFailTime == TIME_IO_10S)||(g_u16SciErrFirstFlag ==1))
	{
		///InitSci();
		InitSciPointer();///-change for CRC correct
		g_u16SciRecoverFlag = 0;
		g_u16SciErrFirstFlag = 2;

	}
}



/*******************************************************************************
 *Function name: vOnOffCtrl()  
 *Description :  on off control                                                    
 *input:         void                                 
 *global vars:   g_u16MdlStatus.bit.OFFSTAT: on/off flag               
 *output:        void   				 
 *CALLED BY:     void vWarnCtrl(void)               
 ******************************************************************************/
static void	vOnOffCtrl(void)	
{
	static UINT16 s_u16PfcReStartTimer,s_u16PfcOffTimer;

	if ((g_u16PfcVoltFaultFlag || g_u16MdlStatus.bit.FANFAIL
	    || g_u16MdlStatus.bit.ACOV || g_u16MdlStatus.bit.ACUV 
	    || g_u16MdlStatus.bit.ACCUT || g_u16MdlStatus.bit.ACLACK
	    || g_u16MdlStatus.bit.PFCOT || g_u16MdlStatus.bit.SCIFAIL
	    || g_u16MdlCtrl.bit.EStopFlag|| g_u16MdlCtrl.bit.ACOFF)
	    && (IsrVars.u16AcCurrTestFlag4 ==0))//073a
	{
		mPFCfailOn();//inform dc pfc has fail
		g_u16MdlStatus.bit.OFFSTAT = 0;//pfc will off
		g_u16MdlOpenBak = 1;//pfc will restart
		s_u16PfcReStartTimer = 0;
		IsrVars.u16PhaseLoseClearFlag = 0;
//		mPfcOff();
		if(g_u16MdlStatus.bit.PFCPOV || g_u16MdlStatus.bit.PFCNOV)
		{
			mPfcOff();	// pfc off
			
		}
		else
		{
			
			s_u16PfcOffTimer++;
			if((s_u16PfcOffTimer >= TIME_IO_560MS) || (g_u16MdlCtrl.bit.DCON == 0))
			{
				mPfcOff();	// pfc off
		
				s_u16PfcOffTimer = TIME_IO_560MS;
				
				//relay ctrl	
				if((g_u16MdlStatus.bit.PFCPOV || g_u16MdlStatus.bit.PFCNOV
					|| BitFlag.bit.ABOV || BitFlag.bit.BCOV || BitFlag.bit.CAOV) == 0)
				{
					mRelayAOpen();
					mRelayCOpen();	
				}
						
			}
		
		}
	}
	else if(g_u16MdlOpenBak)
	{
		s_u16PfcReStartTimer++;
		if(s_u16PfcReStartTimer >= TIME_IO_140MS)
		{
			g_u16ActionReady = POWON_STATE;
			g_u16MdlOpenBak = 0;
			s_u16PfcOffTimer = 0;
			
		}
		
	}

	if(IsrVars.u16AcCurrTestFlag4 ==1)//??
	{
		mPfcOn();
		g_u16PfcPwmPermit = IsrVars.u16AcCurrTestFlag5;
		CputoClaVar._u16PfcPwmPermit = g_u16PfcPwmPermit;
		IsrVars.u16PfcVoltRef = VPFC_All_750V;

	}

}

/******************************************************************************
 *Function name: vPermitOverAcHandle() 
 *Description :  permit ac volt over handle                                                     
 *input:         void                                 
 *global vars:   IsrVars._uiPermitOverAc: permit ac over flag               
 *output:        void  
 *CALLED BY:     vWarnCtrl()
 ******************************************************************************/
static	void	vPermitOverAcHandle(void)
{
	g_u1660sTimer ++;

	//AC over voltage,  force on for 60s,then recover AC over protect
	if ((g_u1660sTimer >= TIME_IO_60S) 
		&& (IsrVars.u16PermitOverAc == PERMIT_ACOVER))
	{
		g_u1660sTimer = TIME_IO_60S;

 		IsrVars.u16PermitOverAc = IsrVars.u16PermitOverAc | PERMIT_ACOVER_END;
	}
}



/******************************************************************************
 *Function name: vFanCal() 
 *Description :  call fan control                                                     
 *input:         void                                
 *global vars:                  
 *output:        void  
 *CALLED BY:     vWarnCtrl()
 ******************************************************************************/
static	void	vFanCal(void)
{
	static UINT16 s_u16FanCtrlFlag;//count for fan max action time 210ms
	static	UINT16 s_u16LowTemp_FanMax_Mark;

	g_lq10TempCtrl.lData = g_lq10TempAmbiDisp.lData - TEMP_50C;
	g_lq10TempDc.lData = g_lq10TempDcDisp.lData - TEMP_50C;

	//fan staus ctrl
	if(g_u16ActionReady >= PFC_SWSOFT_START)//3
	{
		if((g_lq10PfcVpDisp.lData > g_lq10_VPFC_DnPrtLmt.lData) 
			&& (g_lq10PfcVnDisp.lData > g_lq10_VPFC_DnPrtLmt.lData))
		{
		
			g_u16FanEnable = FAN_RUN_ENABLE;//0x0001
		
		}

		else if((g_lq10PfcVpDisp.lData < (g_lq10_VPFC_DnPrtLmt.lData - VPFC_30V)) 
			&& (g_lq10PfcVnDisp.lData < (g_lq10_VPFC_DnPrtLmt.lData - VPFC_30V))
			&& (g_u16FanEnable == FAN_RUN_ENABLE) && (g_u16MdlStatus.bit.FANFAIL == 0))
		{
			g_u16FanEnable = FAN_RUN_FAIL;			
		}

	}

	if(g_u16MdlCtrl.bit.EStopFlag)
	{
		g_u16FanEnable = FAN_RUN_FAIL;
		
	}

	if(s_u16FanCtrlFlag == TIME_IO_210MS)
	{
		/********************************************************
		为PFC动态而加：正常情况下，切载时保持风扇当前转速6s左右，
		使PFC不容易OVP。低温下由于电容容量减小，PFC容易切载过压
		故判断切载后令风扇满转约6s，使PFC不易出现OVP。
		********************************************************/
		if((g_lq2MdlCurrFan.lData > (g_lq2MdlCurrMax.lData + IQ2_DCCURR_15A))
		&&(g_lq2MdlCurrMax.lData < IQ2_DCCURR_2A)
		&&(s_u16Dcdccurr_Refresh_Flag == 0)
		&&(g_u16ActionReady >= PFC_SWSOFT_START))//3
		{
			s_u16Dcdccurr_Refresh_Flag = 1;
			if(g_lq10TempCtrl.lData < N_TEMP_5C)//ambient temp is smaller than -5 degree
			{
				s_u16LowTemp_FanMax_Flag = 1;//风扇满转
				s_u16LowTemp_FanMax_Mark = 1;
			}
			else if((g_lq10TempCtrl.lData < TEMP_0C)&&(s_u16LowTemp_FanMax_Mark == 1))//回差5度
			{
				s_u16LowTemp_FanMax_Flag = 1;
			}
			else
			{
				s_u16LowTemp_FanMax_Flag = 0;
				s_u16LowTemp_FanMax_Mark = 0;				
			}
		}

		if(s_u16Dcdccurr_Refresh_Flag > 0)
		{
			s_u16Dcdccurr_Refresh_Flag ++;
		}
		if(s_u16Dcdccurr_Refresh_Flag == TIME_Fan_6S3)
		{
			s_u16Dcdccurr_Refresh_Flag = 0;
		}

		if(s_u16Dcdccurr_Refresh_Flag == 0)
		{
			g_lq2MdlCurrFan.lData = g_lq2MdlCurr.lData;
			g_lq10MdlVoltFan.lData = g_lq10MdlVolt.lData;
			s_u16LowTemp_FanMax_Flag = 0;
			vUpDownLimit(&g_lq10MdlVoltFan.lData, VDC_500V,VDC_0V);
		}

		vFanCtrl();
		s_u16FanCtrlFlag = 0;

	}

	s_u16FanCtrlFlag++;

}


/*=============================================================================*
 *Function name: vFanCtrl()  
 *Description :  Fan speed control                                                    
 *input:         temperature and load, etc                                 
 *global vars:   void               
 *output:        void   				 
 *CALLED BY:     void vWarnCtrl(void)
 *modify data:   20081209               
 *============================================================================*/
	
void	vFanCtrl(void)		
{
//	ubitfloat	lTempU1Ctrl;
//	ubitfloat 	lLoad;
//	ubitfloat	s_lq10FanVoltErri;
	
//	static UINT16 s_u16DeepLimitCurrCont;
//	static UINT16 s_u16FanFullFlag;//1-normal fan speed, 2-fan full
//	static UINT16 g_u16FanDutyNow;
//	static UINT16 g_u16FanDutySet;

	static UINT16 s_u16PreDuty;
	static UINT16 s_u16FanOffFlag = 0;

	g_u16FanDutyNow = EPwm4Regs.CMPB;
	s_u16FanFullFlag = FanNormal;

	if(s_u16DeepLmtCurrFlag >= 1)
	{
		s_u16DeepLmtCurrFlag++;
		s_u16FanFullFlag = FanMax;
		if(s_u16DeepLmtCurrFlag >= TIME_Fan_15S)//210ms*70=15s
		{
			s_u16DeepLmtCurrFlag = 0;
		}
	}

	if (g_u16FanEnable == FAN_RUN_ENABLE)
	{
	
		//s_u16LowTemp_FanMax_Flag-低温切载后风扇满转标志位，防止低温卸载母线过压。
		//g_u16PfcCtrl.DCSHORT-输出短路标志位，短路后风扇满转，防止过压，重启恢复时间过长。		
		if((g_lq10TempDc.lData >= TEMP_95C)||(g_u16MdlCtrl.bit.FANFULL)||(g_u16MdlCtrl.bit.DCSHORT)||(s_u16LowTemp_FanMax_Flag))
		{
			g_u16FanDuty = FAN12V8;

		}
		else
		{		
			if(g_u16MdlCtrl.bit.FANMODE)
			{
				vFanCtrlFast();
			}
			else
			{
				vFanCtrlNormal();	
			}
		
	//caculate the fan adjustment with Vo/Vac
			vFanCtrlDelta();
		
			/*if(g_u16MdlStatus.bit.FANFAIL == 1)
			{
				g_u16FanDuty = FAN5V5;
			}*/
		}

		if(g_u16FanDutyNow > (g_u16FanDuty + 10))
		{
			g_u16FanDutyNow -= 10;
		}	
		else if(g_u16FanDutyNow < (g_u16FanDuty - 10))
		{
			g_u16FanDutyNow += 10;
		}
		else
		{
			g_u16FanDutyNow = g_u16FanDuty;
		}

          if(g_u16MdlCtrl.bit.ACOFF==1)
		  {
		    g_u16DelayFanCnt++;
            if(g_u16DelayFanCnt>=1000)
		    {
			g_u16DelayFanCnt=1000;
		   	g_u16FanDutyNow = 0;
			}
		 }
	
				
	}

	else //PFC not work
	{
		g_u16FanDuty = 0;
		
		if(g_u16FanDutyNow > (g_u16FanDuty + 2))
		{
			g_u16FanDutyNow -= 2;
		}	
		else if(g_u16FanDutyNow < (g_u16FanDuty - 2))
		{
			g_u16FanDutyNow += 2;
		}
		else
		{
			g_u16FanDutyNow = g_u16FanDuty;
		}
           

		
	
	}
		
	 if(g_u16MdlStatus.bit.ACOV||g_u16MdlStatus.bit.ACUV||(g_u16FanEnable != FAN_RUN_ENABLE))
		 {
		  g_u16DelayFanCnt1++;
            if(g_u16DelayFanCnt1>=((UINT16)500))
		    {
			g_u16DelayFanCnt1=((UINT16)500);
		   	g_u16FanDutyNow = 0;
			}
		 }

	  if(g_u16MdlCtrl.bit.ACOFF==1)
		  {
		    g_u16DelayFanCnt++;
            if(g_u16DelayFanCnt>=((UINT16)1000))
		    {
			g_u16DelayFanCnt=((UINT16)1000);
		   	g_u16FanDutyNow = 0;
			}
		 }
	  
	 // 20170301
	 if(g_u16MdlCtrl.bit.FANOFF)
	 {
	 	if(!s_u16FanOffFlag)
	 	{
			s_u16PreDuty = g_u16FanDutyNow;
			s_u16FanOffFlag = 1;
		}
		else
		{
			s_u16PreDuty -= 2;
			if(s_u16PreDuty <= 100)
			{
				s_u16PreDuty = 100;
			}
		}	

		g_u16FanDutyNow = s_u16PreDuty;
	 }
	 else
	 {
		s_u16FanOffFlag = 0;
	 }
		EPwm4Regs.CMPB = g_u16FanDutyNow;
}

/******************************************************************************
 *Function name: vFanCtrlFast() 
 *Description :  fast fan ctrl                                                     
 *input:         void                                 
 *global vars:   void                
 *output:        void  
 *CALLED BY:     vFanCtrl()
 ******************************************************************************/
void vFanCtrlFast(void)
{
	//uiDcCurr1 Q2;	
	//if Io<=28A, CMP=181
	//else if 28<Io<=39, CMP=9.52*(Io-26.25)+181
	//else if 39<Io<50, CMP=0.86*(Io-36.75)+281
	//else CMP=290
	if(g_lq2MdlCurrFan.lData <= IQ2_DCCURR_26A25)
	{
		g_u16FanDutySet = FAN7V5;//FANMIN1=181,对应7.53V电压
	}
	else if(g_lq2MdlCurrFan.lData <= IQ2_DCCURR_36A75)
	{
		//CMP=9.8*(Io-26.25)+181=9.8*(uiDcCurr1/4-26.25)+181=2.45*uiDcCurr1-76
		g_u16FanDutySet = (UINT16)(fana1*((float)g_lq2MdlCurrFan.lData) - fanb1);
	}	
	else if(g_lq2MdlCurrFan.lData <= IQ2_DCCURR_47A25)
	{
		//CMP=0.57*(Io-36.75)+284=CMP=0.86*(uiDcCurr1/4-36.75)+281=0.14*uiDcCurr1+264
		g_u16FanDutySet = (UINT16)(fana2*((float)g_lq2MdlCurrFan.lData) + fanb2);
	}
	else
	{
		g_u16FanDutySet = FAN12V8;
	}

	if(g_lq10TempCtrl.lData <= TEMP_27C)
	{
		g_u16FanDutyDelta = 0;
	}
	else if(g_lq10TempCtrl.lData <= TEMP_44C)
	{
		//Delta=6.44*(To-27)
		g_u16FanDutyDelta = (UINT16)(fana3*(((float)(g_lq10TempCtrl.lData >> 10)) - fanb3));
	}
	else
	{
		g_u16FanDutyDelta = FANDELTA_MAX;
	}
	//风扇最终转速为根据温度和负载调节后的比较值之和
	g_u16FanDutySet = g_u16FanDutySet + g_u16FanDutyDelta;
	if(g_u16FanDutySet > FAN12V8)
	{
		g_u16FanDutySet = FAN12V8;
	}
	else if(g_u16FanDutySet < FAN7V5)
	{
		g_u16FanDutySet = FAN7V5;
	}
}

/******************************************************************************
 *Function name: vFanCtrlNormal() 
 *Description :  normal fan ctrl                                                     
 *input:         void                                 
 *global vars:   void                
 *output:        void  
 *CALLED BY:     vFanCtrl()
 ******************************************************************************/
void vFanCtrlNormal(void)
{
	if(g_lq10TempCtrl.lData <= TEMP_27C)
	{
		g_u16FanDutySet = FAN7V3;
	}
	else if(g_lq10TempCtrl.lData <= TEMP_44C)
	{
		g_u16FanDutySet = (UINT16)((INT16)FAN7V3
						 + (INT16)(fana4*((g_lq10TempCtrl.lData - TEMP_27C)>>10))
						 + (INT16)(fana5*(g_lq2MdlCurrFan.lData - IQ2_DCCURR_62A5)));
	}
	else
	{
		g_u16FanDutySet = FAN12V8;
	}
	
	if(g_u16FanDutySet > FAN12V8)
	{
		g_u16FanDutySet = FAN12V8;
	}
	else if(g_u16FanDutySet < FAN7V3)
	{
		g_u16FanDutySet = FAN7V3;
	}

}

/******************************************************************************
 *Function name: vFanCtrlDelta() 
 *Description :  adjust fan  with Vo and Vin                                                  
 *input:         void                                 
 *global vars:   void                
 *output:        void  
 *CALLED BY:     vFanCtrl()
 ******************************************************************************/
void vFanCtrlDelta(void)
{
	//caculate the fan adjustment with Vo	
	if((labs(g_lq10MdlVolt.lData - VDC_378V) < VDC_5V)
	&& (s_u16DeepLmtCurrFlag == false)
	&& (g_u16MdlCtrl.bit.DCON)
	&& (g_u16MdlCtrl.bit.DCNORMAL))
	{
		//s_u16FanDeltaVdc = 0;
		s_u16FanDeltaVdc = 1824;

	}
	else if((g_lq10MdlVolt.lData >= VDC_383V) 
	&& (s_u16DeepLmtCurrFlag == false)
	&& (g_u16MdlCtrl.bit.DCON) 
	&& (g_u16MdlCtrl.bit.DCNORMAL))
	{
		/*s_u16FanDeltaVdc = (UINT16)(2.1 * ((float)((g_lq10MdlVolt.lData - VDC_378V) >> 5)) );
		if(s_u16FanDeltaVdc > 1824)
		{
			s_u16FanDeltaVdc = 1824;//57*32=1824
		}*/
		s_u16FanDeltaVdc = 1824;
	}
	else
	{
		if((g_lq10MdlVolt.lData <= VDC_250V)
		&& (s_u16DeepLmtCurrFlag == false)
		&& (g_u16MdlCtrl.bit.DCON)
		&& (g_u16MdlCtrl.bit.DCNORMAL))
		{
			s_u16DeepLmtCurrCnt ++ ;
			if(s_u16DeepLmtCurrCnt >= 3)//防止开机误触发该段程序，因为输出电压滤波较慢,此处时间需要核算
			{
				s_u16DeepLmtCurrFlag = true;
				s_u16DeepLmtCurrCnt = 3;
				s_u16FanFullFlag = FanMax;
			}
		}
		else if((s_u16DeepLmtCurrFlag == false) 
		&& (g_u16MdlCtrl.bit.DCON) 
		&& (g_u16MdlCtrl.bit.DCNORMAL))
		{
			s_u16FanDeltaVdc = (UINT16)( 2.1 * (float)((VDC_378V - g_lq10MdlVolt.lData) >> 5) );
			if(s_u16FanDeltaVdc > 1824)
			{
				//s_u16FanDeltaVdc = 1824;//57*32=1824
				s_u16DeepLmtCurrCnt = 0;
			}

			s_u16FanDeltaVdc = 1824;

		}
		else
		{
			s_u16FanDeltaVdc = 1824;
		}
	
	}

	//caculate the fan adjustmen with Vac		
	if(labs(g_u32ACDynamicuse - VAC_LINE_380V) < VAC_LINE_10V)// 370~390
	{
		s_u16FanDeltaVac = 0;
	}
	else if (g_u32ACDynamicuse >= VAC_LINE_390V) //390~
	{
		s_u16FanDeltaVac = 0;
	}
	else// ~370
	{
		s_u16FanDeltaVac = (UINT16)(35.2 * ((VAC_LINE_370V - g_u32ACDynamicuse) >> 10));
		if(s_u16FanDeltaVac > 1824)
		{
			s_u16FanDeltaVac = 1824;
		}
	}

	if(s_u16FanDeltaVac > s_u16FanDeltaVdc)//>1824
	{
		s_u16FanDeltaCpt = s_u16FanDeltaVac * 2;
	}
	else
	{
		s_u16FanDeltaCpt = s_u16FanDeltaVdc * 2; // 1824*2=3648
	}

	if(s_u16FanFullFlag == FanNormal)
	{
		g_u16FanDuty = g_u16FanDutySet + (UINT16)((INT32)s_u16FanDeltaCpt * (g_lq2MdlCurrFan.lData / 3328));//set+I*4
	}
	if(s_u16FanFullFlag == FanMax)
	{
		g_u16FanDuty = 	FAN12V8;
	}

	g_u16FanDuty = g_u16FanDuty + s_u16FanPfcDelta;

	if(g_u16FanDuty > FAN12V8)
	{
		g_u16FanDuty = FAN12V8;
	}
	else if(g_u16FanDuty < FAN7V3)
	{
		g_u16FanDuty = FAN7V3;
	}

	s_iq10DcMosTempFana.fd = (float)((float)(FAN12V8 - FAN7V3) / (float)(DcMosTempUp - DcMosTempDn));// 114/600=0.19
	s_iq10DcMosTempFanb.fd =  -(float)(s_iq10DcMosTempFana.fd * DcMosTempDn);// -0.19*1800=-342
	
	g_u16DcMosTempFanDelta = (UINT16)(s_iq10DcMosTempFana.fd * (float)g_u16DcMosTemp + s_iq10DcMosTempFanb.fd);//0.19x-342

	if(g_u16DcMosTemp > DcMosTempUp)
	{
		g_u16DcMosTempFanDelta = 114;
	}
	if(g_u16DcMosTemp <= DcMosTempDn)
	{
		g_u16DcMosTempFanDelta = 0;
	}


	g_u16FanDuty = g_u16FanDuty + g_u16DcMosTempFanDelta;

	if(g_u16FanDuty > FAN12V8)
	{
		g_u16FanDuty = FAN12V8;
	}
	else if(g_u16FanDuty < FAN7V3)
	{
		g_u16FanDuty = FAN7V3;
	}

}

/******************************************************************************
 *Function name: vLedCtrl() 
 *Description :  Panel Led control                                                     
 *input:         void                                
 *global vars:   g_u16MdlStatus: module status               
 *output:        void  
 *CALLED BY:     vWarnCtrl()
 ******************************************************************************/
static	void	vLedCtrl(void)
{

	//Watch-dog LED  twinkle control
	if (g_u16RunFlag.bit.LIGHT)
	{
		mWDLedTwink();
		g_u16RunFlag.bit.LIGHT = 0;
	}
	
}


/******************************************************************************
 *Function name: EnableInterrupts() 
 *Description :  enables the  CPU interrupts                                                     
 *input:         void                                 
 *global vars:   void                
 *output:        void  
 *CALLED BY:     main()
 ******************************************************************************/
void EnableInterrupts(void)
{


	EPwm4Regs.ETSEL.bit.INTEN = 1;	// Enable ePWM4 INT
	//EPwm3Regs.ETSEL.bit.INTEN = 1;	// Enable ePWM3 INT	

	IER |= M_INT3;
	
	// Enable global Interrupts and higher priority real-time debug events:
	EINT;   // Enable Global interrupt INTM
	ERTM;   // Enable Global realtime interrupt DBGM

}


/******************************************************************************
 *Function name: vInitialInterrupts() 
 *Description :  enables the  the PIE  interrupts                                                     
 *input:         void                                 
 *global vars:   void                
 *output:        void  
 *CALLED BY:     main()
 ******************************************************************************/

void vInitialInterrupts(void)
{

	EALLOW;  // This is needed to write to EALLOW protected registers
	PieVectTable.EPWM4_INT = &pfc_isr; 
	EDIS; 

	// Enable TINT3 in the PIE: Group 3 interrupt 4
	PieCtrlRegs.PIEIER3.bit.INTx4 = 1;

}
/******************************************************************************
 *Function name: uiOverLevelChk()
 *Description :  over level chk                                                    
 *input:         ulCompareData: Data to be compared
 * 	             ulHighLever: High limit level
 *               uiFiler: Number of times to be confirmed
 *  	         pCounter: pointer of Counter register                                 
 *global vars:   void               
 *output:        true:	1 (The data to be compared is over level)
 *            	 false:	0  
 *CALLED BY:     vWarnCtrl()
*******************************************************************************/
UINT16	uiOverLevelChk(INT32 lCompareData, INT32 lHighLever, UINT16 u16Filter, 
					   UINT16 *pCounter)
{
    if(lCompareData > lHighLever)
	{
		(*pCounter) ++;
	}
    
    else
	{
		(*pCounter) = 0;
	}

    if((*pCounter) >= u16Filter)
    {
		(*pCounter) = 0;
		return(true);
    }
   	
   	else
	{
    	return(false);
	}
}

/******************************************************************************
 *Function name: uiUnderLevelChk()
 *Description :  under level chk                                                    
 *input:         ulCompareData: Data to be compared
 * 	             ulLowLever: Low limit level
 *               uiFiler: Number of times to be confirmed
 *  	         pCounter: pointer of Counter register                                 
 *global vars:   void               
 *output:        true:	1 (The data to be compared is under level)
 *            	 false:	0  
 *CALLED BY:     vWarnCtrl()
*******************************************************************************/
UINT16	uiUnderLevelChk(INT32 lCompareData, INT32 lLowLever, UINT16 u16Filter, 
						UINT16 *pCounter)
{
    if(lCompareData < lLowLever)
	{
		(*pCounter) ++;
	}
    
    else
	{
		(*pCounter) = 0;
	}

    if((*pCounter) >= u16Filter)
    {
		(*pCounter) = 0;
		return(true);
    }
    
    else
	{
    	return(false);
	}
}

//===========================================================================
// No more.
//===========================================================================
