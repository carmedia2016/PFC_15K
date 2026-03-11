/*=============================================================================*
 *   
 *
 *  PRODUCT  :
 *
 *  FILENAME : epromdata.c
 *  PURPOSE  : read and write data from/into eeprom	      
 *  
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *    2009-12-10      A000           DSP               Created.   Pre-research 
 *	
 *============================================================================*/


#include "DSP280x_Device.h"		// DSP280x Headerfile Include File

/*******************************************************************************
*variables definition:these variables only can use in this file 														  
*******************************************************************************/
extern  ubitfloat g_fRdTemp;
extern  UINT16 g_u16I2CErrorType;
extern  UINT16 g_u16ReadEepromOk;
extern  UINT16 g_u16WriteNumber;
/*******************************************************************************
*globle variables definition:these variables  can use in all of the files 														  
*******************************************************************************/
unsigned int g_u16EpromRdAddr;
unsigned int g_u16EpromRdValue;

/*******************************************************************************
*functions declare:these functions only can use in this file                                    
*******************************************************************************/
// write float in some one address
void vWriteFloatDataSig(unsigned int u16Address, ubitfloat fTemp);

//Write Data to EEPROM,this function is defined in 'FlashBoot'
UINT16 uiI2caWriteData(unsigned int u16Address, ubitfloat fTemp);


UINT16 uiI2caWriteData1(unsigned int u16Address, ubitfloat fTemp);
UINT16 uiI2caWriteData2(unsigned int u16Address, ubitfloat fTemp);

//Read Data from EEPROM,this function is defined in 'FlashBoot'
UINT16 uiI2caReadData(unsigned int u16Address);
UINT16 uiI2caReadData1(unsigned int u16Address);
UINT16 uiI2caReadData2(unsigned int u16Address);

//read float in three address and verify,this function is defined in 'FlashBoot'
ubitfloat fReadFloatDataThree(unsigned int u16Address);
ubitfloat g_lq10IacProtectSys;
ubitfloat g_lq10VpfcAllSampSys;
ubitfloat g_lq10VpfcDnSampSys;
ubitfloat g_lq10VpfcUpSampSys;
ubitfloat g_lq10VpfcODnSampSys;
ubitfloat g_lq10VpfcOUpSampSys;
ubitfloat g_lq7IacaSampSysb;         
ubitfloat g_lq7IacbSampSysb;          
ubitfloat g_lq7IaccSampSysb;          
ubitfloat g_lq10IacaSampSysa;          
ubitfloat g_lq10IacbSampSysa;          
ubitfloat g_lq10IaccSampSysa;  
void  ReadE2prom(void);



/*******************************************************************************
 *Function name: vLimitInit
 *Description:   adjust parameters, rectifier operation parameters and 
 *               information initialization
 *input:         void 
 *global vars:    
 *output:        void 
 *CALLED BY:    main() 
 ******************************************************************************/
void vLimitInit(void)
{
	ubitfloat	ftemp1;
	ubitfloat	ubitfTmp;
	UINT16		u16CodeTmp;

	//enable eeprom write
	mWrEnable();

	g_u16WriteNumber = 0;
	g_u16MdlStatus.all = 0;
	g_u16EpromWr.all  = 0;

	ftemp1.lData = 0;

	/*mTest1SigHigh();

	DELAY_US(TIME5MS);					// delay 5ms, true test 11.4ms

	mTest1SigLow();*/

	if (uiI2caReadDataPointer(EEPROM_CHK_ADDR) == I2C_SUCCESS)
	{
		ftemp1.lData = g_fRdTemp.lData;
	}

	// avoid watchdog reset, feed dog
	WatchDogKickPointer();
	
	if (ftemp1.lData == EPROM_READY_LONG)
	{
		ReadE2prom();
	}
	else
	{
		ubitfTmp.intdata[0].id = EPROM_READY_UINT;
		ubitfTmp.intdata[1].id = EPROM_READY_UINT;

		u16CodeTmp = ucWriteFloatDataThree(EEPROM_CHK_ADDR,ubitfTmp);
		
		if (u16CodeTmp == NOVCOM)
		{
			u16CodeTmp = ucWriteFloatDataThree(EEPROM_CHK_ADDR,ubitfTmp);
		}

		WatchDogKickPointer();
		g_u16MdlCtrl.all = 0;
		g_u16MdlCtrl.bit.ACOFF =1; //set AC off before SCI success.
		        
       
		g_lq10AcabSampSysa.lData = VAC_A_SYSA_DF_VALUE;
		g_lq10AcabSampSysb.lData = VAC_A_SYSB_DF_VALUE;

		g_lq10AcbcSampSysa.lData = VAC_B_SYSA_DF_VALUE;
		g_lq10AcbcSampSysb.lData = VAC_B_SYSB_DF_VALUE;

		g_lq10AccaSampSysa.lData = VAC_C_SYSA_DF_VALUE;
		g_lq10AccaSampSysb.lData = VAC_C_SYSB_DF_VALUE;

		//postive current input current parameters		
		CputoClaVar._f32IacaSampSysa = 16384.0;			
		CputoClaVar._f32IacaSampSysb = 0;		

		CputoClaVar._f32IacbSampSysa = 16384.0;			
		CputoClaVar._f32IacbSampSysb = 0;		

		CputoClaVar._f32IaccSampSysa = 16384.0;			
		CputoClaVar._f32IaccSampSysb = 0;		
		//negtive current input current parameters
		CputoClaVar._f32IacaSampSysNa = 16384.0;			
		CputoClaVar._f32IacaSampSysNb = 0;		

		CputoClaVar._f32IacbSampSysNa = 16384.0;			
		CputoClaVar._f32IacbSampSysNb = 0;		

		CputoClaVar._f32IaccSampSysNa = 16384.0;			
		CputoClaVar._f32IaccSampSysNb = 0;	

		//postive current input current parameters
		IsrVars.i16IaSampSysA = (int)CputoClaVar._f32IacaSampSysa;			
		IsrVars.i16IaSampSysB = (int)CputoClaVar._f32IacaSampSysb;		

		IsrVars.i16IbSampSysA = (int)CputoClaVar._f32IacbSampSysa;			
		IsrVars.i16IbSampSysB = (int)CputoClaVar._f32IacbSampSysb;		

		IsrVars.i16IcSampSysA = (int)CputoClaVar._f32IaccSampSysa;			
		IsrVars.i16IcSampSysB = (int)CputoClaVar._f32IaccSampSysb;		
		//negtive current input current parameters
		IsrVars.i16IaSampSysNA = (int)CputoClaVar._f32IacaSampSysNa;			
		IsrVars.i16IaSampSysNB = (int)CputoClaVar._f32IacaSampSysNb;		

		IsrVars.i16IbSampSysNA = (int)CputoClaVar._f32IacbSampSysNa;			
		IsrVars.i16IbSampSysNB = (int)CputoClaVar._f32IacbSampSysNb;		

		IsrVars.i16IcSampSysNA = (int)CputoClaVar._f32IaccSampSysNa;			
		IsrVars.i16IcSampSysNB = (int)CputoClaVar._f32IaccSampSysNb;				

	} 
	
	mWrDisable();					//WP=1,disable write	
}


/*******************************************************************************
 *Function name: ReadE2prom
 *Description:   Read default Data from EEPROM
 *input:         void
 *global vars:   void 
 *output:        void
 *CALLED BY:    vLimitInit() 
 ******************************************************************************/
//#pragma CODE_SECTION(ReadE2prom,"FlashBoot");
void  ReadE2prom(void)
{
	
	ubitfloat	iq10temp1,iq10temp2;
	UINT16		u16CodeTmp;
//---------------------------------------------------------------------
	iq10temp1 = fReadFloatDataThreePointer(VAC_A_SYSA_ADDR);
	iq10temp1.fd = (iq10temp1.fd *1024.0);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(VAC_A_SYSB_ADDR);
	iq10temp2.fd = (iq10temp2.fd *1024.0);

	if (((iq10temp1.fd >= IQ10_VACA_SAM_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_VACA_SAM_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ10_VACA_SAM_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ10_VACA_SAM_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10AcabSampSysa.lData = (long)iq10temp1.fd; 
		g_lq10AcabSampSysb.lData = (long)iq10temp2.fd; 
	}
	else
	{
		g_lq10AcabSampSysa.lData = VAC_A_SYSA_DF_VALUE;
		g_lq10AcabSampSysb.lData = VAC_A_SYSB_DF_VALUE;
         
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}
	
	//---------------------------------------------------------------------
	iq10temp1 = fReadFloatDataThreePointer(VAC_B_SYSA_ADDR);
	iq10temp1.fd = (iq10temp1.fd *1024.0);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(VAC_B_SYSB_ADDR);
	iq10temp2.fd = (iq10temp2.fd *1024.0);

	if (((iq10temp1.fd >= IQ10_VACB_SAM_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_VACB_SAM_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ10_VACB_SAM_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ10_VACB_SAM_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10AcbcSampSysa.lData = (long)iq10temp1.fd; 
		g_lq10AcbcSampSysb.lData = (long)iq10temp2.fd; 
	}
	else
	{
		g_lq10AcbcSampSysa.lData = VAC_B_SYSA_DF_VALUE;
		g_lq10AcbcSampSysb.lData = VAC_B_SYSB_DF_VALUE;
         
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}

	//---------------------------------------------------------------------
	iq10temp1 = fReadFloatDataThreePointer(VAC_C_SYSA_ADDR);
	iq10temp1.fd = (iq10temp1.fd *1024.0);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(VAC_C_SYSB_ADDR);
	iq10temp2.fd = (iq10temp2.fd *1024.0);

	if (((iq10temp1.fd >= IQ10_VACC_SAM_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_VACC_SAM_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ10_VACC_SAM_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ10_VACC_SAM_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10AccaSampSysa.lData = (long)iq10temp1.fd; 
		g_lq10AccaSampSysb.lData = (long)iq10temp2.fd; 
	}
	else
	{
		g_lq10AccaSampSysa.lData = VAC_C_SYSA_DF_VALUE;
		g_lq10AccaSampSysb.lData = VAC_C_SYSB_DF_VALUE;
         
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}
	
	//---------------------------------------------------------------------
	iq10temp1 = fReadFloatDataThreePointer(IAC_A_SYSA_ADDR);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(IAC_A_SYSB_ADDR);
	
	if (((iq10temp1.fd >= IQ10_IAC_CON_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_IAC_CON_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ0_IAC_CON_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ0_IAC_CON_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		CputoClaVar._f32IacaSampSysa = (float)(iq10temp1.fd * 16); 
		CputoClaVar._f32IacaSampSysb = iq10temp2.fd; 
//		CputoClaVar._f32IacaSampSysa = ((float32)(g_lq10IacaSampSysa.lData))* 0.0009765625;
//		CputoClaVar._f32IacaSampSysb = ((float32)(g_lq7IacaSampSysb.lData))* 0.0078125;
	}
	else
	{
		CputoClaVar._f32IacaSampSysa=16384.0;			
		CputoClaVar._f32IacaSampSysb=0;		
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}
	
	//---------------------------------------------------------------------
	iq10temp1 = fReadFloatDataThreePointer(IAC_B_SYSA_ADDR);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(IAC_B_SYSB_ADDR);

	if (((iq10temp1.fd >= IQ10_IAC_CON_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_IAC_CON_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ0_IAC_CON_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ0_IAC_CON_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		CputoClaVar._f32IacbSampSysa = (float)(iq10temp1.fd * 16); 
		CputoClaVar._f32IacbSampSysb = iq10temp2.fd; 
//		CputoClaVar._f32IacbSampSysa = ((float32)(g_lq10IacbSampSysa.lData)) * 0.0009765625;
//		CputoClaVar._f32IacbSampSysb = ((float32)(g_lq7IacbSampSysb.lData)) * 0.0078125;
	}
	else
	{
		CputoClaVar._f32IacbSampSysa=16384.0;		
		CputoClaVar._f32IacbSampSysb=0;	
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}
	
	//---------------------------------------------------------------------
	iq10temp1 = fReadFloatDataThreePointer(IAC_C_SYSA_ADDR);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(IAC_C_SYSB_ADDR);
	
	if (((iq10temp1.fd >= IQ10_IAC_CON_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_IAC_CON_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ0_IAC_CON_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ0_IAC_CON_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		CputoClaVar._f32IaccSampSysa = (float)(iq10temp1.fd * 16); 
		CputoClaVar._f32IaccSampSysb = iq10temp2.fd; 
//		CputoClaVar._f32IacaSampSysa = ((float32)(g_lq10IacaSampSysa.lData))* 0.0009765625;
//		CputoClaVar._f32IacaSampSysb = ((float32)(g_lq7IacaSampSysb.lData))* 0.0078125;
	}
	else
	{
		CputoClaVar._f32IaccSampSysa=16384.0;			
		CputoClaVar._f32IaccSampSysb=0;		
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}
	
	//---------------------------------------------------------------------
	iq10temp1 = fReadFloatDataThreePointer(IAC_NA_SYSA_ADDR);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(IAC_NA_SYSB_ADDR);

	if (((iq10temp1.fd >= IQ10_IAC_CON_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_IAC_CON_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ0_IAC_CON_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ0_IAC_CON_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		CputoClaVar._f32IacaSampSysNa = (float)(iq10temp1.fd * 16); 
		CputoClaVar._f32IacaSampSysNb = iq10temp2.fd; 
//		CputoClaVar._f32IacaSampSysa = ((float32)(g_lq10IacbSampSysa.lData)) * 0.0009765625;
//		CputoClaVar._f32IacaSampSysb = ((float32)(g_lq7IacbSampSysb.lData)) * 0.0078125;
	}
	else
	{
		CputoClaVar._f32IacaSampSysNa=16384.0;		
		CputoClaVar._f32IacaSampSysNb=0;	
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}
	
	//---------------------------------------------------------------------
	iq10temp1 = fReadFloatDataThreePointer(IAC_NB_SYSA_ADDR);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(IAC_NB_SYSB_ADDR);

	if (((iq10temp1.fd >= IQ10_IAC_CON_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_IAC_CON_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ0_IAC_CON_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ0_IAC_CON_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		CputoClaVar._f32IacbSampSysNa = (float)(iq10temp1.fd * 16); 
		CputoClaVar._f32IacbSampSysNb = iq10temp2.fd; 
//		CputoClaVar._f32IaccSampSysa = ((float32)(g_lq10IaccSampSysa.lData))* 0.0009765625;
//		CputoClaVar._f32IaccSampSysb = ((float32)(g_lq7IaccSampSysb.lData))* 0.0078125;
	}
	else
	{
		CputoClaVar._f32IacbSampSysNa=16384.0;			
		CputoClaVar._f32IacbSampSysNb=0;		
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}

	iq10temp1 = fReadFloatDataThreePointer(IAC_NC_SYSA_ADDR);
	u16CodeTmp = g_u16ReadEepromOk;
	iq10temp2 = fReadFloatDataThreePointer(IAC_NC_SYSB_ADDR);

	if (((iq10temp1.fd >= IQ10_IAC_CON_SYSA_LIMDN) 
		&& (iq10temp1.fd <= IQ10_IAC_CON_SYSA_LIMUP)
		&& (iq10temp2.fd >= IQ0_IAC_CON_SYSB_LIMDN)
		&& (iq10temp2.fd <= IQ0_IAC_CON_SYSB_LIMUP))
		&& (u16CodeTmp == READ_E2PROM_SUCCESS) 
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		CputoClaVar._f32IaccSampSysNa = (float)(iq10temp1.fd * 16); 
		CputoClaVar._f32IaccSampSysNb = iq10temp2.fd; 
//		CputoClaVar._f32IaccSampSysa = ((float32)(g_lq10IaccSampSysa.lData))* 0.0009765625;
//		CputoClaVar._f32IaccSampSysb = ((float32)(g_lq7IaccSampSysb.lData))* 0.0078125;
	}
	else
	{
		CputoClaVar._f32IaccSampSysNa=16384.0;			
		CputoClaVar._f32IaccSampSysNb=0;		
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}

	//--------------------------pfc ALL sample---------------------------------
/*	iq10temp1 = fReadFloatDataThreePointer(VPFC_ALL_SAM_ADDR);

	if ((iq10temp1.lData >= IQ10_VPFC_SAM_SYS_LIMDN) 
		&& (iq10temp1.lData <= IQ10_VPFC_SAM_SYS_LIMUP)
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10VpfcAllSampSys.lData = iq10temp1.lData; 
	}
	else
	{
		g_lq10VpfcAllSampSys.lData = VPFC_SAM_SYS_DF_VALUE; 
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}
*/
	//--------------------------pfc ALL ctrl---------------------------------
	/*iq10temp1 = fReadFloatDataThreePointer(VPFC_ALL_CTRL_ADDR);

	if ((iq10temp1.lData >= IQ10_VPFC_SAM_SYS_LIMDN) 
		&& (iq10temp1.lData <= IQ10_VPFC_SAM_SYS_LIMUP)
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10VpfcAllCtrlSys.lData = iq10temp1.lData; 
	}
	else
	{
		g_lq10VpfcAllCtrlSys.lData = VPFC_SAM_SYS_DF_VALUE; 
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}*/

	//--------------------------pfc UP sample---------------------------
/*	iq10temp1 = fReadFloatDataThreePointer(VPFC_UP_SAM_ADDR);

	if ((iq10temp1.lData >= IQ10_VPFC_SAM_SYS_LIMDN) 
		&& (iq10temp1.lData <= IQ10_VPFC_SAM_SYS_LIMUP)
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10VpfcUpSampSys.lData = iq10temp1.lData; 
		IsrVars.u16PfcVpCalk =  (UINT16)(g_lq10VpfcUpSampSys.lData);
	}
	else
	{
		g_lq10VpfcUpSampSys.lData = VPFC_SAM_SYS_DF_VALUE; 
		IsrVars.u16PfcVpCalk =  (UINT16)(g_lq10VpfcUpSampSys.lData);
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}

	//--------------------------pfc UP ctrl----------------------------
	iq10temp1 = fReadFloatDataThreePointer(VPFC_UP_CTRL_ADDR);

	if ((iq10temp1.lData >= IQ10_VPFC_SAM_SYS_LIMDN) 
		&& (iq10temp1.lData <= IQ10_VPFC_SAM_SYS_LIMUP)
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10VpfcOUpSampSys.lData = iq10temp1.lData; 
		IsrVars.u16PfcOVpCalk =  (UINT16)(g_lq10VpfcOUpSampSys.lData);
	}
	else
	{
		g_lq10VpfcOUpSampSys.lData = VPFC_SAM_SYS_DF_VALUE; 
		IsrVars.u16PfcOVpCalk =  (UINT16)(g_lq10VpfcOUpSampSys.lData); 
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}

	//--------------------------pfc DN sample-----------------------------
	iq10temp1 = fReadFloatDataThreePointer(VPFC_DN_SAM_ADDR);

	if ((iq10temp1.lData >= IQ10_VPFC_SAM_SYS_LIMDN) 
		&& (iq10temp1.lData <= IQ10_VPFC_SAM_SYS_LIMUP)
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10VpfcDnSampSys.lData = iq10temp1.lData; 
		IsrVars.u16PfcVnCalk = (UINT16)(g_lq10VpfcDnSampSys.lData);
	}
	else
	{
		g_lq10VpfcDnSampSys.lData = VPFC_SAM_SYS_DF_VALUE; 
		IsrVars.u16PfcVnCalk = (UINT16)(g_lq10VpfcDnSampSys.lData);
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}

	//--------------------------pfc DN ctrl-------------------------------
	iq10temp1 = fReadFloatDataThreePointer(VPFC_DN_CTRL_ADDR);

	if ((iq10temp1.lData >= IQ10_VPFC_SAM_SYS_LIMDN) 
		&& (iq10temp1.lData <= IQ10_VPFC_SAM_SYS_LIMUP)
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10VpfcODnSampSys.lData = iq10temp1.lData; 
		IsrVars.u16PfcOVnCalk = (UINT16)(g_lq10VpfcODnSampSys.lData); 
	}
	else
	{
		g_lq10VpfcODnSampSys.lData = VPFC_SAM_SYS_DF_VALUE; 
		IsrVars.u16PfcOVnCalk = (UINT16)(g_lq10VpfcODnSampSys.lData); 
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}

	//--------------------------Ac Current limt ctrl-----------------------
	iq10temp1 = fReadFloatDataThreePointer(IAC_PRO_SYS_ADDR);

	if ((iq10temp1.lData >= IQ10_IAC_LIM_DN) 
		&& (iq10temp1.lData <= IQ10_IAC_LIM_UP)
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10IacProtectSys.lData = iq10temp1.lData; 
	}
	else
	{
		g_lq10IacProtectSys.lData = IAC_PRO_SYS_DF_VALUE; 
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}

	//--------------------------Ac Current limt ctrl-----------------------
	iq10temp1 = fReadFloatDataThreePointer(IDC_MAX_SYS_ADDR);

	if ((iq10temp1.lData >= IQ10_IDC_MAX_DN) 
		&& (iq10temp1.lData <= IQ10_IDC_MAX_UP)
		&& (g_u16ReadEepromOk == READ_E2PROM_SUCCESS))
	{
		g_lq10DcCurrMaxSys.lData = iq10temp1.lData; 
	}
	else
	{
		g_lq10DcCurrMaxSys.lData = IDC_MAX_SYS_DF_VALUE; 
		//g_u16MdlStatus.bit.CALIBRFAIL = CALIBR_FAIL;
	}
	//----------------------------------------------------------------------
	//iq10temp1 = fReadFloatDataThreePointer(VERSION_NO_ADDR);
	//g_u16VersionNoHw = iq10temp1.intdata[1].id;
*/
	//----------------------------------------------------------------------
	//postive current input current parameters
	IsrVars.i16IaSampSysA = (int)CputoClaVar._f32IacaSampSysa;			
	IsrVars.i16IaSampSysB = (int)CputoClaVar._f32IacaSampSysb;		

	IsrVars.i16IbSampSysA = (int)CputoClaVar._f32IacbSampSysa;			
	IsrVars.i16IbSampSysB = (int)CputoClaVar._f32IacbSampSysb;		

	IsrVars.i16IcSampSysA = (int)CputoClaVar._f32IaccSampSysa;			
	IsrVars.i16IcSampSysB = (int)CputoClaVar._f32IaccSampSysb;		
	//negtive current input current parameters
	IsrVars.i16IaSampSysNA = (int)CputoClaVar._f32IacaSampSysNa;			
	IsrVars.i16IaSampSysNB = (int)CputoClaVar._f32IacaSampSysNb;		

	IsrVars.i16IbSampSysNA = (int)CputoClaVar._f32IacbSampSysNa;			
	IsrVars.i16IbSampSysNB = (int)CputoClaVar._f32IacbSampSysNb;		

	IsrVars.i16IcSampSysNA = (int)CputoClaVar._f32IaccSampSysNa;			
	IsrVars.i16IcSampSysNB = (int)CputoClaVar._f32IaccSampSysNb;	

}


/*******************************************************************************
 *Function name: uiI2caWriteData
 *Description:   Write Data to EEPROM
 *input:         u16Address:eeprom address
 *               fTemp: the data that will be write to the eeprom address
 *global vars:   void 
 *output:        I2C_STP_NOT_READY_ERROR, I2C_BUS_BUSY_ERROR,I2C_SUCCESS
 *CALLED BY:    ucWriteFloatDataThree();fReadFloatDataThree();
 *              vWriteFloatDataSig(); 
 ******************************************************************************/
#pragma CODE_SECTION(uiI2caWriteData,"FlashBoot");
UINT16 uiI2caWriteData(UINT16 u16Address, ubitfloat fTemp)
{

	UINT16 u16CodeMsg1;
	 
//    WatchDogKickPointer();

	u16CodeMsg1 = uiI2caWriteData1Pointer(u16Address, fTemp);

	DELAY_US(TIME5MS);

//	WatchDogKickPointer();

	u16CodeMsg1 = u16CodeMsg1 | uiI2caWriteData2Pointer(u16Address, fTemp);

	 
	return u16CodeMsg1; 
}


#pragma CODE_SECTION(uiI2caWriteData1,"FlashBoot");
UINT16 uiI2caWriteData1(UINT16 u16Address, ubitfloat fTemp)
{
	UINT16 u16Count;
	
	// Wait until the STP bit is cleared from any previous master communication.
	// Clearing of this bit by the module is delayed after the SCD bit is set. 
	// If this bit is not checked prior to initiating a new message, the I2C 
	// could get confused.
	u16Count = 0;

	while (I2caRegs.I2CMDR.bit.STP == 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if (u16Count > 6000)
		{
			g_u16I2CErrorType = I2C_ERROR;
			return I2C_STP_NOT_READY_ERROR;
		} 
	}

	// Setup slave address
	I2caRegs.I2CSAR = (UINT16)(((u16Address >> 8) & 0x0007) | 0x0050);
	
	// Check if bus busy
/*	if (I2caRegs.I2CSTR.bit.BB == 1)
	{
		return I2C_BUS_BUSY_ERROR;
	}
*/
	// Check if bus busy， if the busy time is more than 100ms, release the IIC bus
	u16Count = 0;

	while(I2caRegs.I2CSTR.bit.BB == 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if(u16Count > 6000)
		{
			I2caRegs.I2CMDR.bit.IRS = 0;
			I2caRegs.I2CSTR.bit.BB=1;//Note the setting this bit to 1 will clear it
			I2caRegs.I2CMDR.bit.IRS = 1;
			return I2C_BUS_BUSY_ERROR;
		} 
	}

	// Setup number of bytes to send: MsgBuffer + Address
	//I2caRegs.I2CCNT = 5;
	 I2caRegs.I2CCNT = 3;

	// Setup data to send
	I2caRegs.I2CDXR = (UINT16)(u16Address & 0x00ff);
	
	I2caRegs.I2CDXR = fTemp.intdata[0].bitdata.highchar;
	I2caRegs.I2CDXR = fTemp.intdata[0].bitdata.lowchar;
	
	//I2caRegs.I2CDXR = fTemp.intdata[1].bitdata.highchar;
	//I2caRegs.I2CDXR = fTemp.intdata[1].bitdata.lowchar;

	// Send start as master transmitter
	I2caRegs.I2CMDR.all = 0x6E20;
	
	return I2C_SUCCESS;   
}

#pragma CODE_SECTION(uiI2caWriteData2,"FlashBoot");
UINT16 uiI2caWriteData2(UINT16 u16Address, ubitfloat fTemp)
{
	UINT16 u16Count;
	
	// Wait until the STP bit is cleared from any previous master communication.
	// Clearing of this bit by the module is delayed after the SCD bit is set. 
	// If this bit is not checked prior to initiating a new message, the I2C 
	// could get confused.
	u16Count = 0;

	while (I2caRegs.I2CMDR.bit.STP == 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if (u16Count > 6000)
		{
			g_u16I2CErrorType = I2C_ERROR;
			return I2C_STP_NOT_READY_ERROR;
		} 
	}

	// Setup slave address
	I2caRegs.I2CSAR = (UINT16)(((u16Address >> 8) & 0x0007) | 0x0050);
	
	// Check if bus busy
/*	if (I2caRegs.I2CSTR.bit.BB == 1)
	{
		return I2C_BUS_BUSY_ERROR;
	}
*/
	u16Count = 0;

	// Check if bus busy， if the busy time is more than 100ms, release the IIC bus
	while(I2caRegs.I2CSTR.bit.BB == 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if(u16Count > 6000)
		{
			I2caRegs.I2CMDR.bit.IRS = 0;
			I2caRegs.I2CSTR.bit.BB=1;//Note the setting this bit to 1 will clear it
			I2caRegs.I2CMDR.bit.IRS = 1;
			return I2C_BUS_BUSY_ERROR;
		} 
	}

	// Setup number of bytes to send: MsgBuffer + Address
	//I2caRegs.I2CCNT = 5;
	 I2caRegs.I2CCNT = 3;

	// Setup data to send
	I2caRegs.I2CDXR = (UINT16)((u16Address + 2) & 0x00ff);
	
	//I2caRegs.I2CDXR = fTemp.intdata[0].bitdata.highchar;
	//I2caRegs.I2CDXR = fTemp.intdata[0].bitdata.lowchar;
	
	I2caRegs.I2CDXR = fTemp.intdata[1].bitdata.highchar;
	I2caRegs.I2CDXR = fTemp.intdata[1].bitdata.lowchar;

	// Send start as master transmitter
	I2caRegs.I2CMDR.all = 0x6E20;
	
	return I2C_SUCCESS;   
}



/*******************************************************************************
 *Function name: uiI2caReadData
 *Description:   Read Data from EEPROM
 *input:         u16Address:eeprom address
 *global vars:   void 
 *output:        I2C_STP_NOT_READY_ERROR, I2C_BUS_BUSY_ERROR,I2C_ERROR
 *CALLED BY:    ucWriteFloatDataThree();fReadFloatDataThree();
 *              vWriteFloatDataSig(); 
 ******************************************************************************/
#pragma CODE_SECTION(uiI2caReadData,"FlashBoot");
UINT16 uiI2caReadData(UINT16 u16Address)
{
	
	UINT16	u16CodeMsg2;

//	 WatchDogKickPointer();

	 u16CodeMsg2 = uiI2caReadData1Pointer(u16Address);

	 //DELAY_US(TIME5MS);

//	 WatchDogKickPointer();

	 u16CodeMsg2 = u16CodeMsg2 | uiI2caReadData2Pointer(u16Address);

	  return u16CodeMsg2; 
     
}

#pragma CODE_SECTION(uiI2caReadData1,"FlashBoot");
UINT16 uiI2caReadData1(UINT16 u16Address)
{
	UINT16	i,u16Count,au16RdMsgBuffer[4];	//8bits EEPROM data

	u16Count = 0;

	while (I2caRegs.I2CMDR.bit.STP == 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if(u16Count > 6000)
		{
			g_u16I2CErrorType = I2C_ERROR;
			return I2C_STP_NOT_READY_ERROR;
		} 
	}

	I2caRegs.I2CSAR = (UINT16)(((u16Address >> 8) & 0x0007)| 0x0050);

	// Check if bus busy
/*	if (I2caRegs.I2CSTR.bit.BB == 1)
	{
		return I2C_BUS_BUSY_ERROR;
	}
*/
	u16Count = 0;

	// Check if bus busy， if the busy time is more than 100ms, release the IIC bus
	while(I2caRegs.I2CSTR.bit.BB == 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if(u16Count > 6000)
		{
			I2caRegs.I2CMDR.bit.IRS = 0;
			I2caRegs.I2CSTR.bit.BB=1;//Note the setting this bit to 1 will clear it
			I2caRegs.I2CMDR.bit.IRS = 1;
			return I2C_BUS_BUSY_ERROR;
		} 
	}

	I2caRegs.I2CCNT = 1;
	I2caRegs.I2CDXR = (UINT16)(u16Address & 0x00ff);
	I2caRegs.I2CMDR.all = 0x6620;		// Send data to setup EEPROM address
	I2caRegs.I2CSTR.bit.SCD=1;

	DELAY_US(TIME5MS);//与旧架构保持一致

	u16Count = 0;

	while (I2caRegs.I2CSTR.bit.ARDY!=1)
	{
		WatchDogKickPointer();
		u16Count ++ ;

		if(u16Count > 4000)				// on GZ test, is 173, about 0.95ms
		{
			g_u16I2CErrorType = I2C_ERROR;
			return I2C_ERROR;
		}

	}

	u16Count = 0;
	I2caRegs.I2CCNT = 2;
	I2caRegs.I2CMDR.all = 0x6C20;		// Send data to setup EEPROM address

	while (I2caRegs.I2CSTR.bit.SCD != 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if(u16Count > 6000)				//on GZ test, is 298,  about 1.4ms
		{
			g_u16I2CErrorType = I2C_ERROR;
			return I2C_ERROR;
		}
	}

	for (i = 0; i < 2; i++)
	{
		au16RdMsgBuffer[i] = I2caRegs.I2CDRR;
	}
   
	g_fRdTemp.intdata[0].bitdata.highchar = au16RdMsgBuffer[0]&0x00ff;
	g_fRdTemp.intdata[0].bitdata.lowchar = au16RdMsgBuffer[1]&0x00ff;
	//g_fRdTemp.intdata[1].bitdata.highchar = au16RdMsgBuffer[2]&0x00ff;
	//g_fRdTemp.intdata[1].bitdata.lowchar = au16RdMsgBuffer[3]&0x00ff;
	
	return I2C_SUCCESS;
}

#pragma CODE_SECTION(uiI2caReadData2,"FlashBoot");
UINT16 uiI2caReadData2 (UINT16 u16Address)
{
	UINT16	i,u16Count,au16RdMsgBuffer[4];	//8bits EEPROM data

	u16Count = 0;

	while (I2caRegs.I2CMDR.bit.STP == 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if(u16Count > 6000)
		{
			g_u16I2CErrorType = I2C_ERROR;
			return I2C_STP_NOT_READY_ERROR;
		} 
	}

	I2caRegs.I2CSAR = (UINT16)(((u16Address >> 8) & 0x0007)| 0x0050);

	// Check if bus busy
/*	if (I2caRegs.I2CSTR.bit.BB == 1)
	{
		return I2C_BUS_BUSY_ERROR;
	}
*/
	u16Count = 0;

	// Check if bus busy， if the busy time is more than 100ms, release the IIC bus
	while(I2caRegs.I2CSTR.bit.BB == 1)
	{
			WatchDogKickPointer();
			u16Count ++ ;
			if(u16Count > 6000)
			{
				I2caRegs.I2CMDR.bit.IRS = 0;
				I2caRegs.I2CSTR.bit.BB=1;//Note the setting this bit to 1 will clear it
				I2caRegs.I2CMDR.bit.IRS = 1;
				return I2C_BUS_BUSY_ERROR;
			} 
	}

	I2caRegs.I2CCNT = 1;
	I2caRegs.I2CDXR = (UINT16)((u16Address + 2) & 0x00ff);
	I2caRegs.I2CMDR.all = 0x6620;		// Send data to setup EEPROM address
	I2caRegs.I2CSTR.bit.SCD=1;

	u16Count = 0;

	while (I2caRegs.I2CSTR.bit.ARDY!=1)
	{
		WatchDogKickPointer();
		u16Count ++ ;

		if(u16Count > 4000)				// on GZ test, is 173, about 0.95ms
		{
			g_u16I2CErrorType = I2C_ERROR;
			return I2C_ERROR;
		}

	}

	u16Count = 0;
	I2caRegs.I2CCNT = 2;
	I2caRegs.I2CMDR.all = 0x6C20;		// Send data to setup EEPROM address

	while (I2caRegs.I2CSTR.bit.SCD != 1)
	{
		WatchDogKickPointer();
		u16Count ++ ;
		if(u16Count > 6000)				//on GZ test, is 298,  about 1.4ms
		{
			g_u16I2CErrorType = I2C_ERROR;
			return I2C_ERROR;
		}
	}

	for (i = 0; i < 2; i++)
	{
		au16RdMsgBuffer[i] = I2caRegs.I2CDRR;
	}
   
	//g_fRdTemp.intdata[0].bitdata.highchar = au16RdMsgBuffer[0]&0x00ff;
	//g_fRdTemp.intdata[0].bitdata.lowchar = au16RdMsgBuffer[1]&0x00ff;
	g_fRdTemp.intdata[1].bitdata.highchar = au16RdMsgBuffer[0]&0x00ff;
	g_fRdTemp.intdata[1].bitdata.lowchar = au16RdMsgBuffer[1]&0x00ff;
	
	return I2C_SUCCESS;
}

/*******************************************************************************
 *Function name: ucWriteFloatDataThree
 *Description:   write float in three address and verify
 *input:         u16Address:eeprom address
 *               fTemp: the data that will be write to the eeprom address
 *global vars:   void 
 *output:        RECOK,NOVCOM
 *CALLED BY:    vLimitInit();sRmpProtocol();
 ******************************************************************************/

UINT16 ucWriteFloatDataThree(UINT16 u16Address, ubitfloat fTemp)
{
	UINT16 u16CodeMsg,i;
	ubitfloat  ubitfData;

	ubitfData.lData = fTemp.lData;
	
	mWrEnable();			//WP=0,enable write

//	WatchDogKickPointer();

	u16CodeMsg = I2C_SUCCESS;

	for (i=0; i<3; i++)
	{
		u16CodeMsg = u16CodeMsg
			| uiI2caWriteDataPointer(u16Address + (i << 8), ubitfData);

		DELAY_US(TIME5MS);					// delay 5ms, true test 11.4ms

		if (uiI2caReadDataPointer(u16Address + (i << 8)) == I2C_SUCCESS)
		{
			if (ubitfData.lData != g_fRdTemp.lData)
			{
				u16CodeMsg = I2C_ERROR;
			}
		}
		else
		{
			u16CodeMsg = I2C_ERROR;
		}
	}

	mWrDisable();			//WP=1,disable write
	
	if (u16CodeMsg == I2C_SUCCESS)
	{
		return	RECOK;						// success
	}
	else
	{
		return	NOVCOM;						// fail
	}
}

/*******************************************************************************
 *Function name: fReadFloatDataThree
 *Description:   read float in three address and verify
 *input:         u16Address:eeprom address
 *global vars:   void 
 *output:        ftemp1: the data that will be write to the eeprom address
 *CALLED BY:    vLimitInit()
 ******************************************************************************/
#pragma CODE_SECTION(fReadFloatDataThree,"FlashBoot");
ubitfloat fReadFloatDataThree(unsigned int u16Address)
{
	ubitfloat ubitfTmp,ftemp1,ftemp2,ftemp3;

	g_u16ReadEepromOk = 0;
	ftemp1.lData = 0x1111;
	ftemp2.lData = 0x2222;
	ftemp3.lData = 0x3333;

//	WatchDogKickPointer();

	//DELAY_US(TIME5MS);				// delay 5ms
	
	if (uiI2caReadDataPointer(u16Address) == I2C_SUCCESS)
	{
		ftemp1.lData = g_fRdTemp.lData;
	}
	
	if (uiI2caReadDataPointer(u16Address + 256) == I2C_SUCCESS)
	{
		ftemp2.lData = g_fRdTemp.lData;
	}

	if (uiI2caReadDataPointer(u16Address + 512) == I2C_SUCCESS)
	{
		ftemp3.lData = g_fRdTemp.lData;
	}
   
	if ((ftemp1.lData == ftemp2.lData) && (ftemp1.lData == ftemp3.lData))
	{
		return ftemp1;
	}
	else if ((ftemp1.lData == ftemp2.lData) && (ftemp1.lData != ftemp3.lData))
	{
		ubitfTmp.lData = ftemp1.lData;

		if (uiI2caWriteDataPointer(u16Address + 512, ubitfTmp) != I2C_SUCCESS)
		{
			g_u16ReadEepromOk = 1;
		}

		DELAY_US(TIME5MS);					// delay 5ms
		return ftemp1;
	}
	else if ((ftemp1.lData != ftemp2.lData) && (ftemp2.lData == ftemp3.lData))
	{
		ubitfTmp.lData = ftemp2.lData;

		if (uiI2caWriteDataPointer(u16Address, ubitfTmp) != I2C_SUCCESS)
		{
			g_u16ReadEepromOk = 1;
		}

		DELAY_US(TIME5MS);					// delay 5ms
		return ftemp2;    	
	}
	else if ((ftemp1.lData == ftemp3.lData) && (ftemp1.lData != ftemp2.lData))
	{
		ubitfTmp.lData = ftemp1.lData;

		if (uiI2caWriteDataPointer(u16Address + 256, ubitfTmp) != I2C_SUCCESS)
		{
			g_u16ReadEepromOk = 1;
		}

		DELAY_US(TIME5MS);					// delay 5ms
		return ftemp1;    	
	}
	else
	{
		g_u16ReadEepromOk = 1;
		return ftemp1;
	}
	

	//return ftemp1;

}

/*******************************************************************************
 *Function name: vWriteE2PROMSIG
 *Description:   the treatment of float write needed in the process of 
 *input:         communication u16Address:eeprom address
 *global vars:   void 
 *output:        void
 *CALLED BY:    vMtimerTreat()
 ******************************************************************************/
void	vWriteE2PROMSIG(void)
{
	ubitfloat ftempa;
//	g_lq10EpromWrValue;

//---------------------------------------------------------------	
//eeprom flag clear:	
	if (g_u16EpromWr.all)
	{
	    //---------------------------------------------------------------	
	    //input a phase voltage adjust coefficient a:
		if(g_u16EpromWr.bit.VOLTABSYSA)
		{
			vWriteFloatDataSig (VAC_A_SYSA_ADDR,g_lq0AcabSampSysa);//input ab line voltage adjust coefficient a;
			if(g_u16WriteNumber == 0)//write data flag; 0: finish; 1: 1st; 2: 2nd; 3: 3rd;
			{
				g_u16EpromWr.bit.VOLTABSYSA = 0;
			}
		} 
	    //---------------------------------------------------------------	
	    //input a phase voltage adjust coefficient b:
		else if(g_u16EpromWr.bit.VOLTABSYSB)
		{
			vWriteFloatDataSig (VAC_A_SYSB_ADDR,g_lq0AcabSampSysb);
			if(g_u16WriteNumber == 0)
			{
				g_u16EpromWr.bit.VOLTABSYSB = 0;
			}				
		}
	    //---------------------------------------------------------------	
	    //input b phase voltage adjust coefficient a:
		else if(g_u16EpromWr.bit.VOLTBCSYSA)
		{
			vWriteFloatDataSig (VAC_B_SYSA_ADDR,g_lq0AcbcSampSysa);
			if(g_u16WriteNumber == 0)
			{
				g_u16EpromWr.bit.VOLTBCSYSA = 0;
			} 			       
		}
	    //---------------------------------------------------------------	
	    //input b phase voltage adjust coefficient b:
		else if(g_u16EpromWr.bit.VOLTBCSYSB)
		{
			vWriteFloatDataSig(VAC_B_SYSB_ADDR,g_lq0AcbcSampSysb);
			if(g_u16WriteNumber == 0)
			{
				g_u16EpromWr.bit.VOLTBCSYSB = 0;
			}
		}
	    //---------------------------------------------------------------	
	    //input c phase voltage adjust coefficient a:
		else if(g_u16EpromWr.bit.VOLTCASYSA)
		{
			vWriteFloatDataSig(VAC_C_SYSA_ADDR,g_lq0AccaSampSysa);
			if(g_u16WriteNumber == 0)
			{
				g_u16EpromWr.bit.VOLTCASYSA = 0;
			}
		}
	    //---------------------------------------------------------------	
	    //input c phase voltage adjust coefficient b:
		else if(g_u16EpromWr.bit.VOLTCASYSB)
		{
			vWriteFloatDataSig(VAC_C_SYSB_ADDR,g_lq0AccaSampSysb);
			if(g_u16WriteNumber == 0)
			{
				g_u16EpromWr.bit.VOLTCASYSB = 0;
			}
		}

		//---------------------------------------------------------------
		//eeprom write address and containt:
		else if(g_u16EpromWr.bit.WRITEFLAG)
		{
			//---------------------------------------------------------------	
			if((g_u16EpromWrAddr == VAC_A_SYSA_ADDR) || (g_u16EpromWrAddr == VAC_B_SYSA_ADDR)
			 || (g_u16EpromWrAddr == VAC_C_SYSA_ADDR))
			{
        		ftempa.fd =(float)( g_lq10EpromWrValue.lData * 0.0009765625);
        		vWriteFloatDataSig(g_u16EpromWrAddr,ftempa);
       			if(g_u16WriteNumber == 0)
				{
					g_u16EpromWr.bit.WRITEFLAG = 0;
				}
			}
			//---------------------------------------------------------------	
			else if((g_u16EpromWrAddr == IAC_A_SYSA_ADDR) || (g_u16EpromWrAddr == IAC_B_SYSA_ADDR)
			 || (g_u16EpromWrAddr == IAC_C_SYSA_ADDR) || (g_u16EpromWrAddr == IAC_NA_SYSA_ADDR)
			 || (g_u16EpromWrAddr == IAC_NB_SYSA_ADDR) || (g_u16EpromWrAddr == IAC_NC_SYSA_ADDR))

			{
				ftempa.fd = (float)(g_lq10EpromWrValue.lData);
        	//	vWriteFloatDataSig(g_u16EpromWrAddr,g_lq10EpromWrValue);//>>10
				vWriteFloatDataSig(g_u16EpromWrAddr,ftempa);//>>10
       			if(g_u16WriteNumber == 0)
				{
					g_u16EpromWr.bit.WRITEFLAG = 0;
				}
			
			}
			//---------------------------------------------------------------	
			else if((g_u16EpromWrAddr == VAC_A_SYSB_ADDR) || (g_u16EpromWrAddr == VAC_B_SYSB_ADDR)
			 || (g_u16EpromWrAddr == VAC_C_SYSB_ADDR) || (g_u16EpromWrAddr == IAC_A_SYSB_ADDR)
			 || (g_u16EpromWrAddr == IAC_B_SYSB_ADDR) || (g_u16EpromWrAddr == IAC_C_SYSB_ADDR)
			 || (g_u16EpromWrAddr == IAC_NA_SYSB_ADDR) || (g_u16EpromWrAddr == IAC_NB_SYSB_ADDR)
			 || (g_u16EpromWrAddr == IAC_NC_SYSB_ADDR))
			{
       		/*	if((g_u16EpromWrAddr == VAC_A_SYSB_ADDR) || (g_u16EpromWrAddr == VAC_B_SYSB_ADDR)
				 || (g_u16EpromWrAddr == VAC_C_SYSB_ADDR))
				{
					ftempa.lData = g_lq10EpromWrValue.lData * 8;//Q10
					vWriteFloatDataSig(g_u16EpromWrAddr,ftempa);
//					vWriteFloatDataSig(g_u16EpromWrAddr,g_lq10EpromWrValue);;

				}
				else
				{
					ftempa.lData = g_lq10EpromWrValue.lData * 0.0078125;
					vWriteFloatDataSig(g_u16EpromWrAddr,ftempa);;
//					vWriteFloatDataSig(g_u16EpromWrAddr,( _IQ10mpy(g_lq10EpromWrValue , 8)));
//					vWriteFloatDataSig(g_u16EpromWrAddr,(g_lq10EpromWrValue.lData * 0.0078125));
				}*/
				ftempa.fd = (float)(g_lq10EpromWrValue.lData * 0.0078125);
				vWriteFloatDataSig(g_u16EpromWrAddr,ftempa);//* 0.0078125));

       			if(g_u16WriteNumber == 0)
				{
					g_u16EpromWr.bit.WRITEFLAG = 0;
				/*	g_u16EpromRdAddr = g_u16EpromWrAddr;		// 
					ftempa = fReadFloatDataThree(g_u16EpromRdAddr);
					//g_lq10EpromWrtest = fReadFloatDataThree(g_u16EpromRdAddr);
					//if ((ftempa >= (-250))&&(ftempa <= 250) && (g_u16ReadEepromOk == 0))
					if ((ftempa.lData >= (-5120))&&(ftempa.lData <= 5120) && (g_u16ReadEepromOk == 0))
					{
						g_u16EpromRdValue = (int)(ftempa.lData);//<<7	
						//g_u16EpromRdValue = (int)(ftempa * 128.0 );//<<7		
					}
					else
					{
						g_u16EpromRdValue = 0;			
					}
					g_u16SendCid = 20;
					g_ucScisendFlag = 1;*/
				}
			}
			//---------------------------------------------------------------	
			else
			{
				vWriteFloatDataSig(g_u16EpromWrAddr,g_lq10EpromWrValue);
      			if(g_u16WriteNumber == 0)
				{
					g_u16EpromWr.bit.WRITEFLAG = 0;
				/*	g_u16EpromRdAddr = g_u16EpromWrAddr;		//
					ftempa = fReadFloatDataThree(g_u16EpromRdAddr);
					if ((ftempa.lData >= 800) && (ftempa.lData <= 1300 )&& (g_u16ReadEepromOk == 0))
					{
						g_u16EpromRdValue = (int)(ftempa.lData);			
					}
					else
					{
						g_u16EpromRdValue = 1024;			
					}
					g_u16SendCid = 20;
					g_ucScisendFlag = 1;
				*/
				}
			}
			//---------------------------------------------------------------	
		} 


	}	
}



/*******************************************************************************
 *Function name: vWriteFloatDataSig
 *Description:   write float in some one address
 *input:         u16Address:eeprom address
 *               fTemp: the data that will be write to the eeprom address
 *global vars:   void 
 *output:        void
 *CALLED BY:    vWriteE2PROMSIG()
 ******************************************************************************/

void	vWriteFloatDataSig(unsigned int u16Address, ubitfloat fTemp)
{
	ubitfloat  ubitfData;
	UINT16     u16temp;
	
	ubitfData.lData = fTemp.lData;
	g_u16WriteNumber++;
	mWrEnable();			//WP=0,enable write

	if ((g_u16WriteNumber == 4))
	{
		g_u16WriteNumber = 0;
		mWrDisable();			//WP=1,disable write
	}
	else 
	{
		u16temp = u16Address + 256 * (g_u16WriteNumber - 1);
		uiI2caWriteDataPointer(u16temp, ubitfData);
	}
}

//===========================================================================
// No more.
//===========================================================================


