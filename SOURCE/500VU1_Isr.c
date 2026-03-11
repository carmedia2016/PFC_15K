/*=============================================================================*
 *
 *  PRODUCT  : 
 *
 *  FILENAME : 
 *  PURPOSE  :             
 *				External clock is 20MHz, PLL * 6/2 , CPU-Clock 60 MHz	      
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 * 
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

#pragma CODE_SECTION(pfc_isr, "IsrRamfuncs");

extern    void 		pfc_init();
/***************************************************************************
*    Function Name: 	pfc_init  all values TBD  IsrVars
***************************************************************************/ 
void pfc_init()
{
	Uint16 i;
	Uint16 *addr;

	//---------------------------PFC Volt filter-------------------------------
	
	//Q15, PFC Volt 100hz filter,filter frequence 90k/8
	IsrVars.u16PfcFiltK1=31161;//31612->31161 	
	IsrVars.u16PfcFiltK2=803; //578->803

	//---------------------------PFC Volt PI LOOP -----------------------------
	// PFC Volt PI loop, fzero = 4HZ
	IsrVars.u16PfcVpiK3=6150;//6148->6150	 
	IsrVars.u16PfcVpiK4=6138;//6140->6138	
	
//	IsrVars.ui_Pfc_Ipi_K1=1024; 	
//	IsrVars.ui_Pfc_Ipi_K3=10080;//fs=25Khz G=10  fz=1500Hz  		
//	IsrVars.ui_Pfc_Ipi_K4=8347;//
//	IsrVars.ui_Pfc_Ipi_K3=8578;//8964;//8377;//fs=25Khz G=7  fz=1000Hz  		
//	IsrVars.ui_Pfc_Ipi_K4=7806;//7420;//7623;//

	//---------------------------AC Line volt filter---------------------------
	IsrVars.u16AcFiltK1 = 65299;//65273;    
	IsrVars.u16AcFiltK2 = 118;//131;

	IsrVars.u16AcAVoltOffset = 2040;//Va_offset
	IsrVars.u16AcBVoltOffset = 2041;//Vb_offset
	IsrVars.u16AcCVoltOffset = 2036;//Vc_offset

//	IsrVars.ui_Pfc_Vin_CompRatio = 200;
	
	// PFC ERRO Volt PI loop, fzero = 0.5HZ , KP=0.5
	IsrVars.u16PfcCompPIK1 = 16384;
	IsrVars.u16PfcCompPIK2 = 8213;
	IsrVars.u16PfcCompPIK3 = 8171;
	//////////////////////////////////////////////////////////
		
	IsrVars.u16PfcIpfcmeanMax = 0x7FF0;

//	IsrVars.ui_Pfc_Isample_offsetA=0;//Ia
//	IsrVars.ui_Pfc_Isample_offsetB=0;//Ib
//	IsrVars.ui_Pfc_Isample_offsetC=0;//Ic
		
// 	IsrVars.ui_Pfc_FanPwm=1;
 	  	
  	IsrVars.i16PfcIpfcmean_Min = -0x0FF0;	 	

	//IsrVars.i_pfc_Compenkc = 8;
	IsrVars.u16pfcnoPWM_Flag = 0;

	IsrVars.u16PhaseloseTimerA = 0;
	IsrVars.u16PhaseloseTimerB = 0;
	IsrVars.u16PhaseloseTimerC = 0;
	IsrVars.u16PhaseloseFlagA = 0;
	IsrVars.u16PhaseloseFlagB = 0;
	IsrVars.u16PhaseloseFlagC = 0;

//	IsrVars.uiAddressCountNo = 1;
//	IsrVars.uitestflg = 0;
//	IsrVars.uitestflg1 = 0;


	//---------------------------read ram---------------------------
	for(i=0x0000; i<0x0400; i++)		//read RAM Initial
	{
		addr = (unsigned int *)i;
		*addr=0;
	}


	IsrVars.u16PCtrl = 0;
	IsrVars.u16ReadVar0 = (unsigned int *)0x0000;
	IsrVars.u16ReadVar1 = (unsigned int *)0x0200;
	IsrVars.u16PAddress0 = (unsigned int *)0x0000;//uiPAddress0/1是32bits
	IsrVars.u16PAddress1 = (unsigned int *)0x0000;
	IsrVars.u16PfcReadRamPoint = 1;

  	IsrVars.u16PfcVersion=0x0101;		//date version
  	IsrVars.u16PfcVversion = 00;		//poilt version
	IsrVars.u16PfcDversion = 07;		// based on 0726
	IsrVars.u16PfcTversion = 0x0000;	// optimize noise deve version(temp version)
										// optimize TR presented by LYW, (except while)	
}

/*=============================================================================*
 * FUNCTION: pfc_isr  period:1/90K=11.1us
 
 * PURPOSE :   
 			
 * INPUT: 
 *     void
 * RETURN: 
 *     void
 * CALLS: 
 *     void 
 * CALLED BY: 
 *     void 
 *============================================================================*/
interrupt void pfc_isr()
{
 
	signed long				Pfc_TmpLong;		
	
	EPwm4Regs.ETCLR.bit.INT = 1;			// Clear INT flag for this timer
	PieCtrlRegs.PIEACK.all = PIEACK_GROUP3;	// Acknowledge this int to receive more int from group 3

	CputoClaVar._u16PfcPwmPermit = g_u16PfcPwmPermit;

	IsrVars.u16PfcMainTimer++;					 
	IsrVars.u16PfcMainTimer=IsrVars.u16PfcMainTimer&0x0007;	
	IsrVars.u16PfcReadRamTimer++;

/*******************************************************	
********************************************************/ 	

	IsrVars.u16AcAVolt = adValuePfcVa;//Va				
	IsrVars.u16AcBVolt = adValuePfcVb;//Vb					
	IsrVars.u16AcCVolt = adValuePfcVc;//Vc				
              

//////////////for test/////////////////////////gaina
	if(IsrVars.u16PfcMainTimer == 0)
	{
		if(ClatoCpuVar._u16PfcACurrRef > 1936)
		{
		IsrVars.u16pfcIpik3a =k3strt -((k3high * (ClatoCpuVar._u16PfcACurrRef - 1936))>>k3high_shift);//变增益
		IsrVars.u16pfcIpik4a =k4strt -((k4high * (ClatoCpuVar._u16PfcACurrRef - 1936))>>k4high_shift);		
		}
		else
		{
		IsrVars.u16pfcIpik3a =k3strt + ((k3low * (1936 - ClatoCpuVar._u16PfcACurrRef))>>k3low_shift);//变增益
		IsrVars.u16pfcIpik4a =k4strt + ((k4low * (1936 - ClatoCpuVar._u16PfcACurrRef))>>k4low_shift);	
		}
		if(IsrVars.u16pfcIpik3a>=k3Limth)
			IsrVars.u16pfcIpik3a =k3Limth;
		else if(IsrVars.u16pfcIpik3a<=k3Limtl)
			IsrVars.u16pfcIpik3a =k3Limtl;
		if(IsrVars.u16pfcIpik4a>=k4Limth)
			IsrVars.u16pfcIpik4a =k4Limth;
		else if(IsrVars.u16pfcIpik4a<=k4Limtl)
			IsrVars.u16pfcIpik4a =k4Limtl;

		CputoClaVar._f32PfcIpiK2a10 = (float)IsrVars.u16pfcIpik3a;
		CputoClaVar._f32PfcIpiK3a10 = (float)IsrVars.u16pfcIpik4a;

	}
////////////////////////////////////////////
//////////////for test/////////////////////////gainb
	if(IsrVars.u16PfcMainTimer == 3)
	{
		if(ClatoCpuVar._u16PfcBCurrRef > 1936)
		{
		IsrVars.u16pfcIpik3b =k3strt -((k3high * (ClatoCpuVar._u16PfcBCurrRef - 1936))>>k3high_shift);//变增益
		IsrVars.u16pfcIpik4b =k4strt -((k4high * (ClatoCpuVar._u16PfcBCurrRef - 1936))>>k4high_shift);		
		}
		else
		{
		IsrVars.u16pfcIpik3b =k3strt + ((k3low * (1936 - ClatoCpuVar._u16PfcBCurrRef))>>k3low_shift);//变增益
		IsrVars.u16pfcIpik4b =k4strt + ((k4low * (1936 - ClatoCpuVar._u16PfcBCurrRef))>>k4low_shift);	
		}
		if(IsrVars.u16pfcIpik3b>=k3Limth)
			IsrVars.u16pfcIpik3b =k3Limth;
		else if(IsrVars.u16pfcIpik3b<=k3Limtl)
			IsrVars.u16pfcIpik3b =k3Limtl;
		if(IsrVars.u16pfcIpik4b>=k4Limth)
			IsrVars.u16pfcIpik4b =k4Limth;
		else if(IsrVars.u16pfcIpik4b<=k4Limtl)
			IsrVars.u16pfcIpik4b =k4Limtl;

		CputoClaVar._f32PfcIpiK2b10 = (float)IsrVars.u16pfcIpik3b;
		CputoClaVar._f32PfcIpiK3b10 = (float)IsrVars.u16pfcIpik4b;

	}
////////////////////////////////////////////
//////////////for test/////////////////////////gainc
	if(IsrVars.u16PfcMainTimer == 6)
	{
		if(ClatoCpuVar._u16PfcCCurrRef > 1936)
		{
		IsrVars.u16pfcIpik3c =k3strt -((k3high * (ClatoCpuVar._u16PfcCCurrRef - 1936))>>k3high_shift);//变增益
		IsrVars.u16pfcIpik4c =k4strt -((k4high * (ClatoCpuVar._u16PfcCCurrRef - 1936))>>k4high_shift);		
		}
		else
		{
		IsrVars.u16pfcIpik3c =k3strt + ((k3low * (1936 - ClatoCpuVar._u16PfcCCurrRef))>>k3low_shift);//变增益
		IsrVars.u16pfcIpik4c =k4strt + ((k4low * (1936 - ClatoCpuVar._u16PfcCCurrRef))>>k4low_shift);	
		}
		if(IsrVars.u16pfcIpik3c>=k3Limth)
			IsrVars.u16pfcIpik3c =k3Limth;
		else if(IsrVars.u16pfcIpik3c<=k3Limtl)
			IsrVars.u16pfcIpik3c =k3Limtl;
		if(IsrVars.u16pfcIpik4c>=k4Limth)
			IsrVars.u16pfcIpik4c =k4Limth;
		else if(IsrVars.u16pfcIpik4c<=k4Limtl)
			IsrVars.u16pfcIpik4c =k4Limtl;

		CputoClaVar._f32PfcIpiK2c10 = (float)IsrVars.u16pfcIpik3c;
		CputoClaVar._f32PfcIpiK3c10 = (float)IsrVars.u16pfcIpik4c;

	}
////////////////////////////////////////////


	
	if(IsrVars.u16PfcMainTimer ==2)//8*20us=160us   '14'
	{   			
		IsrVars.u16AcABVoltUse=abs(3*((int)IsrVars.u16AcAVolt-(int)IsrVars.u16AcBVolt));		
		IsrVars.u16AcABVoltRmsTmpUse1=IsrVars.u16AcABVoltRmsTmpUse;
		Pfc_TmpLong=(long)IsrVars.u16AcABVoltRmsTmpUse1*(long)IsrVars.u16AcFiltK1+
	       	              (long)((IsrVars.u16AcABVoltUse+IsrVars.u16AcABVoltUse1))*(long)IsrVars.u16AcFiltK2;
		IsrVars.u16AcABVoltRmsTmpUse=Pfc_TmpLong>>16;
		IsrVars.u16AcABVoltUse1=IsrVars.u16AcABVoltUse;		
	       
		IsrVars.u16AcABVoltRmsUse1=IsrVars.u16AcABVoltRmsUse;
		Pfc_TmpLong=(long)IsrVars.u16AcABVoltRmsUse1*(long)IsrVars.u16AcFiltK1
					+(long)((IsrVars.u16AcABVoltRmsTmpUse+IsrVars.u16AcABVoltRmsTmpUse1))
					*(long)IsrVars.u16AcFiltK2;
		IsrVars.u16AcABVoltRmsUse=Pfc_TmpLong>>16;
		IsrVars.u16AcABVoltRmsTmpUse1=IsrVars.u16AcABVoltRmsTmpUse;	
      
	
		if(IsrVars.u16AcABVoltRmsUse>=3*Pfc_Vrmsuplimit)  
		{
			IsrVars.u16AcABVoltRmsUse=3*Pfc_Vrmsuplimit;						
		}
		else if(IsrVars.u16AcABVoltRmsUse<=3*Pfc_Vrmsdnlimit)  			
  		{
   	       	IsrVars.u16AcABVoltRmsUse=3*Pfc_Vrmsdnlimit;					
        }
		if((abs(IsrVars.u16AcAVolt - IsrVars.u16AcAVoltOffset))>IsrVars.u16VacAMax)
		{
			IsrVars.u16VacAMax = abs(IsrVars.u16AcAVolt - IsrVars.u16AcAVoltOffset);     				   
		}  
//add for phase lose protect 			
		if((IsrVars.u16AcABVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcCAVoltRmsUse)*333)>>9))) && \
		   (IsrVars.u16AcBCVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcCAVoltRmsUse)*333)>>9))))//&&(g_u16MdlOpenBak!=1))//2800/3/4.6=202.8=>243V(line)
		{
			IsrVars.u16PhaseloseTimerA = IsrVars.u16PhaseloseTimerA + 1;
		}
		else if((IsrVars.u16AcABVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcCAVoltRmsUse)*358)>>9))) && \
			    (IsrVars.u16AcBCVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcCAVoltRmsUse)*358)>>9))) && \
			    (IsrVars.u16PhaseloseTimerA>0))//&&(g_u16MdlOpenBak!=1))//2940/3/4.6=213=>255.6V(line)
		{
			IsrVars.u16PhaseloseTimerA = IsrVars.u16PhaseloseTimerA + 1;
 		}	 
 		else
 		{
			if(IsrVars.u16PhaseloseTimerA >= 1)
 			IsrVars.u16PhaseloseTimerA = IsrVars.u16PhaseloseTimerA - 1;
 		} 
		
		if(IsrVars.u16PhaseloseTimerA >= 25)//45//25*10us*8=2ms//68//187*10us*8=15ms
		{
			if((g_u16MdlOpenBak!=1)&&(IsrVars.u16PhaseloseFlagA == 0))
			{
				IsrVars.u16PhaseloseFlagA = 1;				
			}
  			IsrVars.u16PhaseloseTimerA = 25;		
		}
		else
		{
			if((IsrVars.u16PhaseloseTimerA == 0)&&(IsrVars.u16PhaseLoseClearFlag == 0))
				IsrVars.u16PhaseloseFlagA = 0;				

		}
	}

	if(IsrVars.u16PfcMainTimer ==3)
	{               
		IsrVars.u16AcBCVoltUse=abs(3*((int)IsrVars.u16AcBVolt-(int)IsrVars.u16AcCVolt));
		IsrVars.u16AcBCVoltRmsTmpUse1=IsrVars.u16AcBCVoltRmsTmpUse;
		Pfc_TmpLong=(long)IsrVars.u16AcBCVoltRmsTmpUse1*(long)IsrVars.u16AcFiltK1+
  	       	              (long)((IsrVars.u16AcBCVoltUse+IsrVars.u16AcBCVoltUse1))*(long)IsrVars.u16AcFiltK2;
		IsrVars.u16AcBCVoltRmsTmpUse=Pfc_TmpLong>>16;
		IsrVars.u16AcBCVoltUse1=IsrVars.u16AcBCVoltUse;
          
		IsrVars.u16AcBCVoltRmsUse1=IsrVars.u16AcBCVoltRmsUse;
		Pfc_TmpLong=(long)IsrVars.u16AcBCVoltRmsUse1*(long)IsrVars.u16AcFiltK1+
  	       	              (long)((IsrVars.u16AcBCVoltRmsTmpUse+IsrVars.u16AcBCVoltRmsTmpUse1))*(long)IsrVars.u16AcFiltK2;
		IsrVars.u16AcBCVoltRmsUse=Pfc_TmpLong>>16;
		IsrVars.u16AcBCVoltRmsTmpUse1=IsrVars.u16AcBCVoltRmsTmpUse;
         
		
		if(IsrVars.u16AcBCVoltRmsUse>=3*Pfc_Vrmsuplimit)  
		{
			IsrVars.u16AcBCVoltRmsUse=3*Pfc_Vrmsuplimit;	
		}
		else if(IsrVars.u16AcBCVoltRmsUse<=3*Pfc_Vrmsdnlimit) 
		{
			IsrVars.u16AcBCVoltRmsUse=3*Pfc_Vrmsdnlimit;	
		}
		if((abs(IsrVars.u16AcBVolt - IsrVars.u16AcBVoltOffset))>IsrVars.u16VacBMax)
		{
			IsrVars.u16VacBMax = abs(IsrVars.u16AcBVolt - IsrVars.u16AcBVoltOffset);     				   
		}    
//add for phase lose protect 			
   		if((IsrVars.u16AcBCVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcABVoltRmsUse)*333)>>9)) )&&(IsrVars.u16AcCAVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcABVoltRmsUse)*333)>>9)) ))//&&(g_u16MdlOpenBak!=1))//2800/3/4.6=202.8=>243V(line)
		{
			IsrVars.u16PhaseloseTimerB = IsrVars.u16PhaseloseTimerB + 1;
		}
    	else if((IsrVars.u16AcBCVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcABVoltRmsUse)*358)>>9)) )&&(IsrVars.u16AcCAVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcABVoltRmsUse)*358)>>9)) )&&(IsrVars.u16PhaseloseTimerB>0))//&&(g_u16MdlOpenBak!=1))//2940/3/4.6=213=>255.6V(line)
		{
			IsrVars.u16PhaseloseTimerB = IsrVars.u16PhaseloseTimerB + 1;
 		}	 
     	else
 		{
			if(IsrVars.u16PhaseloseTimerB >= 1)
 			IsrVars.u16PhaseloseTimerB = IsrVars.u16PhaseloseTimerB -1;
 		} 

		if(IsrVars.u16PhaseloseTimerB >= 25)//25*10us*8=2ms
		{
			if((g_u16MdlOpenBak!=1)&&(IsrVars.u16PhaseloseFlagB == 0))
			{
				IsrVars.u16PhaseloseFlagB = 1;				
			}
  			IsrVars.u16PhaseloseTimerB = 25;		
		}
		else
		{
			if((IsrVars.u16PhaseloseTimerB == 0)&&(IsrVars.u16PhaseLoseClearFlag == 0))
				IsrVars.u16PhaseloseFlagB = 0;				

		}

    }
	if(IsrVars.u16PfcMainTimer ==5)
	{              	
		IsrVars.u16AcCAVoltUse=abs(3*((int)IsrVars.u16AcCVolt-(int)IsrVars.u16AcAVolt));
		IsrVars.u16AcCAVoltRmsTmpUse1=IsrVars.u16AcCAVoltRmsTmpUse;
		Pfc_TmpLong=(long)IsrVars.u16AcCAVoltRmsTmpUse1*(long)IsrVars.u16AcFiltK1+
  	        	               (long)((IsrVars.u16AcCAVoltUse+IsrVars.u16AcCAVoltUse1))*(long)IsrVars.u16AcFiltK2;
		IsrVars.u16AcCAVoltRmsTmpUse=Pfc_TmpLong>>16;
		IsrVars.u16AcCAVoltUse1=IsrVars.u16AcCAVoltUse;
           
		IsrVars.u16AcCAVoltRmsUse1=IsrVars.u16AcCAVoltRmsUse;
		Pfc_TmpLong=(long)IsrVars.u16AcCAVoltRmsUse1*(long)IsrVars.u16AcFiltK1+
  	        	               (long)((IsrVars.u16AcCAVoltRmsTmpUse+IsrVars.u16AcCAVoltRmsTmpUse1))*(long)IsrVars.u16AcFiltK2;
		IsrVars.u16AcCAVoltRmsUse=Pfc_TmpLong>>16;
		IsrVars.u16AcCAVoltRmsTmpUse1=IsrVars.u16AcCAVoltRmsTmpUse;
                         
		
    	if(IsrVars.u16AcCAVoltRmsUse>=3*Pfc_Vrmsuplimit)  
		{
			IsrVars.u16AcCAVoltRmsUse=3*Pfc_Vrmsuplimit;
        }
		else if(IsrVars.u16AcCAVoltRmsUse<=3*Pfc_Vrmsdnlimit)  
		{
			IsrVars.u16AcCAVoltRmsUse=3*Pfc_Vrmsdnlimit;
		}              
		if((abs(IsrVars.u16AcCVolt - IsrVars.u16AcCVoltOffset))>IsrVars.u16VacCMax)
		{
			IsrVars.u16VacCMax = abs(IsrVars.u16AcCVolt - IsrVars.u16AcCVoltOffset);     				   
		}

//add for phase lose protect 			
   		if((IsrVars.u16AcCAVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcBCVoltRmsUse)*333)>>9)) )&&(IsrVars.u16AcABVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcBCVoltRmsUse)*333)>>9)) ))//&&(g_u16MdlOpenBak!=1))//2800/3/4.6=202.8=>243V(line)
		{
			IsrVars.u16PhaseloseTimerC = IsrVars.u16PhaseloseTimerC + 1;
		}
    	else if((IsrVars.u16AcCAVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcBCVoltRmsUse)*358)>>9)) )&&(IsrVars.u16AcABVoltRmsUse < ((unsigned int)((((long)IsrVars.u16AcBCVoltRmsUse)*358)>>9)) )&&(IsrVars.u16PhaseloseTimerC>0))//&&(g_u16MdlOpenBak!=1))//2940/3/4.6=213=>255.6V(line)
		{
			IsrVars.u16PhaseloseTimerC = IsrVars.u16PhaseloseTimerC + 1;
 		}	 
     	else
 		{
			if(IsrVars.u16PhaseloseTimerC >= 1)
 			IsrVars.u16PhaseloseTimerC = IsrVars.u16PhaseloseTimerC - 1;
 		} 

		if(IsrVars.u16PhaseloseTimerC >= 25)
		{
			if((g_u16MdlOpenBak!=1)&&(IsrVars.u16PhaseloseFlagC == 0))
			{
				IsrVars.u16PhaseloseFlagC = 1;				
			}
  			IsrVars.u16PhaseloseTimerC = 25;		
		}
		else
		{
			if((IsrVars.u16PhaseloseTimerC == 0)&&(IsrVars.u16PhaseLoseClearFlag == 0))
				IsrVars.u16PhaseloseFlagC = 0;				

		}

	}
	if(IsrVars.u16PfcMainTimer ==7)
	{

		IsrVars.u16PfcOVp = adValueVpOvp;
		IsrVars.u16PfcOVn = adValueVnOvp;
       	if(IsrVars.u16PfcOVp> 2278)//445*5.12=2278 //
       	{
       		IsrVars.u16PfcOvpTime =IsrVars.u16PfcOvpTime+1; 	       	
       	}
       	else if((IsrVars.u16PfcOVp> 2227)&&(IsrVars.u16PfcOvpFlag))//435*5.12=2201 //430*5.12=2201.6   430->2193//4000->2242 Vpfc=440V
    //   	else if((((unsigned int)AdcResult.ADCRESULT5)> 2242)&&(IsrVars.u16PfcOvpFlag))//4000->2243 Vpfc=440V
       	{
       		IsrVars.u16PfcOvpTime =IsrVars.u16PfcOvpTime+1; 
       	}
       	else
       	{
       		IsrVars.u16PfcOvpTime =0; 
       		IsrVars.u16PfcOvpFlag =0;
       	}
       	
       	if(IsrVars.u16PfcOvpTime>=4)
       	{
       	   IsrVars.u16PfcOvpFlag =1;
       	   IsrVars.u16PfcOvpTime=4;
       	}
       	
       	if(IsrVars.u16PfcOVn> 2278)
       	{
       		IsrVars.u16PfcOvnTime =IsrVars.u16PfcOvnTime+1; 	       	
       	}
       	else if((IsrVars.u16PfcOVn> 2227)&&(IsrVars.u16PfcOvnFlag))
       	{
       		IsrVars.u16PfcOvnTime =IsrVars.u16PfcOvnTime+1; 
       	}
       	else
       	{
       		IsrVars.u16PfcOvnTime =0; 
       		IsrVars.u16PfcOvnFlag =0;
       	}
       	
       	if(IsrVars.u16PfcOvnTime>=4)
       	{
       	   IsrVars.u16PfcOvnFlag =1;
       	   IsrVars.u16PfcOvnTime=4;
       	}	       	 
		if(((IsrVars.u16PfcOvpFlag==1) || (IsrVars.u16PfcOvnFlag==1))&&(IsrVars.u16pfcnoPWM_Flag==0))
		{
			EPwm1Regs.AQCSFRC.all = 0x05;		//PWM1A,PWM1B force low
			EPwm2Regs.AQCSFRC.all = 0x05;		//PWM2A,PWM2B force low 
       		EPwm3Regs.AQCSFRC.all = 0x05;				
			EPwm1Regs.CMPA.half.CMPA = EPWM1_MIN_CMPA;//PWMA
//				EPwm1Regs.CMPB = EPWM1_MIN_CMPA;
			EPwm2Regs.CMPA.half.CMPA = EPWM1_MIN_CMPA;//PWMC
			EPwm3Regs.CMPA.half.CMPA = EPWM1_MIN_CMPA;//PWMB
			IsrVars.u16pfcnoPWM_Flag = 1;//075b
			IsrVars.u16PfcAdcTzflag = 5;//0745			
		}
		if(((IsrVars.u16PfcOvpFlag==0) && (IsrVars.u16PfcOvnFlag==0)&&(IsrVars.u16pfcnoPWM_Flag==1))
		&&((IsrVars.u16PhaseloseFlagA!=1)&&(IsrVars.u16PhaseloseFlagB!=1)&&(IsrVars.u16PhaseloseFlagC!=1))
		&&(g_u16MdlOpenBak!=1)&&(g_u16ActionReady >= 5))
		{
//	       		IsrVars.i16PfcVoltErr0 = 0;
//	       		IsrVars.i16PfcVoltErr1 = 0; 
//	       		IsrVars.i16PfcVoltErr2 = 0; 
//	       		IsrVars.i32PfcVoltOut0 = 0;
//				IsrVars.u16PfcVoltPiOutTmp = 0;
       		EPwm1Regs.AQCSFRC.all = 0x00;	
       		EPwm2Regs.AQCSFRC.all = 0x00;
       		EPwm3Regs.AQCSFRC.all = 0x00;
       		IsrVars.u16pfcnoPWM_Flag = 0;			
		}  
		    
	}
		
	
/*		if( IsrVars.ui_Pfc_Readflag==1 )//&&((IsrVars.ui_Pfc_MainTimer ==0)||(IsrVars.ui_Pfc_MainTimer == 4)))  //8F62
			{
				if(IsrVars.ui_Read_Num<512)//512->1024  680
					{

						*ui_p_Read = IsrVars.ui_pfc_Ipi_k4a;//IsrVars.i_Pfc_Adc_Ia1;//ClatoCpuVar._utemp;
						*(ui_p_Read+512)=ClatoCpuVar._utemp;//IsrVars.ui_Pfc_VanSam;//EPwm1Regs.CMPA.half.CMPA;//IsrVars.ui_Pfc_Iapi_Output0;//512->1024
						
					}
				ui_p_Read++;
				IsrVars.ui_Read_Num++;
			}

	    if(IsrVars.ui_Read_Num>=512)//512->1024 
			{
				IsrVars.ui_Read_Num=0;
				IsrVars.ui_Pfc_Readflag=0;
				ui_p_Read=(unsigned int *)0x0400;
			}
	
	//add end g92843
*/	


///add for PFC quick loop entry 			
	IsrVars.u16PfcVp = adValuePfcVp;//Vp					
   	IsrVars.u16PfcVn = adValuePfcVn;//Vn			
   	IsrVars.u16PfcVpfcSamUse1 = IsrVars.u16PfcVpfcSamUse1
   								+ IsrVars.u16PfcVp
   								+ IsrVars.u16PfcVn; 

	if((IsrVars.u16PfcMainTimer ==0)||(IsrVars.u16PfcMainTimer == 4))//+4
	{
 		
 		IsrVars.u16PfcVpfcSamUse = IsrVars.u16PfcVpfcSamUse1>>2;
		IsrVars.u16PfcVpfcSamUse1 = 0;			
			
	}

 	if( IsrVars.u16PfcMainTimer == 4 )//+4
	{
//  		IsrVars.u16PfcVp = AdcResult.ADCRESULT3;//Vp					
//	       	IsrVars.u16PfcVn = AdcResult.ADCRESULT4;//Vn			
//	       	IsrVars.ui_Pfc_VpfcSamUse = IsrVars.u16PfcVp+ IsrVars.u16PfcVn; 
//     		IsrVars.ui_Pfc_VpfcSamUse = IsrVars.ui_Pfc_VpfcSamUse1>>2;
//			IsrVars.ui_Pfc_VpfcSamUse1 = 0;

		Pfc_TmpLong=(long)IsrVars.u16PfcFiltK1*(long)IsrVars.u16PfcVoltFiltOut
					+(long)(IsrVars.u16PfcVpfcSamUse
					+IsrVars.u16PfcVoltSumOld)*(long)IsrVars.u16PfcFiltK2;
		IsrVars.u16PfcVoltSumOld = IsrVars.u16PfcVpfcSamUse;
		IsrVars.u16PfcVoltFiltOut = (unsigned int)(Pfc_TmpLong>>15);	
		IsrVars.i16PfcVoltErr1 =  IsrVars.i16PfcVoltErr0; 
		
		if((((IsrVars.u16PfcVpfcSamUse > (IsrVars.u16PfcVoltRef + (unsigned int) 307))//Vpfc > (Vref + 20V)
		 ||(IsrVars.u16PfcVpfcSamUse < (IsrVars.u16PfcVoltRef  - (unsigned int)307))//Vpfc < (Vref - 60V)=>Vpfc < (Vref - 20V)
		 ||(IsrVars.u16PfcVpfcSamUse > 4400)||(IsrVars.u16PfcVpfcSamUse < 2764))//Vpfc > 430v(430*10.24=4400)
		 ||(g_u16MdlCtrl.bit.DCQUICKLOOP))
		 &&(g_u16ActionReady >= 5))// Vpfc < 270v(270*10.24=2764.8)
	
/*			if((IsrVars.ui_Pfc_VpfcSamUse > (IsrVars.u16PfcVoltRef + (unsigned int) 204))//Vpfc > (Vref + 60V)
	 ||(IsrVars.ui_Pfc_VpfcSamUse < (IsrVars.u16PfcVoltRef  - (unsigned int)408))//Vpfc < (Vref - 60V)
	 ||(IsrVars.ui_Pfc_VpfcSamUse > 4283)//Vpfc > 420v(420*10.2=4283)
	 ||(IsrVars.ui_Pfc_VpfcSamUse < 2754))// Vpfc < 270v(270*10.2=2754)
*/
		{ 					
			IsrVars.u16PfcVpipara = 1;  			
			g_u16PfcQuickLoopTimer = 0;
			if(g_u16MdlCtrl.bit.DCQUICKLOOP)
			{
				g_u16DcQuickLoopTimer = 0;					
			}
										
		} 			

		
		if(IsrVars.u16PfcVpipara)		
		{	
			
			IsrVars.i16PfcVoltErr0 =(signed int)IsrVars.u16PfcVoltRef - (signed int)(IsrVars.u16PfcVpfcSamUse) ;  
			IsrVars.i32PfcVoltOut0 = IsrVars.i32PfcVoltOut0 + (long)((long)IsrVars.i16PfcVoltErr0 * (long)IsrVars.u16PfcVpiK3*4 - (long)IsrVars.i16PfcVoltErr1 * (long)IsrVars.u16PfcVpiK4*4)*7;//12;//8->4	 						    	
				
		}
		else					
		{
			
			IsrVars.i16PfcVoltErr0 =(signed int)IsrVars.u16PfcVoltRef - (signed int)(Pfc_TmpLong>>15) ;  
			IsrVars.i32PfcVoltOut0 = IsrVars.i32PfcVoltOut0 + (long)((long)IsrVars.i16PfcVoltErr0 * (long)IsrVars.u16PfcVpiK3 - (long)IsrVars.i16PfcVoltErr1 * (long)IsrVars.u16PfcVpiK4)*2;	 						    	
		}
		
		
			
 		if(IsrVars.i32PfcVoltOut0 >= (signed long)IsrVars.u16PfcIpfcmeanMax * 4096) //32752*4096	
 		{
 			IsrVars.i32PfcVoltOut0 = (signed long)IsrVars.u16PfcIpfcmeanMax *4096;	
 		}
 		else if(IsrVars.i32PfcVoltOut0 <= (signed long)IsrVars.i16PfcIpfcmean_Min *4096)//-4084*4096
 		{
 			IsrVars.i32PfcVoltOut0 = (signed long)IsrVars.i16PfcIpfcmean_Min *4096;	
 		} 
 		
 		if(IsrVars.i32PfcVoltOut0 <= 0)
 		{
 			IsrVars.u16PfcVoltPiOutTmp = 0;
		}
 		else 
 		{		
 			IsrVars.u16PfcVoltPiOutTmp = (unsigned int)(IsrVars.i32PfcVoltOut0 >> 12);
 		}
 			
 		CputoClaVar._u16PfcVoltPiOutTmp= IsrVars.u16PfcVoltPiOutTmp;		
 		
 		if(IsrVars.i32PfcVoltOut0 >= 0)
 		{
 			CputoClaVar._i16PfcCurrOffset = 0.0;
 		}
 		else
 		{
 			CputoClaVar._i16PfcCurrOffset = ((signed int)(IsrVars.i32PfcVoltOut0 >> 12));
		
 		
			if(CputoClaVar._i16PfcCurrOffset <= (-100))
			{
				CputoClaVar._i16PfcCurrOffset = (-100);
			}	
		}				

 	} 
	
		//comperastion PI caculation
	if(IsrVars.u16PfcMainTimer ==1)//4->1
	{
//		IsrVars.ui_Pfc_MainTimer1++;//variable for sofestart
		IsrVars.u16RelayCloseflag++;
//		IsrVars.u16RelayCCloseflag++;

		IsrVars.u16PfcCompenCounter++;
		IsrVars.i16PfcVoltDiffErr = (signed int)((signed int)IsrVars.u16PfcVn -(signed int)IsrVars.u16PfcVp); 
		
		//Templong=k1*PfcFiltOut + k2*(PfcVoltErr+PfcVoltSumErr)//Q27
		Pfc_TmpLong=(long)IsrVars.u16PfcFiltK1*(long)IsrVars.i16PfcVoltDiffErr0+(long)(IsrVars.i16PfcVoltDiffErr+IsrVars.i16PfcVoltDiffErrOld)*(long)IsrVars.u16PfcFiltK2;
		
		IsrVars.i16PfcVoltDiffErrOld=IsrVars.i16PfcVoltDiffErr;
		IsrVars.i16PfcVoltDiffErr1 = IsrVars.i16PfcVoltDiffErr0;
		IsrVars.i16PfcVoltDiffErr0 = (signed int)(Pfc_TmpLong >>15);//Q12


		if(IsrVars.u16PfcCompenCounter >= 10)		
		{	
			IsrVars.i16PfcVoltDiffErr2 = IsrVars.i16PfcVoltDiffErr0 << 4;
			IsrVars.i16PfcVoltDiffErr3 = IsrVars.i16PfcVoltDiffErr1 << 4;
			//i32PfcTmpLong = K1*Ipioutold + K2*Ierrnew - K3 * Ierrold
			IsrVars.i16PfcVoltDiffPIOut1 = IsrVars.i16PfcVoltDiffPIOut0;

			Pfc_TmpLong = (long)IsrVars.i16PfcVoltDiffPIOut1 
								* (long)IsrVars.u16PfcCompPIK1 //K:Q14
			      				+ (long)IsrVars.i16PfcVoltDiffErr2 
			      				* (long)IsrVars.u16PfcCompPIK2
 		          				- (long)IsrVars.i16PfcVoltDiffErr3
 		          				* (long)IsrVars.u16PfcCompPIK3;

		
		   	IsrVars.i16PfcVoltDiffPIOut0 =(signed int)(Pfc_TmpLong>>14);

			IsrVars.u16PfcCompenCounter = 0;
 			
			if(IsrVars.i16PfcVoltDiffPIOut0 >= 200)
			{
				IsrVars.i16PfcVoltDiffPIOut0 = 200;
		
			}
			else if(IsrVars.i16PfcVoltDiffPIOut0 <= (-200))
			{
				IsrVars.i16PfcVoltDiffPIOut0 = -200;
		
			}

			CputoClaVar._i16PfcVoltDiffPIOut0 = IsrVars.i16PfcVoltDiffPIOut0;

		}
	
	}

//		if((IsrVars.u16PhaseloseFlagA==1)||(IsrVars.u16PhaseloseFlagB==1)||(IsrVars.u16PhaseloseFlagC==1)||(IsrVars.Over_Curr_Flag))
	if((IsrVars.u16PhaseloseFlagA==1)||(IsrVars.u16PhaseloseFlagB==1)||(IsrVars.u16PhaseloseFlagC==1))//||(IsrVars.Over_Curr_Flag))
	{
//  	GpioDataRegs.GPACLEAR.bit.GPIO6 = 1;
//		g_u16MdlStatus.bit.OFFSIGNAL = 1;
		mPFCfailOn();
		IsrVars.u16PhaseLoseClearFlag = 1;

		EPwm1Regs.AQCSFRC.all = 0x05;		//PWM1A,PWM1B force low
		EPwm2Regs.AQCSFRC.all = 0x05;		//PWM2A,PWM2B force low 
   		EPwm3Regs.AQCSFRC.all = 0x05;				
							
	}

	if((EPwm1Regs.TZFLG.bit.CBC)||(EPwm2Regs.TZFLG.bit.CBC)||(EPwm3Regs.TZFLG.bit.CBC))
	{
	
		EALLOW;
		EPwm1Regs.TZCLR.bit.CBC=1;
		EPwm2Regs.TZCLR.bit.CBC=1;
		EPwm3Regs.TZCLR.bit.CBC=1;
		EPwm1Regs.TZCLR.bit.DCAEVT2=1;
		EPwm2Regs.TZCLR.bit.DCAEVT2=1;
		EPwm3Regs.TZCLR.bit.DCAEVT2=1;
		EDIS;
	
	}
	//---------------------relay close timer start------------------------
/*	if(IsrVars.u16PfcMainTimer == 1)
	{
		if(IsrVars.u16RelayC == 1)
		{
			IsrVars.u16RelayCTimer ++;
			if(IsrVars.u16RelayCTimer >= TIME_ISR_4MS)//10us*8*50=4ms
			{
				IsrVars.u16RelayCTimer = 0;
				IsrVars.u16RelayCCloseflag = 1;
			
			}
		
		}
		if(IsrVars.u16RelayA == 1)
		{
			IsrVars.u16RelayATimer ++;
			if(IsrVars.u16RelayATimer >= TIME_ISR_4MS)
			{
				IsrVars.u16RelayATimer = 0;
				IsrVars.u16RelayACloseflag = 1;
			
			}
		
		}
	
	
	}
*/

	//---------------------read ram start------------------------
	if(IsrVars.u16PCtrl == 1)
	{
		
		if(IsrVars.u16PfcReadRamTimer >= IsrVars.u16PfcReadRamPoint)
		{
			*IsrVars.u16ReadVar0 = *IsrVars.u16PAddress0;
			*IsrVars.u16ReadVar1 = *IsrVars.u16PAddress1;
			IsrVars.u16ReadVar0 ++;
			IsrVars.u16ReadVar1 ++;
			IsrVars.u16PfcReadRamTimer = 0;
		}
    	if(IsrVars.u16ReadVar0 >= (unsigned int *)500)
		{
			IsrVars.u16ReadVar0 = (unsigned int *)0x0000;
			IsrVars.u16ReadVar1 = (unsigned int *)0x0200;
			IsrVars.u16PCtrl = 3;
		}
	}
	
	//AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1;
//	EPwm4Regs.ETCLR.bit.INT = 1;			// Clear INT flag for this timer
//	PieCtrlRegs.PIEACK.all = PIEACK_GROUP3;	// Acknowledge this int to receive more int from group 3
}

//===========================================================================
// No more.
//===========================================================================

