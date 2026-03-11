// TI File $Revision: /main/2 $
// Checkin $Date: December 2, 2004   13:40:05 $
//###########################################################################
//
// FILE:   DSP280x_Adc.h
//
// TITLE:  DSP280x Device ADC Register Definitions.
//
//###########################################################################
// $TI Release: DSP280x V1.30 $
// $Release Date: February 10, 2006 $
//###########################################################################

#ifndef DSP280x_ADC_H
#define DSP280x_ADC_H

#ifdef __cplusplus
extern "C" {
#endif


//---------------------------------------------------------------------------
// ADC Individual Register Bit Definitions:

/*struct ADCTRL1_BITS {     // bits  description
    Uint16  rsvd1:4;      // 3:0   reserved
    Uint16  SEQ_CASC:1;   // 4     Cascaded sequencer mode
    Uint16  SEQ_OVRD:1;   // 5     Sequencer override 
    Uint16  CONT_RUN:1;   // 6     Continuous run
    Uint16  CPS:1;        // 7     ADC core clock pre-scalar
    Uint16  ACQ_PS:4;     // 11:8  Acquisition window size
    Uint16  SUSMOD:2;     // 13:12 Emulation suspend mode
    Uint16  RESET:1;      // 14    ADC reset
    Uint16  rsvd2:1;      // 15    reserved
};
*/

struct ADCTRL1_BITS {      // bits  description
    Uint16  TEMPCONV:1;    // 0     Temperature sensor connection
    Uint16  VREFLOCONV:1;  // 1     VSSA connection
    Uint16  INTPULSEPOS:1; // 2     INT pulse generation control
    Uint16  ADCREFSEL:1;   // 3     Internal/external reference select
    Uint16  rsvd1:1;       // 4     reserved
    Uint16  ADCREFPWD:1;   // 5     Reference buffers powerdown
    Uint16  ADCBGPWD:1;    // 6     ADC bandgap powerdown
    Uint16  ADCPWDN:1;     // 7     ADC powerdown
    Uint16  ADCBSYCHN:5;   // 12:8  ADC busy on a channel
    Uint16  ADCBSY:1;      // 13    ADC busy signal
    Uint16  ADCENABLE:1;   // 14    ADC enable
    Uint16  RESET:1;       // 15    ADC master reset
};


union ADCTRL1_REG {
   Uint16                all;
   struct ADCTRL1_BITS   bit;
};

struct COMPHYSTCTL_BITS{                // bits description
    Uint16  rsvd1:1;             	   // 0    reserved
    Uint16  COMP1_HYST_DISABLE:1;      // 1    Comparator 1 Hysteresis Disable
    Uint16  rsvd2:4;                   // 5:2  reserved
    Uint16  COMP2_HYST_DISABLE:1;      // 6    Comparator 2 Hysteresis Disable
    Uint16  rsvd3:4;                   // 10:7 reserved
    Uint16  COMP3_HYST_DISABLE:1;      // 11   Comparator 3 Hysteresis Disable
    Uint16  rsvd4:4;                   // 15:12 reserved
};

union COMPHYSTCTL_REG{
    Uint16      all;
    struct COMPHYSTCTL_BITS bit;
};




/*struct ADCTRL2_BITS {         // bits  description
    Uint16  EPWM_SOCB_SEQ2:1; // 0     EPWM compare B SOC mask for SEQ2
    Uint16  rsvd1:1;          // 1     reserved
    Uint16  INT_MOD_SEQ2:1;   // 2     SEQ2 Interrupt mode
    Uint16  INT_ENA_SEQ2:1;   // 3     SEQ2 Interrupt enable
    Uint16  rsvd2:1;          // 4     reserved
    Uint16  SOC_SEQ2:1;       // 5     Start of conversion for SEQ2
    Uint16  RST_SEQ2:1;       // 6     Reset SEQ2
    Uint16  EXT_SOC_SEQ1:1;   // 7     External start of conversion for SEQ1
    Uint16  EPWM_SOCA_SEQ1:1; // 8     EPWM compare B SOC mask for SEQ1
    Uint16  rsvd3:1;          // 9     reserved
    Uint16  INT_MOD_SEQ1:1;   // 10    SEQ1 Interrupt mode
    Uint16  INT_ENA_SEQ1:1;   // 11    SEQ1 Interrupt enable
    Uint16  rsvd4:1;          // 12    reserved
    Uint16  SOC_SEQ1:1;       // 13    Start of conversion trigger for SEQ1
    Uint16  RST_SEQ1:1;       // 14    Restart sequencer 1   
    Uint16  EPWM_SOCB_SEQ:1;  // 15    EPWM compare B SOC enable
};


union ADCTRL2_REG {
   Uint16                all;
   struct ADCTRL2_BITS   bit;
};
*/

/*struct ADCASEQSR_BITS {       // bits   description
    Uint16  SEQ1_STATE:4;     // 3:0    SEQ1 state
    Uint16  SEQ2_STATE:3;     // 6:4    SEQ2 state
    Uint16  rsvd1:1;          // 7      reserved
    Uint16  SEQ_CNTR:4;       // 11:8   Sequencing counter status 
    Uint16  rsvd2:4;          // 15:12  reserved  
};

union ADCASEQSR_REG {
   Uint16                 all;
   struct ADCASEQSR_BITS  bit;
};
*/
/*

struct ADCMAXCONV_BITS {      // bits  description
    Uint16  MAX_CONV1:4;      // 3:0   Max number of conversions
    Uint16  MAX_CONV2:3;      // 6:4   Max number of conversions    
    Uint16  rsvd1:9;          // 15:7  reserved 
};

union ADCMAXCONV_REG {
   Uint16                  all;
   struct ADCMAXCONV_BITS  bit;
};

*/
/*
struct ADCCHSELSEQ1_BITS {    // bits   description
    Uint16  CONV00:4;         // 3:0    Conversion selection 00
    Uint16  CONV01:4;         // 7:4    Conversion selection 01
    Uint16  CONV02:4;         // 11:8   Conversion selection 02
    Uint16  CONV03:4;         // 15:12  Conversion selection 03
};

union  ADCCHSELSEQ1_REG{
   Uint16                    all;
   struct ADCCHSELSEQ1_BITS  bit;
};
*/
/*
struct ADCCHSELSEQ2_BITS {    // bits   description
    Uint16  CONV04:4;         // 3:0    Conversion selection 04
    Uint16  CONV05:4;         // 7:4    Conversion selection 05
    Uint16  CONV06:4;         // 11:8   Conversion selection 06
    Uint16  CONV07:4;         // 15:12  Conversion selection 07
};

union  ADCCHSELSEQ2_REG{
   Uint16                    all;
   struct ADCCHSELSEQ2_BITS  bit;
};
*/
/*
struct ADCCHSELSEQ3_BITS {    // bits   description
    Uint16  CONV08:4;         // 3:0    Conversion selection 08
    Uint16  CONV09:4;         // 7:4    Conversion selection 09
    Uint16  CONV10:4;         // 11:8   Conversion selection 10
    Uint16  CONV11:4;         // 15:12  Conversion selection 11
};

union  ADCCHSELSEQ3_REG{
   Uint16                    all;
   struct ADCCHSELSEQ3_BITS  bit;
};
*/
/*
struct ADCCHSELSEQ4_BITS {    // bits   description
    Uint16  CONV12:4;         // 3:0    Conversion selection 12
    Uint16  CONV13:4;         // 7:4    Conversion selection 13
    Uint16  CONV14:4;         // 11:8   Conversion selection 14
    Uint16  CONV15:4;         // 15:12  Conversion selection 15
};

union  ADCCHSELSEQ4_REG {
   Uint16                    all;
   struct ADCCHSELSEQ4_BITS  bit;
};
*/
/*
struct ADCTRL3_BITS {         // bits   description
    Uint16   SMODE_SEL:1;     // 0      Sampling mode select
    Uint16   ADCCLKPS:4;      // 4:1    ADC core clock divider
    Uint16   ADCPWDN:1;       // 5      ADC powerdown
    Uint16   ADCBGRFDN:2;     // 7:6    ADC bandgap/ref power down
    Uint16   rsvd1:8;         // 15:8   reserved
}; 

union  ADCTRL3_REG {
   Uint16                all;
   struct ADCTRL3_BITS   bit;
};

*/
/*
struct ADCST_BITS {           // bits   description
    Uint16   INT_SEQ1:1;      // 0      SEQ1 Interrupt flag  
    Uint16   INT_SEQ2:1;      // 1      SEQ2 Interrupt flag
    Uint16   SEQ1_BSY:1;      // 2      SEQ1 busy status
    Uint16   SEQ2_BSY:1;      // 3      SEQ2 busy status
    Uint16   INT_SEQ1_CLR:1;  // 4      SEQ1 Interrupt clear
    Uint16   INT_SEQ2_CLR:1;  // 5      SEQ2 Interrupt clear
    Uint16   EOS_BUF1:1;      // 6      End of sequence buffer1
    Uint16   EOS_BUF2:1;      // 7      End of sequence buffer2
    Uint16   rsvd1:8;         // 15:8   reserved
};

                             
union  ADCST_REG {            
   Uint16             all;    
   struct ADCST_BITS  bit;    
};                           
*/
/*
struct ADCREFSEL_BITS {       // bits   description
	Uint16   rsvd1:14;        // 13:0   reserved  
	Uint16   REF_SEL:2;       // 15:14  Reference select
};
union ADCREFSEL_REG {
	Uint16		all;
	struct ADCREFSEL_BITS bit;
};
*/
/*
struct ADCOFFTRIM_BITS{       // bits   description
	int16	OFFSET_TRIM:9;    // 8:0    Offset Trim  
	Uint16	rsvd1:7;          // 15:9   reserved
};


union ADCOFFTRIM_REG{
	Uint16		all;
	struct ADCOFFTRIM_BITS bit;
};
*/
struct ADCINT_BITS {       // bits   description
    Uint16  ADCINT1:1;     // 0      ADC Interrupt Flag 1
    Uint16  ADCINT2:1;     // 1      ADC Interrupt Flag 2
    Uint16  ADCINT3:1;     // 2      ADC Interrupt Flag 3
    Uint16  ADCINT4:1;     // 3      ADC Interrupt Flag 4
    Uint16  ADCINT5:1;     // 4      ADC Interrupt Flag 5
    Uint16  ADCINT6:1;     // 5      ADC Interrupt Flag 6
    Uint16  ADCINT7:1;     // 6      ADC Interrupt Flag 7
    Uint16  ADCINT8:1;     // 7      ADC Interrupt Flag 8
    Uint16  ADCINT9:1;     // 8      ADC Interrupt Flag 9
    Uint16  rsvd1:7;       // 15:9   reserved
};

union ADCINT_REG {
   Uint16                 all;
   struct ADCINT_BITS     bit;
};

struct INTSEL1N2_BITS {       // bits   description
    Uint16  INT1SEL:5;        // 4:0    INTx EOC Source Select
    Uint16  INT1E:1;          // 5      INTx Interrupt Enable
    Uint16  INT1CONT:1;       // 6      INTx Continuous Mode Enable
    Uint16  rsvd1:1;          // 7      reserved
    Uint16  INT2SEL:5;        // 12:8   INTy EOC Source Select
    Uint16  INT2E:1;          // 13     INTy Interrupt Enable
    Uint16  INT2CONT:1;       // 14     INTy Continuous Mode Enable
    Uint16  rsvd2:1;          // 15     reserved
};

union INTSEL1N2_REG {
	Uint16                all;
    struct INTSEL1N2_BITS bit;
};


struct INTSEL3N4_BITS {       // bits   description
    Uint16  INT3SEL:5;        // 4:0    INTx EOC Source Select
    Uint16  INT3E:1;          // 5      INTx Interrupt Enable
    Uint16  INT3CONT:1;       // 6      INTx Continuous Mode Enable
    Uint16  rsvd1:1;          // 7      reserved
    Uint16  INT4SEL:5;        // 12:8   INTy EOC Source Select
    Uint16  INT4E:1;          // 13     INTy Interrupt Enable
    Uint16  INT4CONT:1;       // 14     INTy Continuous Mode Enable
    Uint16  rsvd2:1;          // 15     reserved
};

union INTSEL3N4_REG {
	Uint16                all;
    struct INTSEL3N4_BITS bit;
};


struct INTSEL5N6_BITS {       // bits   description
    Uint16  INT5SEL:5;        // 4:0    INTx EOC Source Select
    Uint16  INT5E:1;          // 5      INTx Interrupt Enable
    Uint16  INT5CONT:1;       // 6      INTx Continuous Mode Enable
    Uint16  rsvd1:1;          // 7      reserved
    Uint16  INT6SEL:5;        // 12:8   INTy EOC Source Select
    Uint16  INT6E:1;          // 13     INTy Interrupt Enable
    Uint16  INT6CONT:1;       // 14     INTy Continuous Mode Enable
    Uint16  rsvd2:1;          // 15     reserved
};

union INTSEL5N6_REG {
	Uint16                all;
    struct INTSEL5N6_BITS bit;
};


struct INTSEL7N8_BITS {       // bits   description
    Uint16  INT7SEL:5;        // 4:0    INTx EOC Source Select
    Uint16  INT7E:1;          // 5      INTx Interrupt Enable
    Uint16  INT7CONT:1;       // 6      INTx Continuous Mode Enable
    Uint16  rsvd1:1;          // 7      reserved
    Uint16  INT8SEL:5;        // 12:8   INTy EOC Source Select
    Uint16  INT8E:1;          // 13     INTy Interrupt Enable
    Uint16  INT8CONT:1;       // 14     INTy Continuous Mode Enable
    Uint16  rsvd2:1;          // 15     reserved
};

union INTSEL7N8_REG {
	Uint16                all;
    struct INTSEL7N8_BITS bit;
};


struct INTSEL9N10_BITS {      // bits   description
    Uint16  INT9SEL:5;        // 4:0    INTx EOC Source Select
    Uint16  INT9E:1;          // 5      INTx Interrupt Enable
    Uint16  INT9CONT:1;       // 6      INTx Continuous Mode Enable
    Uint16  rsvd1:1;          // 7      reserved
    Uint16  INT10SEL:5;       // 12:8   INTy EOC Source Select
    Uint16  INT10E:1;         // 13     INTy Interrupt Enable
    Uint16  INT10CONT:1;      // 14     INTy Continuous Mode Enable
    Uint16  rsvd2:1;          // 15     reserved
};

union INTSEL9N10_REG {
	Uint16                all;
    struct INTSEL9N10_BITS bit;
};
 struct SOCPRICTL_BITS {       // bits   description
	Uint16  SOCPRIORITY:5;    // 4:0    Start-of-conversion Priority
	Uint16  RRPOINTER:6;      // 10:5   Round Robin Pointer
	Uint16  rsvd1:5;          // 15:11  reserved
};

union SOCPRICTL_REG {
	Uint16                 all;
	struct SOCPRICTL_BITS  bit;
};

struct ADCSAMPLEMODE_BITS {   // bits   description
	Uint16 SIMULEN0:1;        // 0      SOC0 Simultaneous Sampling Enable
	Uint16 SIMULEN2:1;        // 1      SOC2 Simultaneous Sampling Enable
	Uint16 SIMULEN4:1;        // 2      SOC4 Simultaneous Sampling Enable
	Uint16 SIMULEN6:1;        // 3      SOC6 Simultaneous Sampling Enable
	Uint16 SIMULEN8:1;        // 4      SOC8 Simultaneous Sampling Enable
	Uint16 SIMULEN10:1;       // 5      SOC10 Simultaneous Sampling Enable
	Uint16 SIMULEN12:1;       // 6      SOC12 Simultaneous Sampling Enable
	Uint16 SIMULEN14:1;       // 7      SOC14 Simultaneous Sampling Enable
	Uint16 rsvd1:8;           //15:8    reserved
};

union ADCSAMPLEMODE_REG {
	Uint16  					all;
	struct ADCSAMPLEMODE_BITS   bit;
};

struct ADCINTSOCSEL1_BITS {   // bits   description
	Uint16 SOC0:2;            // 1:0      ADCINT Start-of-conversion Select
	Uint16 SOC1:2;			  // 3:2      ADCINT Start-of-conversion Select
	Uint16 SOC2:2;			  // 5:4      ADCINT Start-of-conversion Select
	Uint16 SOC3:2;		      // 7:6      ADCINT Start-of-conversion Select
	Uint16 SOC4:2;			  // 9:8      ADCINT Start-of-conversion Select
	Uint16 SOC5:2;            // 11:10	  ADCINT Start-of-conversion Select
	Uint16 SOC6:2;			  // 13:12 	  ADCINT Start-of-conversion Select
	Uint16 SOC7:2;			  // 15:14	  ADCINT Start-of-conversion Select
};

union ADCINTSOCSEL1_REG {
	Uint16                    all;
	struct ADCINTSOCSEL1_BITS bit;
};

struct ADCINTSOCSEL2_BITS {   // bits   description
	Uint16 SOC8:2;			  // 1:0  	  ADCINT Start-of-conversion Select
	Uint16 SOC9:2;			  // 3:2  	  ADCINT Start-of-conversion Select
	Uint16 SOC10:2;			  // 5:4  	  ADCINT Start-of-conversion Select
	Uint16 SOC11:2;           // 7:6  	  ADCINT Start-of-conversion Select
	Uint16 SOC12:2;			  // 9:8  	  ADCINT Start-of-conversion Select
	Uint16 SOC13:2;			  // 11:10	  ADCINT Start-of-conversion Select
	Uint16 SOC14:2;			  // 13:12	  ADCINT Start-of-conversion Select
	Uint16 SOC15:2;			  // 15:14	  ADCINT Start-of-conversion Select
};

union ADCINTSOCSEL2_REG {
	Uint16                    all;
	struct ADCINTSOCSEL2_BITS bit;
};

  struct ADCSOC_BITS {          // bits  description
	Uint16 SOC0:1;            // 0     Start-of-conversion for CONV0
	Uint16 SOC1:1;			  // 1     Start-of-conversion for CONV1
	Uint16 SOC2:1;			  // 2     Start-of-conversion for CONV2
	Uint16 SOC3:1;		      // 3     Start-of-conversion for CONV3
	Uint16 SOC4:1;			  // 4     Start-of-conversion for CONV4
	Uint16 SOC5:1;            // 5     Start-of-conversion for CONV5
	Uint16 SOC6:1;			  // 6     Start-of-conversion for CONV6
	Uint16 SOC7:1;			  // 7     Start-of-conversion for CONV7
	Uint16 SOC8:1;			  // 8     Start-of-conversion for CONV8
	Uint16 SOC9:1;			  // 9     Start-of-conversion for CONV9
	Uint16 SOC10:1;			  // 10    Start-of-conversion for CONV10
	Uint16 SOC11:1;           // 11    Start-of-conversion for CONV11
	Uint16 SOC12:1;			  // 12    Start-of-conversion for CONV12
	Uint16 SOC13:1;			  // 13    Start-of-conversion for CONV13
	Uint16 SOC14:1;			  // 14    Start-of-conversion for CONV14
	Uint16 SOC15:1;			  // 15    Start-of-conversion for CONV15
};

union ADCSOC_REG {
	Uint16                    all;
	struct ADCSOC_BITS        bit;
};

struct ADCSOCxCTL_BITS {      // bits  description
	Uint16 ACQPS:6;           // 5:0   Acquisition Pulse Size
	Uint16 CHSEL:4;           // 9:6   SOCx Channel Select
	Uint16 rsvd1:1;           // 10    reserved
	Uint16 TRIGSEL:5;         // 15:11 SOCx Trigger Select
};

union ADCSOCxCTL_REG {
	Uint16                  all;
	struct ADCSOCxCTL_BITS  bit;
};

struct ADCREFTRIM_BITS{       	// bits   description
	Uint16	BG_FINE_TRIM:4;   	// 3:0    Coarse trim for internal BG
	Uint16	BG_COARSE_TRIM:5;   // 8:4    Fine trim for internal BG
	Uint16	EXTREF_FINE_TRIM:5;	// 13:9	  Fine trim for external reference
	Uint16	rsvd1:2;          	// 15:14  reserved
};

union ADCREFTRIM_REG{
	Uint16		all;
	struct ADCREFTRIM_BITS bit;
};

struct ADCOFFTRIM_BITS{       // bits   description
	int16	OFFTRIM:9;        // 8:0    Offset Trim
	Uint16	rsvd1:7;          // 15:9   reserved
};

union ADCOFFTRIM_REG{
	Uint16		all;
	struct ADCOFFTRIM_BITS bit;
};

//---------------------------------------------------------------------------
// ADC Register Definitions:

/*struct ADC_REGS {
    union ADCTRL1_REG      ADCTRL1;       // ADC Control 1
    union ADCTRL2_REG      ADCTRL2;       // ADC Control 2
    union ADCMAXCONV_REG   ADCMAXCONV;    // Max conversions
    union ADCCHSELSEQ1_REG ADCCHSELSEQ1;  // Channel select sequencing control 1
    union ADCCHSELSEQ2_REG ADCCHSELSEQ2;  // Channel select sequencing control 2
    union ADCCHSELSEQ3_REG ADCCHSELSEQ3;  // Channel select sequencing control 3
    union ADCCHSELSEQ4_REG ADCCHSELSEQ4;  // Channel select sequencing control 4
    union ADCASEQSR_REG    ADCASEQSR;     // Autosequence status register
    Uint16                 ADCRESULT0;    // Conversion Result Buffer 0
    Uint16                 ADCRESULT1;    // Conversion Result Buffer 1
    Uint16                 ADCRESULT2;    // Conversion Result Buffer 2
    Uint16                 ADCRESULT3;    // Conversion Result Buffer 3
    Uint16                 ADCRESULT4;    // Conversion Result Buffer 4
    Uint16                 ADCRESULT5;    // Conversion Result Buffer 5
    Uint16                 ADCRESULT6;    // Conversion Result Buffer 6
    Uint16                 ADCRESULT7;    // Conversion Result Buffer 7
    Uint16                 ADCRESULT8;    // Conversion Result Buffer 8
    Uint16                 ADCRESULT9;    // Conversion Result Buffer 9
    Uint16                 ADCRESULT10;   // Conversion Result Buffer 10
    Uint16                 ADCRESULT11;   // Conversion Result Buffer 11
    Uint16                 ADCRESULT12;   // Conversion Result Buffer 12
    Uint16                 ADCRESULT13;   // Conversion Result Buffer 13
    Uint16                 ADCRESULT14;   // Conversion Result Buffer 14
    Uint16                 ADCRESULT15;   // Conversion Result Buffer 15
    union ADCTRL3_REG      ADCTRL3;       // ADC Control 3  
    union ADCST_REG        ADCST;         // ADC Status Register
    Uint16				   rsvd1;
    Uint16                 rsvd2;
    union ADCREFSEL_REG    ADCREFSEL;     // Reference Select Register
    union ADCOFFTRIM_REG   ADCOFFTRIM;    // Offset Trim Register
};

*/

struct ADC_REGS {
	//union  ADCCTL1_REG           ADCCTL1;         // ADC Control 1

	union ADCTRL1_REG      		ADCTRL1;       // ADC Control 1
	
    Uint16                       rsvd1[3];        // reserved
	union  ADCINT_REG            ADCINTFLG;       // ADC Interrupt Flag
	union  ADCINT_REG            ADCINTFLGCLR;    // ADC Interrupt Flag Clear
	union  ADCINT_REG            ADCINTOVF;       // ADC Interrupt Overflow
	union  ADCINT_REG            ADCINTOVFCLR;    // ADC Interrupt Overflow Clear
	union  INTSEL1N2_REG         INTSEL1N2;       // ADC Interrupt 1 and 2 Selection
	union  INTSEL3N4_REG         INTSEL3N4;       // ADC Interrupt 3 and 4 Selection
	union  INTSEL5N6_REG         INTSEL5N6;       // ADC Interrupt 5 and 6 Selection
	union  INTSEL7N8_REG         INTSEL7N8;       // ADC Interrupt 7 and 8 Selection
	union  INTSEL9N10_REG     	 INTSEL9N10;      // ADC Interrupt 9 and 10 Selection
	Uint16                       rsvd2[3];        // reserved
	union  SOCPRICTL_REG         SOCPRICTL;       // ADC SOC Priority Control
	Uint16                       rsvd3;           // reserved
	union  ADCSAMPLEMODE_REG     ADCSAMPLEMODE;   // ADC Sampling Mode
	Uint16                       rsvd4;           // reserved
	union  ADCINTSOCSEL1_REG     ADCINTSOCSEL1;   // ADC Interrupt SOC Selection 1
	union  ADCINTSOCSEL2_REG     ADCINTSOCSEL2;   // ADC Interrupt SOC Selection 2
	Uint16                       rsvd5[2];        // reserved
	union  ADCSOC_REG            ADCSOCFLG1;      // ADC SOC Flag 1
	Uint16                       rsvd6;           // reserved
	union  ADCSOC_REG            ADCSOCFRC1;      // ADC SOC Flag Force 1
	Uint16                       rsvd7;           // reserved
	union  ADCSOC_REG            ADCSOCOVF1;      // ADC SOC Overflow 1
	Uint16						 rsvd8;           // reserved
	union  ADCSOC_REG            ADCSOCOVFCLR1;	  // ADC SOC Overflow Clear 1
	Uint16						 rsvd9;			  // reserved
	union  ADCSOCxCTL_REG        ADCSOC0CTL;	  // ADC SOC0 Control
	union  ADCSOCxCTL_REG		 ADCSOC1CTL;	  // ADC SOC1 Control
	union  ADCSOCxCTL_REG        ADCSOC2CTL;	  // ADC SOC2 Control
	union  ADCSOCxCTL_REG		 ADCSOC3CTL;	  // ADC SOC3 Control
	union  ADCSOCxCTL_REG		 ADCSOC4CTL;	  // ADC SOC4 Control
	union  ADCSOCxCTL_REG		 ADCSOC5CTL;	  // ADC SOC5 Control
	union  ADCSOCxCTL_REG		 ADCSOC6CTL;	  // ADC SOC6 Control
	union  ADCSOCxCTL_REG		 ADCSOC7CTL;      // ADC SOC7 Control
	union  ADCSOCxCTL_REG		 ADCSOC8CTL;	  // ADC SOC8 Control
	union  ADCSOCxCTL_REG		 ADCSOC9CTL;	  // ADC SOC9 Control
	union  ADCSOCxCTL_REG        ADCSOC10CTL;	  // ADC SOC10 Control
	union  ADCSOCxCTL_REG		 ADCSOC11CTL;	  // ADC SOC11 Control
	union  ADCSOCxCTL_REG		 ADCSOC12CTL;	  // ADC SOC12 Control
	union  ADCSOCxCTL_REG		 ADCSOC13CTL;	  // ADC SOC13 Control
	union  ADCSOCxCTL_REG		 ADCSOC14CTL;	  // ADC SOC14 Control
	union  ADCSOCxCTL_REG		 ADCSOC15CTL;	  // ADC SOC15 Control
	Uint16                       rsvd10 [16];     // reserved
    union  ADCREFTRIM_REG        ADCREFTRIM;      // Reference Trim Register
    union  ADCOFFTRIM_REG        ADCOFFTRIM;      // Offset Trim Register
    Uint16                       rsvd11 [10];     // reserved
	union  COMPHYSTCTL_REG       COMPHYSTCTL;     // COMP Hysteresis Control Register
	Uint16                       rsvd12 [3];      // reserved
};


struct ADC_RESULT_MIRROR_REGS
{
    Uint16                 ADCRESULT0;    // Conversion Result Buffer 0
    Uint16                 ADCRESULT1;    // Conversion Result Buffer 1
    Uint16                 ADCRESULT2;    // Conversion Result Buffer 2
    Uint16                 ADCRESULT3;    // Conversion Result Buffer 3
    Uint16                 ADCRESULT4;    // Conversion Result Buffer 4
    Uint16                 ADCRESULT5;    // Conversion Result Buffer 5
    Uint16                 ADCRESULT6;    // Conversion Result Buffer 6
    Uint16                 ADCRESULT7;    // Conversion Result Buffer 7
    Uint16                 ADCRESULT8;    // Conversion Result Buffer 8
    Uint16                 ADCRESULT9;    // Conversion Result Buffer 9
    Uint16                 ADCRESULT10;   // Conversion Result Buffer 10
    Uint16                 ADCRESULT11;   // Conversion Result Buffer 11
    Uint16                 ADCRESULT12;   // Conversion Result Buffer 12
    Uint16                 ADCRESULT13;   // Conversion Result Buffer 13
    Uint16                 ADCRESULT14;   // Conversion Result Buffer 14
    Uint16                 ADCRESULT15;   // Conversion Result Buffer 15
};

//---------------------------------------------------------------------------
// ADC External References & Function Declarations:
//
extern volatile struct ADC_REGS AdcRegs;
extern volatile struct ADC_RESULT_MIRROR_REGS AdcMirror;


#ifdef __cplusplus
}
#endif /* extern "C" */


#endif  // end of DSP280x_ADC_H definition

//===========================================================================
// End of file.
//===========================================================================
