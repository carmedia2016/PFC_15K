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
 *  2010-05-10         OOA            Wying           Created.   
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

#define LED_MAX	   	    		((UINT16)17)//for 100a//	
#define IQ10_VPFC_DEFAULT	   	(((INT32)340) << 10)//for 100a 400 to 350 for 350V start
#define IQ10_IDC_MAX	   	    ((UINT16)120)//for 100a	
//(4096<<3)*K = 65.92*4096   K=8.24 --> 33751 = 8.24 << 12
//#define	IQ10_VDC_ADC_FACTOR 	((INT32)20285)//just for GZBoard
//#define IQ10_IDC_ADC_FACTOR		((INT32)28444)//just for GZBoard

//#define FALSE	0x0000;
//#define TRUE	0x0001;

//------------------------------------------------------------------------------
//define sample Ratio coefficient                                         
//------------------------------------------------------------------------------
//K = 1/[(15/795)*(7.5/12.61)*(4096/3.2)]=(1/14.364) <<10
//K = 1/[((7.5//5.11//15)/(780+(7.5//5.11//15))*(7.5/12.61)*(4096/3.2)]
//k= 782.5272*3.2/4096/2.5272 = 0.2419 <<20
//HVDC k=1/[(3.65||1.82||3.65)/(252+(3.65||1.82||3.65))]*(4096/3.2)=1/4.612
//HVDC k=1/4.612<<20=227358
#define	IQ10_VAC_ADC_FACTOR  	((INT32)227358)//((INT32)253659)
//K = (1.2/3)<<10=410
#define	IQ10_VAC_LINE_FACTOR  	((INT32)410)
//K = (1/1.732)<<10=591
#define	IQ10_VAC_RMS_FACTOR  	((INT32)591)
//K = (1.73/2)<<10=886
//HVDC k=1<<10
#define	IQ10_VAC_PHASE_FACTOR  	((INT32)1024)//((INT32)886)
//K = (1/30)<<10
#define	IQ10_VAC_SUM_FACTOR  	((INT32)34)
//K = (1/15)<<10
#define	IQ10_PHASE_SUM_FACTOR  	((INT32)68)

//4096*K = 470.588 * 1024, K= 117.647>>10
//HVDC: 1/5.12019<<20=204792
#define	IQ10_VPFC_ADC_FACTOR  	((INT32)204792)//((INT32)120471)//100a

//4096*15*K = 820.5 * 1024, K= 13.675>>10//  FOR XIANGBO 14003-->8031
//HVDC: 1/5.12019/15<<20=13653
#define	IQ10_OVPFC_ADC_FACTOR  	((INT32)13653)//((INT32)14003)//100a

// K= 1/(1.87)>>20 = 560735
#define	IQ10_POWER_ADC_FACTOR  	((INT32)560735)//100a
//3 HZ PFC POWER FILTER
#define IQ10_PFC_FIL_FACONE     ((INT32)903)
#define IQ10_PFC_FIL_FACTWO     ((INT32)61)

//4096*K = 3.2*1024   K=0.8 --> 819 = 0.8 << 10
//#define IQ10_AC_VREF_FACTOR 	((INT32)819)//100a	
//4096*K = 29.44*1024  K=7.36 --> 7537 = 7.36 << 10
#define IQ10_FAN_VOLT_FACTOR	((INT32)7537)


//4096*K = 320*1024   K=80 --> 81920 = 80 << 10
//HVDC: 1<<20/30=34952.53
#define IQ10_TEMP_ADC_FACTOR 	((INT32)34952)//1/30<<20 for HVDC//zzc change to 320
//1.577/3.2 <<10
#define IQ10_VAC_REF_FACTOR 	((INT32)505)
//------------------------------------------------------------------------------
//define reference Ratio coefficient                                         
//------------------------------------------------------------------------------

//(6.8*4096*2)/((200*5)*3.2)= 17.408>>10
//hvdc 2*20/5000*4096/3.2=10.24  <<10=10486
#define	IQ10_PFC_SET_FACTOR		((INT32)10486)//for hvdc
//(400)/(53.5) >>10 = 7656
#define	IQ10_PFC_ADJ_FACTOR		((INT32)7656)//for 100a
//hvdc:1.2/1.732<<10=709; 1.2 is set by test
#define IQ10_AC_PFC_FACTOR		((INT32)709)
 

//------------------------------------------------------------------------------
//define constant for dcdc voltage                                         
//------------------------------------------------------------------------------

#define POW_5800W       ((INT32)5800)//5800*1024
#define POW_RATE_50PCT  ((INT32)2900)//2900*1024

#define POW_RATE_37PCT  ((INT16)2160)
#define POW_RATE_33PCT  ((INT16)1890)
#define POW_RATE_60PCT  ((INT16)3480)
#define POW_RATE_65PCT  ((INT16)3780)


#define POW_RATE     	POW_5800W//for 100a

//------------------------------------------------------------------------------
//define constant for dcdc voltage                                         
//------------------------------------------------------------------------------
#define VDC_500V         ((INT32)500<<10)
#define VDC_450V         ((INT32)450<<10)
#define VDC_383V         ((INT32)383<<10)
#define VDC_378V         ((INT32)378<<10)
#define VDC_350V         ((INT32)350<<10)
#define VDC_336V         ((INT32)336<<10)
#define VDC_300V         ((INT32)300<<10)
#define VDC_250V         ((INT32)250<<10)
#define VDC_200V         ((INT32)200<<10)
#define VDC_100V         ((INT32)100<<10)
#define VDC_5V        	 ((INT32)5<<10)
#define VDC_0V        	 ((INT32)0<<10)

#define VDC_3V2         ((INT32)4194304)		// 3.2 <<10 100a
#define VDC_0V2        	((INT32)205)		//0.2 << 10 100a
#define VDC_29V			(((INT32)29) << 10) //29 << 10 100a
#define VDC_17V			(((INT32)17) << 10)
#define VDC_1MV        	((INT32)1)//1mV<<10
//#define VDC_0V        	((INT32)0)		//0.2 << 10 100a


//------------------------------------------------------------------------------
//define constant for pfc voltage                                         
//------------------------------------------------------------------------------
#define VPFC_530V       (((INT32)530) << 10)
#define VPFC_510V       (((INT32)510) << 10)
#define VPFC_460V       (((INT32)460) << 10)
#define VPFC_450V       (((INT32)450) << 10)
#define VPFC_445V       (((INT32)445) << 10)
#define VPFC_440V       (((INT32)440) << 10)
#define VPFC_410V       (((INT32)410) << 10)
#define VPFC_407V       (((INT32)407) << 10) 
#define VPFC_400V       (((INT32)400) << 10)
#define VPFC_405V       (((INT32)405) << 10)
#define VPFC_415V       (((INT32)415) << 10)
#define VPFC_420V       (((INT32)420) << 10)  
#define VPFC_360V       (((INT32)360) << 10)

#define VPFC_335V       (((INT32)335) << 10)
#define VPFC_325V       (((INT32)325) << 10)
#define VPFC_320V       (((INT32)320) << 10)
#define VPFC_300V      	(((INT32)300) << 10)
#define VPFC_290V       (((INT32)290) << 10)
#define VPFC_270V       (((INT32)270) << 10)
#define VPFC_260V       (((INT32)260) << 10)
#define VPFC_200V       (((INT32)200) << 10) 
#define VPFC_150V       (((INT32)150) << 10)
#define VPFC_100V		(((INT32)100) << 10)
#define VPFC_80V       	(((INT32)80) << 10)
#define VPFC_60V        (((INT32)60) << 10)
#define VPFC_50V       	(((INT32)50) << 10)

#define VPFC_40V       	(((INT32)40) << 10) 
#define VPFC_30V       	(((INT32)30) << 10)
#define VPFC_15V       	(((INT32)10) << 10)
#define VPFC_6V			(((INT32)6) << 10)
#define VPFC_0V3        ((INT32)307)//0.3 << 10

#define VPFC_SET_1V     ((INT32)1 << 10)
#define VPFC_SET_2V		(((INT32)2) << 10)
#define VPFC_SET_378V   (((INT32)378) << 10)
#define VPFC_SET_340V   (((INT32)340) << 10)
#define VPFC_SET_400V   (((INT32)400) << 10)
#define VPFC_SET_410V   (((INT32)410) << 10)
#define VPFC_SET_415V   (((INT32)415) << 10)
#define VPFC_SET_420V   (((INT32)420) << 10)
#define VPFC_SET_50V   	(((INT32)50) << 10)

#define VPFC_SET_4V		(((INT32)4) << 10)

#define VPFC_All_850V   ((UINT16)4350)//HVDC
#define VPFC_All_750V   ((UINT16)3838)//HVDC
#define VPFC_ALL_800V   ((UINT16)4096)//HVDC
#define VPFC_ALL_760V   ((UINT16)3890)//HVDC
#define VPFC_ALL_680V   ((UINT16)3480)//HVDC
#define VPFC_STEP_4V88    ((UINT16)50)//HVDC
#define VPFC_STEP_19V5    ((UINT16)200)//HVDC
#define VPFC_STEP_2V    ((UINT16)8)//HVDC

#define VPFC_STEP_9V76  ((UINT16)100)
#define VPFC_STEP_29V28    ((UINT16)300)//HVDC


#define VREF_TO_PFC		((UINT16)102446)//1/10.2354<<20=102446
#define VPFC_UNBLAN_LOSS    (((INT32)50) << 10)//100a
#define VPFC_UNBLAN_BACK    (((INT32)30) << 10)//100a

#define VPFC_HLOSS      	(((INT32)30) << 10)//100a
#define VPFC_HBACK      	(((INT32)20) << 10)//100a

#define VPFC_DN_LLOSS 		(((INT32)50) << 10)//for 100a 
#define VPFC_DN_LBACK 		(((INT32)40) << 10)//for 100a

//70ms start to 400v
#define VPFC_STEP       ((INT32)198)//FOR HVDC((INT32)231) //for 100a,(0.439)>>10//(0.09984>>10)
//320v*(3.9*4096/(200*5*3.2))=1597 << 10
#define VPFC_START      ((INT32)2739929)//((INT32)3271557) //for 100a
//5850 steps to max pwm
#define PWM_PER_STEP    ((INT32)12231)//for HVDC 0.59724234*20*1024//((INT32)1860) //for 100a(3.867>>10)
#define PWM_PER_MIN     ((INT32)1024)			//for 100a 16<<10

//VAC_RMS2_INV_MIN = 125225140/(250/1.732)^2
#define VAC_RMS2_INV_MAX		((INT32)10490)//HVDC
#define VAC_RMS2_INV_MIN		((INT32)3470)

#define VAC_RMS2_INV_220        ((INT32)2587) //2587

#define VAC_RMS2_HY             ((UINT32)230)

//VAC_RMS2_INV_CON = Pomax * Kipfc/(Vpiout * Kvacin)
//=(5800/(0.92*3))*(4m*8*7.5/5.11)/[32752*15*5.11/((7.5+5.11)*(130*6+15))]
//=(5800/(0.92*3))*(4m*8*7.5/5.11)/[32752*2.5272/(782.5272)]
//= 0.933<<27 = 125225140
//HVDC: 220*220*1.732*1.732*6713=145200*6713=974727600
#define VAC_RMS2_INV_CON	((INT32)974727600)	//((INT32)53687091)//100a

#define VAC_250V		(((INT32)250) << 10)//for 100a
#define VAC_220V		(((INT32)220) << 10)
#define VAC_24V			((INT32)332)//for HVDC 24*4.61184*3//for 100a 24.4*1024
#define VAC_110V         (((INT32)110) << 10)
#define VAC_130V         (((INT32)130) << 10)
#define VAC_80V         (((INT32)80) << 10)
#define VAC_15V         (((INT32)15) << 10)

#define VAC_LINE_605V	(((INT32)605) << 10)//for 100a
#define VAC_LINE_525V   (((INT32)525) << 10)//for 100a
#define VAC_LINE_510V   (((INT32)510) << 10)//for 100a
#define VAC_LINE_500V   (((INT32)500) << 10)//for 100a
#define VAC_LINE_492V   (((INT32)492) << 10)//for 100a
#define VAC_LINE_487V   (((INT32)487) << 10)//for 100a
#define VAC_LINE_480V   (((INT32)480) << 10)//for 100a
#define VAC_LINE_463V   (((INT32)463) << 10)//for 100a
#define VAC_LINE_457V   (((INT32)457) << 10)//for 100a
#define VAC_LINE_450V   (((INT32)450) << 10)//for 100a
#define VAC_LINE_450V   (((INT32)450) << 10)//for 100a
#define VAC_LINE_420V   (((INT32)420) << 10)//for 100a
#define VAC_LINE_390V   (((INT32)390) << 10)//for hvdc
#define VAC_LINE_380V   (((UINT32)380) << 10)//for 100a
#define VAC_LINE_370V   (((UINT32)370) << 10)//for 100a
#define VAC_LINE_360V   (((INT32)360) << 10)//for 100a
//G2 4.134*50*3=620
//hVDC 4.612*3*50=691.8
#define VAC_LINE_3XAD_50V    ((UINT16)692)//for 100a
#define VAC_LINE_3XAD_3V    ((UINT16)45)//for 100a
#define VAC_LINE_0V		(((INT32)0) << 10)//for 100a
#define VAC_LINE_20V   	(((INT32)20) << 10)//for 100a
#define VAC_LINE_15V   	(((INT32)15) << 10)//for 100a
#define VAC_LINE_10V   	(((UINT32)10) << 10)//for hvdc
#define VAC_LINE_50V    (((INT32)50) << 10)//for hvdc
#define VAC_LINE_462V   (((INT32)462) << 10)//for Hvdc 
#define VAC_LINE_455V   (((INT32)455) << 10)//for hvdc

//------------------------------------------------------------------------------
//define constant for dcdc current                                        
//------------------------------------------------------------------------------
#define IDC_1A          ((INT16)1) 
#define IDC_2A			((UINT16)2) //100a 
#define IDC_20A         ((UINT16)20)//for 100a   			
#define IDC_80A         ((INT16)80) //100a      		 
#define IDC_90A         ((INT16)90) //100a  			
#define IDC_100A        ((INT16)100)//100a   		
#define IDC_120A        ((INT32)120)//100a   			

#define IQ2_DCCURR_0A5			((UINT16)2)
#define IQ2_DCCURR_2A			((UINT16)8)
#define IQ2_DCCURR_15A			((INT32)60)
#define IQ2_DCCURR_26A25		((INT32)105)
#define IQ2_DCCURR_36A75		((INT32)147)
#define IQ2_DCCURR_47A25		((INT32)189)
#define IQ2_DCCURR_52A			((UINT16)208)
#define IQ2_DCCURR_62A5			((INT32)250)


#define IAC_21A         ((INT16)1297)//for 100a 


//------------------------------------------------------------------------------
//define constant for temperture                                         
//------------------------------------------------------------------------------
#define TEMP_150C       (((INT32)150) << 10)
#define TEMP_125C       (((INT32)125) << 10) 
//#define TEMP_115C		(((INT32)115) << 10)
#define TEMP_110C		(((INT32)110) << 10)
#define TEMP_100C		(((INT32)100) << 10)
#define TEMP_90C       	(((INT32)90) << 10)

#define TEMP_75C       	(((INT32)75) << 10)//100a
#define TEMP_95C       	(((INT32)95) << 10)//100a     

#define TEMP_65C      	(((INT32)65) << 10)//100a
#define TEMP_60C      	(((INT32)60) << 10) 
#define TEMP_55C       	(((INT32)55) << 10) 
#define TEMP_52C       	(((INT32)52) << 10) 
#define TEMP_50C       	(((INT32)50) << 10) 
#define TEMP_47C       	(((INT32)47) << 10)
#define TEMP_45C       	(((INT32)45) << 10)
#define TEMP_44C       	(((INT32)44) << 10)
#define TEMP_27C       	(((INT32)27) << 10)  
#define TEMP_10C       	(((INT32)10) << 10) 
#define TEMP_2C         (((INT32)2) << 10)
#define TEMP_0C         (((INT32)0) << 10)
#define N_TEMP_5C		(((INT32)(-5)) << 10) 
#define N_TEMP_8C		(((INT32)(-8)) << 10) 
#define N_TEMP_10C		(((INT32)(-10)) << 10)
#define N_TEMP_20C      (((INT32)(-20)) << 10) 
#define N_TEMP_25C      (((INT32)(-25)) << 10)
#define N_TEMP_45C      (((INT32)(-45)) << 10) 
#define TEMP_4096AD     (((INT32)4096) << 10)
#define TEMP_0AD      	((INT32)(0))

#define TEMP_AMBI_HLOSS (((INT32)67) << 10)//100a
#define TEMP_AMBI_HBACK (((INT32)65) << 10)//100a

#define TEMP_PFC_HLOSS (((INT32)100) << 10)//100a
#define TEMP_PFC_HBACK (((INT32)1800) << 10)//HVDC

#define TEMP_DC_HLOSS (((INT32)105) << 10)
#define TEMP_DC_HBACK (((INT32)100) << 10)//115 to 105

//------------------------------------------------------------------------------
//define constant for ac voltage                                         
//------------------------------------------------------------------------------
#define VAC_LINE_73V    (((INT32)73) << 10)//for 100a
#define VAC_535V       	(((INT32)535) << 10)//for 100a
#define VAC_520V       	(((INT32)520) << 10)//for 100a
#define VAC_255V       	(((INT32)255) << 10)//for 100a
#define VAC_275V       	(((INT32)275) << 10)//for 100a

#define VAC_HLOSS       	(((INT32)461) << 10)//for 100a
#define VAC_HBACK       	(((INT32)446) << 10)//for 100a

#define VAC_LLOSS       	(((INT32)255) << 10)//for 100a
#define VAC_LBACK       	(((INT32)275) << 10)//for 100a

// [µôµçãÐÖµ20170307
#define VAC_NO       	(((INT32)100) << 10)//for 100a
#define VAC_HAVE       	(((INT32)150) << 10)//for 100a


#define R336_PFC_TempProtect	(((INT32)2828) << 10)//for 100a
#define R240_PFC_TempProtect	(((INT32)2970) << 10)//for 100a
//------------------------------------------------------------------------------
//define constant for time                                         
//------------------------------------------------------------------------------
// 5ms if no isr insert, 5.6ms if isr insert, 20100129
#define TIME5MS     		((INT32)5000)

//20ms base

#define TIME_AD_200MS		((UINT16)8) 		//8*25ms 100a

//10ms base

#define TIME_IO_60S			((UINT16)6000)		//6000 * 10ms
#define TIME_IO_25S			((UINT16)2500)		//2500 * 10ms
#define TIME_IO_20S			((UINT16)2000)		//2000 * 10ms
#define TIME_IO_10S			((UINT16)1000)		//1000 * 10ms
#define TIME_IO_2S			((UINT16)200)		//200 * 10ms 100a
#define TIME_IO_1S			((UINT16)100)		//200 * 10ms 100a
#define TIME_IO_560MS		((UINT16)56)		//56 * 10ms 100a
#define TIME_IO_280MS		((UINT16)28)		//28 * 10ms 100a
#define TIME_IO_210MS		((UINT16)21)		//21 * 10ms hvdc
#define TIME_IO_100MS		((UINT16)10)		//10 * 10ms 100a
#define TIME_IO_140MS		((UINT16)14)		//14 * 10ms 100a
#define TIME_IO_160MS		((UINT16)16)		//16 * 10ms
#define TIME_IO_70MS		((UINT16)7)			//7 * 10ms 100a
#define TIME_IO_20MS		((UINT16)2)			//2 * 10ms 100a
#define TIME_IO_10MS		((UINT16)1)			//2 * 10ms 100a
#define TIME_IO_40S			((UINT16)4000)		//4000 * 10ms for gz
#define TIME_IO_8S			((UINT16)800)		//800 * 10ms for gz
#define TIME_IO_5S			((UINT16)500)		//500 * 10ms for gz

//5ms base


#define TIME_MT_3035MS		((UINT16)607)		//607 * 5ms
#define TIME_MT_2500MS		((UINT16)500)		//500 * 5ms 100a
#define TIME_MT_1000MS		((UINT16)200)		//200 * 5ms 100a
#define TIME_MT_500MS		((UINT16)100)		//50 * 5ms
#define TIME_MT_205MS		((UINT16)41)		//41 * 5ms
#define TIME_MT_395MS		((UINT16)79)		//79 * 5ms
#define TIME_MT_280MS		((UINT16)56)		//56 * 5ms 100a
#define TIME_MT_120MS		((UINT16)24)		//24 * 5ms
#define TIME_MT_10MS		((UINT16)2)			//2 * 5ms
#define TIME_MT_25MS		((UINT16)5)			//5 * 5ms

//115ms base
#define TIME_CAL_2S4		((UINT16)17)	   //17 * 120ms
#define TIME_CAL_1S2		((UINT16)10)	   //10 * 120ms

//10*21=210ms base
#define	TIME_Fan_6S3		((UINT16)30)		//30*210ms=6s3 HVDC
#define TIME_Fan_15S			((UINT16)70)		//70*210ms =15s

//10US base
//#define TIME_ISR_1MS		((UINT16)12)//10*8*12.5 for 100a
#define TIME_ISR_4MS		((UINT16)50)//10*8*50 for 100a

//80US base
#define TIME_8ISR_10MS		((UINT16)125)//10*8*125 for 100a

//ISR10MS base
#define TIME_ISR_250MS		((UINT16)25)//10*25 for 100a

//#define TIME_ISR_5MS		((UINT16)62)//10*8*62.5 for 100a
//#define TIME_ISR_8MS8		((UINT16)110)//10*8*110 for 100a
//#define TIME_ISR_499MS5		((UINT16)49950)//10*45000 for 100a
//------------------------------------------------------------------------------
//define constant for fan                                          
//------------------------------------------------------------------------------

#define FAN_T_FACTOR    	((INT32)11338)    //0.173<<16 for 100a
#define FAN_P_FACTOR    	((INT32)3)      //0.000052<<16 for 100a
#define	FAN_CONST			((INT32)(4569))	 //4.462<<10 for 100a
#define FAN_HIGH        	((INT32)12492)	 //12.2<<10 for 100a
#define FAN_FULL        	((INT32)13312)	 //13<<10 for 100a
#define FAN_LOW         	((INT32)5120) 	 //5.0<<10 for 100a
#define FAN_PWM_PRD			((UINT16)240)     //250khz for 100a
#define FAN_VCC				((INT32)13824)	 //13.5<<10
//251*9=2259   VFAN_AD_9V 
#define VFAN_AD_FAULT   	((INT16)2259)
//251*11=2761  VFAN_AD_11V 	     
#define VFAN_BAD_AD_FAULT   ((INT16)2761)
//1V = (20/(20+82))*4096/3.2 = 251
#define IQ10_FAN_AD_FACTOR  ((INT32)4178)//4*1024

#define FAN_SAFE         	((INT16)1)	

#define R336_CurrRate		((INT16)150)//37.5*4
#define R240_CurrRate		((INT16)208)//52*4

#define	FAN_RUN_FAIL		0x0002
#define	FAN_RUN_ENABLE		0x0001
#define	FAN_RUN_DISABLE		0x0000

#define	FAN_OK				0x0000
#define	FAN_ERR_ONCE		0x0001
#define	FAN_FAULT			0x03FF // 100a

//Fan set
#define fana1	2.45
#define fanb1	76
#define fana2	0.14
#define fanb2	264
#define fana3	6.44
#define fanb3	27	//173.88
#define fana4	6.7
#define fana5	0.295

#define FAN12V8		290		/* fan max speed, 12.7V  */
#define FAN7V3		176		/* fan min speed, 7.38V  */
#define FAN7V5		181
#define FAN5V5	135		/* fan default speed, 5.5V  */
//#define FANNOSPPED	135		/* when the HVDC is not run, fan doesn't run  */
#define	FANDELTA_MAX	109	//109.5	/*fan delta max with temp*/
#define FAN3V	80	
#define FAN2V	60
#define FanNormal	0x0001
#define FanMax		0x0002

#define	DcMosTempDn  1800  //1800<--2000
#define	DcMosTempUp  2400  //2400<--2600

//===========================================================================
// End of file.
//===========================================================================










