/*===========================================================================*
 * 
 *
 *  PRODUCT  :
 *
 * 
 *  PURPOSE  : DSP280x  main Functions.
 *				Running on TMS320LF28030                 
 *				External clock is 20MHz, PLL * 6/2 , CPU-Clock 60 MHz	      
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *   
 *	
 *----------------------------------------------------------------------------
 *  GLOBAL VARIABLES
 *    NAME                                    DESCRIPTION
 *         
 *      
 *----------------------------------------------------------------------------
 *  GLOBAL FUNCTIONS
 *    NAME                                    DESCRIPTION
 *    void vMtimerTreat(void)  
 *    
 *==========================================================================*/

#include "DSP280x_Device.h"		// DSP280x Headerfile Include File

/*****************************************************************************
*variables definition:these variables only can use in this file 														  
*****************************************************************************/
static UINT16	s_u16BaseTimer; 		// base timer 

/*****************************************************************************
*globle variables definition:these variables  can use in all of the files 														  
*****************************************************************************/
ubitintc g_u16RunFlag;  		//run flag of all the functions
//UINT16 g_u16QuickTimer;
UINT16 g_u16PfcQuickLoopTimer;
UINT16 g_u16DcQuickLoopTimer;
/*****************************************************************************
*functions declare:these functions only can use in this file                                    
*****************************************************************************/
//the main function
void main(void);

//Time base and timing treatment, every 5ms
void vMtimerTreat(void);				

/*****************************************************************************
 *FUNCTION: main()  
 *PURPOSE:  this function is the main procedure of the system 
 *INTPUT:         void
 *global vars:   void 
 *RETURN:
 *CALLS:
 *CALLED BY:
 *Author:
 *Date:     
 ****************************************************************************/
void main(void)
{
	//Clear all interrupt, initialize PIE vector table:Disable CPU interrupt 
	DINT;

	//ram initialize
	InitRAMPointer();

	//Disable CPU interrupts and clear all CPU interrupt flags
	IER = 0x0000;
	IFR = 0x0000;

	//Initialize PIE control registers:detail info in DSP280x_PieCtrl.c file
	InitPieCtrlPointer();

	//Initialize PIE vector table with pointers to the shell ISR  
	InitPieVectTablePointer();

	// This function Initial and  enables the PIE  interrupts
	vInitialInterrupts();

	MemCopyPointer(&BootRamfuncsLoadStart, &BootRamfuncsLoadEnd, 
				   &BootRamfuncsRunStart);
  	MemCopyPointer(&IsrRamfuncsLoadStart, &IsrRamfuncsLoadEnd, 
  	               &IsrRamfuncsRunStart);
	MemCopyPointer(&Cla1funcsLoadStart, &Cla1funcsLoadEnd, 
	               &Cla1funcsRunStart);
	// Initialize the address
	g_u16MdlAddr = 0;
	//g_u16MdlAddrBuff = 0;
     // Initialize the CLA registers
	EALLOW;
	Cla1Regs.MVECT1 = (Uint16) (&Cla1Task1 - &Cla1Prog_Start)*sizeof(Uint32);
	Cla1Regs.MVECT4 = (Uint16) (&Cla1Task4 - &Cla1Prog_Start)*sizeof(Uint32);
	Cla1Regs.MVECT7 = (Uint16) (&Cla1Task7 - &Cla1Prog_Start)*sizeof(Uint32);
	Cla1Regs.MVECT8 = (Uint16) (&Cla1Task8 - &Cla1Prog_Start)*sizeof(Uint32);

	// EPWM4 starts Task 4
	Cla1Regs.MPISRCSEL1.bit.PERINT4SEL = CLA_INT4_EPWM4INT; 

	// Map CLA program memory to the CLA
	Cla1Regs.MMEMCFG.bit.PROGE = 1;          

	// Enable IACK to start tasks via software
	Cla1Regs.MCTL.bit.IACKE = 1;             

	// Enable Task 8,7,4,1
	Cla1Regs.MIER.all = (M_INT8 | M_INT7 | M_INT4 | M_INT1);   
    EDIS;
    
  	// Force CLA task 8. 
	Cla1ForceTask8();

	// Initialize other periphereral:detail info in DSP280x_InitPeripherals.c
	InitPeripherals(); 

	//enable Watchdog
	EnableDogPointer();

	//variable initialization
 	vDataInit();

 	//limit variable and rectifier information initialization
 	vLimitInit();
	
	

	EnableInterrupts();
	
	for(;;)
	{

		vSstartCtrl();			// soft start control
		
		vAdcTreatment();		// AD sample and calculation
		
		vWarnCtrl();			// IO samp and control

		vGetSciData();			//SCI communication 

		vSendSciData();			//SCI communication 

		vMtimerTreat();			// main timer treatment
		
		vCircuitCal();			// volt,curr,power calculation 
		
	}
} 	

/*****************************************************************************
 *FUNCTION: vMtimerTreat()  
 *PURPOSE: Time base and timing treatment, every 5ms 
 *INPUT: void
 *global vars: g_u16RunFlag:run flag of  all functions
 *RETURN: void
 *CALLS: 
 *CALLED BY: main() 
 *Author:
 *Date:
 ****************************************************************************/
void vMtimerTreat(void)
{	
	// 5mS flag 
	if (h5msTimingGet)			
	{
		mClr5msTimFlag();
		//g_u16RunFlag.bit.LOADSHARE = 1;//
		// avoid watchdog reset, feed dog
		WatchDogKickPointer();
		
		//cumulate the base timer cnt
		s_u16BaseTimer++;
		g_u16SoftStartTimer++;
		g_u16PfcQuickLoopTimer++;
		g_u16DcQuickLoopTimer++;
			
		
		// 120mS calculation flag of volt/curr/power reference 
		if (s_u16BaseTimer % TIME_MT_120MS == 0)
		{
			g_u16RunFlag.bit.CAL = 1;
			vWriteE2PROMSIG();
		}

		// 10mS io samp & Ctrl Flag,and HVSD 16*5ms timing flag (for 
		//delay 50~150ms)
		if (s_u16BaseTimer % TIME_MT_10MS == 0)
		{
			g_u16RunFlag.bit.WARN = 1;
		}

		// 25mS ad samp & filter calculation flag 
		if (s_u16BaseTimer % TIME_MT_25MS == 0)
		{
			g_u16RunFlag.bit.ADC = 1;
		}
		//current led twinkle flag; zzc add 
		if(s_u16BaseTimer % TIME_MT_500MS == 0)
		{
		    g_u16RunFlag.bit.LIGHT = 1;
		}


	
/*		if(s_u16BaseTimer % TIME_MT_205MS == 0)
		{
		    g_u16RunFlag.bit.LOADSHARE = 1;
		}
*/
		//1 second timer for exiting voltage quick loop
		if((g_u16PfcQuickLoopTimer >= TIME_MT_1000MS)&&(g_u16DcQuickLoopTimer >= TIME_MT_1000MS))	//1 second timer for exiting voltage quick loop
		{			
			g_u16PfcQuickLoopTimer = TIME_MT_1000MS;
			g_u16DcQuickLoopTimer = TIME_MT_1000MS;
			IsrVars.u16PfcVpipara = 0;  	
		}

		//add for delay between relay on and pwm on, about 35ms		
		if(g_u16PfcSstDelayflag >= 1)	
		{
			g_u16PfcSstDelayflag ++;
			if(g_u16PfcSstDelayflag >= 7)
			{
				g_u16PfcSstDelayflag = 7;
			}
		}
		
	}
}
//===========================================================================
// No more.
//===========================================================================

