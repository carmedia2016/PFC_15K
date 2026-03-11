											 /*=============================================================================*
 *      
 *
 *  PRODUCT  : 
 *
 *  FILENAME : 
 *  PURPOSE  : Define the constant
 *				     
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 *  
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

 /*============================================================================*
 * constant definition
 *============================================================================*/

/*------------常量定义-------------------------*/
#define Pfc_Vrmsuplimit  3000
//#define	PFC_VZEROHYS     1
#define	Pfc_Vrmsdnlimit  100
#define RECOK		0xf0		// communication normal
#define CRCCOM		0xf1 		// CRC check fail
#define XORCOM		0xf1 		// XOR check fail
#define NOVCOM		0xf2		// invalid command
#define NULLCOM		0xf3		// other fault
#define SCI_FIRST_CHAR		0x7E		// begin byte for sci send
#define SCI_LAST_CHAR		0x0D		// end byte for sci send
//------------------------------------------------------------------------------
//define constant for vAdcTreatment                                         
//------------------------------------------------------------------------------
#define IQ10_ADC_VAC_FILTA  	((INT32)983)			// 0.96<<10
#define IQ10_ADC_VAC_FILTB  	((INT32)41) 			// 0.04<<10
#define IQ10_ADC_VPFC_FILTA		((INT32)973)  			// 0.95<<10
#define IQ10_ADC_VPFC_FILTB		((INT32)51) 			// 0.05<<10
#define IQ10_ADC_DCCURR_FILTA	((INT32)973)  			// 0.95<<10
#define IQ10_ADC_DCCURR_FILTB	((INT32)51) 			// 0.05<<10
#define IQ10_ADC_TEMP_FILTA		((INT32)973)  			// 0.95<<10
#define IQ10_ADC_TEMP_FILTB		((INT32)51) 			// 0.05<<10
#define IQ14_ADC_VDC_FILTA  	((INT32)15565)  		// 0.95<<14
#define IQ14_ADC_VDC_FILTB		((INT32)819) 			// 0.05<<14
#define IQ10_IDISP_VADJ    		((INT32)128)   			// 0.125<<10
#define IQ10_VDISP_IADJ    		((INT32)46)				// 0.045<<10
#define IQ10_One_Third			((INT32)341)				// 0.333<<10
//------------------------------------------------------------------------------
//define constant for address auto-identification                                         
//------------------------------------------------------------------------------
#define NON_IDENTIFY_ID			0x0000 
#define REQUEST_ID				0x0001 
#define SEND_ID					0x0002 

//------------------------------------------------------------------------------
//define constant for load sharing                                          
//------------------------------------------------------------------------------
#define SYN_REDUCE_VOLT			0x0300 
#define SYN_RAISE_VOLT			0x0200 
#define ATUO_ADJUST				0x0100
#define NON_ADJUST				0x0000

//------------------------------------------------------------------------------
//define constant for normal/calibration state                                          
//------------------------------------------------------------------------------
#define NORMAL_RUN_MODE			0x0001
#define CALIBRA_RUN_MODE		0x0001  

//------------------------------------------------------------------------------
//define constant for time                                         
//------------------------------------------------------------------------------

//1s base


//------------------------------------------------------------------------------
//define constant for on off control                                          
//------------------------------------------------------------------------------



//------------------------------------------------------------------------------
//define constant for  permit AC over control                                          
//------------------------------------------------------------------------------
#define PERMIT_ACOVER    		((UINT16)0x0000) 
#define FORBID_ACOVER   	    ((UINT16)0x0001) 
#define PERMIT_ACOVER_END		((UINT16)0x0002)

//------------------------------------------------------------------------------
//define constant for ac current                                        
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
//define constant for power limit flag                                        
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//define constant for module soft start states                                         
//------------------------------------------------------------------------------
#define POWON_STATE   	  		((UINT16)0x0000)
#define PFC_HWSOFT_START  		((UINT16)0x0001)
#define PFC_SWSOFT_START_INIT  	((UINT16)0x0002)
#define PFC_SWSOFT_START       	((UINT16)0x0003)
#define PFC_START  				((UINT16)0x0004)
#define NORMAL_RUN_STATE        ((UINT16)0x0005)

//------------------------------------------------------------------------------
//define constant for EEPROM value                                        
//------------------------------------------------------------------------------
#define EPROM_READY_LONG  		((INT32)0x55AA55AA)
#define EPROM_READY_UINT  		((UINT16)0x55AA)
#define EPROM_DATA_EMPTY  		((INT32)0xFFFFFFFF)

//------------------------------------------------------------------------------
//define constant for Calibrate data default value                                        
//------------------------------------------------------------------------------
#define VAC_A_SYSA_DF_VALUE	((INT32)962)		//交流校准系数Q10 0.9392*1024=961.7
#define VAC_A_SYSB_DF_VALUE	((INT32)23183)			//22.64*1024=23183

#define VAC_B_SYSA_DF_VALUE	((INT32)957)		//交流校准系数 0.935*1024=957
#define VAC_B_SYSB_DF_VALUE	((INT32)23224)			//23.68*1024=23224

#define VAC_C_SYSA_DF_VALUE	((INT32)959)		//交流校准系数 0.937*1024=959.5
#define VAC_C_SYSB_DF_VALUE	((INT32)23767)			//23.21*1024=23767

#define IAC_A_SYSA_DF_VALUE	((INT32)1024)		//交流校准系数Q14
#define IAC_A_SYSB_DF_VALUE	((INT32)0)

#define IAC_B_SYSA_DF_VALUE	((INT32)1024)		//交流校准系数
#define IAC_B_SYSB_DF_VALUE	((INT32)0)

#define IAC_C_SYSA_DF_VALUE	((INT32)1024)		//交流校准系数
#define IAC_C_SYSB_DF_VALUE	((INT32)0)

#define VPFC_SAM_SYS_DF_VALUE	((INT32)1024)	//pfc 电压采Ｗ枷凳?

#define IAC_PRO_SYS_DF_VALUE 	((INT32)1024)   //AC 电流限制系数
#define IDC_MAX_SYS_DF_VALUE 	((INT32)1024)   //DC 电流最大系数



//--------------------------------------------------------------------
//define constant for AC A voltage smaple up and down limt                                    
//--------------------------------------------------------------------
#define IQ10_VACA_SAM_SYSA_LIMDN	  	((INT32)716)	// 0.7
#define IQ10_VACA_SAM_SYSA_LIMUP  		((INT32)1229)	// 1.2
#define IQ10_VACA_SAM_SYSB_LIMDN	  	(((INT32)(-40)) << 10)
#define IQ10_VACA_SAM_SYSB_LIMUP  		((INT32)80 << 10)

//--------------------------------------------------------------------
//define constant for AC B voltage smaple up and down limt                                  
//--------------------------------------------------------------------
#define IQ10_VACB_SAM_SYSA_LIMDN	  	((INT32)716)	// 0.8
#define IQ10_VACB_SAM_SYSA_LIMUP  		((INT32)1229)	// 1.2
#define IQ10_VACB_SAM_SYSB_LIMDN	  	(((INT32)(-40)) << 10)
#define IQ10_VACB_SAM_SYSB_LIMUP  		((INT32)80 << 10)
//--------------------------------------------------------------------
//define constant for AC C voltage smaple up and down limt                                   
//--------------------------------------------------------------------

#define IQ10_VACC_SAM_SYSA_LIMDN	  	((INT32)716)	// 0.8
#define IQ10_VACC_SAM_SYSA_LIMUP  		((INT32)1229)	// 1.2
#define IQ10_VACC_SAM_SYSB_LIMDN	  	(((INT32)(-40)) << 10)
#define IQ10_VACC_SAM_SYSB_LIMUP  		((INT32)80 << 10)
//--------------------------------------------------------------------
//define constant for AC A current smaple up and down limt                                 
//--------------------------------------------------------------------
#define IQ10_IAC_CON_SYSA_LIMDN	  		((INT32)798)	// 0.78
#define IQ10_IAC_CON_SYSA_LIMUP  		((INT32)1301)	// 1.27
#define IQ0_IAC_CON_SYSB_LIMDN	  		(((INT32)(-100))) 
#define IQ0_IAC_CON_SYSB_LIMUP  		((INT32)100 )

//--------------------------------------------------------------------
//define constant for AC B current smaple up and down limt                                 
//--------------------------------------------------------------------
#define IQ14_IACB_CON_SYSA_LIMDN	  	((INT32)12800)	// 0.78
#define IQ14_IACB_CON_SYSA_LIMUP  		((INT32)20800)	// 1.27
#define IQ12_IACB_CON_SYSB_LIMDN	  	(((INT32)(-1)) << 12) 
#define IQ12_IACB_CON_SYSB_LIMUP  		((INT32)1 << 12)

//--------------------------------------------------------------------
//define constant for AC A current smaple up and down limt                                 
//--------------------------------------------------------------------
#define IQ14_IACC_CON_SYSA_LIMDN	  	((INT32)12800)	// 0.78
#define IQ14_IACC_CON_SYSA_LIMUP  		((INT32)20800)	// 1.27
#define IQ12_IACC_CON_SYSB_LIMDN	  	(((INT32)(-1)) << 12) 
#define IQ12_IACC_CON_SYSB_LIMUP  		((INT32)1 << 12)

//--------------------------------------------------------------------
//define constant for pfc sample   up and down limt                                    
//--------------------------------------------------------------------

#define IQ10_VPFC_SAM_SYS_LIMDN	  		((INT32)819)	// 0.8
#define IQ10_VPFC_SAM_SYS_LIMUP  		((INT32)1250)	// 1.2

//--------------------------------------------------------------------
//define constant for power control   up and down limt                                     
//--------------------------------------------------------------------
//#define IQ10_POW_CON_SYSA_LIMDN			((INT32)512)	// 0.5
//#define IQ10_POW_CON_SYSA_LIMUP			((INT32)1536)	// 1.5
//#define IQ10_POW_CON_SYSB_LIMDN			(((INT32)(-1000)) << 10) 
//#define IQ10_POW_CON_SYSB_LIMUP			((INT32)1000 << 10)

//--------------------------------------------------------------------
//define constant for Curr/power    up and down limt                                     
//--------------------------------------------------------------------
//#define IQ10_POW_LIM_DN		       		((INT32)10)
//#define IQ10_POW_LIM_UP		       		((INT32)1250)

#define IQ10_IDC_MAX_DN		       		((INT32)990)
#define IQ10_IDC_MAX_UP		       		((INT32)1345)

//#define IQ10_IAC_DEF_VALUE		       	(((INT32)30) << 10) 
#define IQ10_IAC_LIM_DN		       		((INT32)945) //for 100a
#define IQ10_IAC_LIM_UP		       		((INT32)1270)//for 100a

//#define IQ10_VDC_FT_LIM_DN		       	(((INT32)48) << 10) 
//#define IQ10_VDC_FT_LIM_UP		       	(((INT32)117) << 9)

//#define IQ10_VDC_UP_LIM_DN		       	(((INT32)56) << 10) 
//#define IQ10_VDC_UP_LIM_UP		       	(((INT32)59) << 10)
//#define IQ10_VDC_UP_LIM_DFT		       	(((INT32)59) << 10)

//----------------------------------------------------------------------------
//define constant for e2prom
//----------------------------------------------------------------------------
#define CALIBR_FAIL				0x0001 
#define MDL_CHARACT_H			0x8064
#define MDL_CHARACT_L			0x01FF
#define READ_E2PROM_SUCCESS		0x0000
#define READ_E2PROM_FAIL		0x0001

#define CLEAR_TYPE2				0xFF0F
#define CLEAR_TYPE0_1			0xDF0F
#define SET_TYPE0_CR50A			0x0020
#define READ_2HIGH_BYTE			0xFF00
#define RIGHT_2HIGH_BYTE		0x8000

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
//EEPROM address
//----------------------------------------------------------------------------
#define EEPROM_CHK_ADDR		0
#define VAC_A_SYSA_ADDR		4		//Ac A电压采样校准系数
#define VAC_A_SYSB_ADDR		8

#define VAC_B_SYSA_ADDR		12		//Ac B电压采样校准系数
#define VAC_B_SYSB_ADDR		16

#define VAC_C_SYSA_ADDR		20		//Ac C电压采样校准系数
#define VAC_C_SYSB_ADDR		24

#define IAC_A_SYSA_ADDR		28		//Ac A电流采样校准系数
#define IAC_A_SYSB_ADDR		32

#define IAC_B_SYSA_ADDR		36		//Ac B电流采样校准系数
#define IAC_B_SYSB_ADDR		40
		
#define IAC_C_SYSA_ADDR		44		//Ac C电流采样校准系数
#define IAC_C_SYSB_ADDR		48
		
//#define VAC_AVG_SYSB_ADDR	52

#define IAC_NA_SYSA_ADDR		52		//Ac A电流负采样校准系数
#define IAC_NA_SYSB_ADDR		56	

#define IAC_NB_SYSA_ADDR		60		//Ac B电流负采样校准系数
#define IAC_NB_SYSB_ADDR		64		

#define IAC_NC_SYSA_ADDR		68		//Ac C电流负采样校准系数
#define IAC_NC_SYSB_ADDR		72		
/*
#define IAC_PRO_SYS_ADDR	76		//pfc 电压采样校准系数,DOWN
#define IDC_MAX_SYS_ADDR	80		//pfc 电压采样校准系数,DOWN
#define TEMP_HIGH_ADDR		92		//（主板）过温点 for gz

#define VERSION_NO_ADDR		124
*/
//----------------------------------------------------------------------------
//RAM address
//----------------------------------------------------------------------------
#define BOOT_RAM0_START	((UINT16)0x000)
#define BOOT_RAM0_END	((UINT16)0x400)

#define BOOT_ISR_RAM_START	((UINT16)0x700)
#define BOOT_ISR_RAM_END	((UINT16)0x7FD)

#define BOOT_RAM_START		((UINT16)0x8000)
#define BOOT_RAM_END		((UINT16)0x9000)

#define MAIN_ISR_RAM_START	((UINT16)0x700)
#define MAIN_ISR_RAM_END	((UINT16)0x7E0)

#define MAIN_RAM_START		((UINT16)0x9000)
#define MAIN_RAM_END		((UINT16)0xA000)

#define PWL0         (volatile Uint16*)0x003F7FF8   /* Password 0 */
#define PWL1         (volatile Uint16*)0x003F7FF9   /* Password 1 */
#define PWL2         (volatile Uint16*)0x003F7FFA   /* Password 2 */
#define PWL3         (volatile Uint16*)0x003F7FFB   /* Password 3 */
#define PWL4         (volatile Uint16*)0x003F7FFC   /* Password 4 */
#define PWL5         (volatile Uint16*)0x003F7FFD   /* Password 5 */
#define PWL6         (volatile Uint16*)0x003F7FFE   /* Password 6 */
#define PWL7         (volatile Uint16*)0x003F7FFF   /* Password 7 */

//===========================================================================
// End of file.
//===========================================================================









