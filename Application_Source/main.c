#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "./../Special_Libraries/cmsis_gcc.h"
#include "user_cfg.h"

void init_peri_Clock_Config();
void init_peri_Clock_Config1();
void clock_config(void);
void Delay(int32_t delayNumber);

volatile uint16_t chanresult3 = 0;
volatile uint16_t chanresult1 = 0;
volatile uint16_t chanresult2 = 0;
#define TIMER_PERIOD_MSEC1   100U
#define TIMER_PERIOD2 100U

void init_peri_Clock_Config2(void);
uint32_t duty_25 = 25;
uint32_t duty_75 = 75;

int main()
{  
    /* HF CLOCK divider init*/
    clock_config();

	/* Configure P2.1 for ADC*/
	*((uint32_t *)0x40040208) &= ~(0x7 << 3u); // clear drive mode of P2.1 to analog mode -> GPIO2.1.PC

    // GPIO pin 1.2 for PWM output
	*((uint32_t *)0x40040100) = (1 << 2); // Set default output value of P1.2 to 1 GPIO_PRT1_DR
    *((uint32_t *)0x40040108) = (6 << 6); // Set drive mode of P1.2 to Digital OP Push Pull GPIO_PRT1_PC
    *((uint32_t *)0x40020100) = (8 << 8); // Assign GPIO to PWM output by selecting the MUX in HSIOM_PORT_SEL1 Register
   
    /* P5.5 -> IN2 = 1, P5.3 -> IN1 = 0 (direction). Keep direction pins as GPIO outputs */
    GPIO_write((GPIO_PRT_Type*)0x40040500, 5, 1);
    GPIO_SetDrivemode((GPIO_PRT_Type*)0x40040500, 5, 6);
    GPIO_SetHSIOM((GPIO_PRT_Type*)0x40040500, 5, HSIOM_SEL_GPIO);

    GPIO_write((GPIO_PRT_Type*)0x40040500, 3, 0);
    GPIO_SetDrivemode((GPIO_PRT_Type*)0x40040500, 3, 6);
    GPIO_SetHSIOM((GPIO_PRT_Type*)0x40040500, 3, HSIOM_SEL_GPIO);

	/* Peripheral clock initializatio Timer3 for PWM */
    init_peri_Clock_Config2();

    *((uint32_t *)0x40200000) &= ~(1 << 3); // Disable Timer 3  in TCPWM_CTRL Register

    *((uint32_t *)0x402001C8) = 0; // Clear the counter register of  TCPWM3 TCPWM_CNT3_COUNTER Register

    *((uint32_t *)0x402001E8) = 0x31; // Setting Line out behaviour in CC_MATCH_MODE and OVERFLOW_MODE in  TCPWM3 TCPWM_CNT3_TR_CTRL2 Register

    *((uint32_t *)0x402001D4) = (TIMER_PERIOD2 - 1); // Set the Period Register of TCPWM3 TCPWM_CNT3_PERIOD Register

    *((uint32_t *)0x402001CC) = 0; // Compare register TCPWM3, TCPWM_CNT3_CC Regsiter set to 0 initially

    *((uint32_t *)0x402001C0) |= (4 << 24) | (1 << 3); // Mode (PWM Mode) configuration,Continuous mode by default Bit position 18, and PWM_STOP_ON_KILL of for TCPWM3, TCPWM_CNT3_CTRL Regsiter

    *((uint32_t *)0x40200000) |= (1 << 3); // Enable Timer 3  in TCPWM_CTRL Register

    *((uint32_t *)0x40200008) |= (1 << 11); // Reload trigger in TCPWM_CMD Register


	/* Peripheral clock initializatio ADC CLK*/
    init_peri_Clock_Config();

	 /* Peripheral clock initializatio Timer 2 1kHz*/
    init_peri_Clock_Config1();

    /*TIMER 2 - INTERRUPT*/
	*((uint32_t *)0xE000E410) = (1 << 30); //Timer 2 IRQn=19 Priority  1 set
	*((uint32_t *)0xE000E280) = 0xFFFFFFFF; //NVIC Clear Pending IRQs
	*((uint32_t *)0xE000E100) = (1 << 19); //NVIC_EnableIRQ 19 
	
    /*TIMER 2 - INIT*/
    *((uint32_t *)0x40200000) &=~ (1<< 2); //Disable Timer 2  in TCPWM_CTRL Register

    *((uint32_t *)0x40200188) = 0; //Clear the counter register of  TCPWM2 TCPWM_CNT2_COUNTER Register

    *((uint32_t *)0x402001A8) = 0; //Clear the  register of  TCPWM2 TCPWM_CNT2_TR_CTRL2 Register

	*((uint32_t *)0x40200194)  = (TIMER_PERIOD_MSEC1-1); //Set the Period Register of TCPWM2 TCPWM_CNT2_PERIOD Register

	*((uint32_t *)0x40200180) |= (0 << 24); //Mode configuration of for TCPWM2, TCPWM_CNT2_CTRL Regsiter 

	*((uint32_t *)0x402001B8) |= (1 << 0); // Set  interrupt mask  by enabling the Interrupt in TCPWM_CNT2_INTR_MASK Register for TCPWM2

	*((uint32_t *)0x402001B0) |= (1<<0); //Clear any previoius interrupt in  interrupt register in TCPWM_CNT2_INTR Register of TCPWM2 

    *((uint32_t *)0x40200000) |= (1<< 2); //Enable Timer 2  in TCPWM_CTRL Register

    *((uint32_t *)0x40200008) = (1 << 26); //Triger start Timer 2  in TCPWM_CMD Register


	/*ADC INIT*/
	//SAR_CTRL  4-> Vref=VDDA/2V, 7->BypassEn, 9->NEG_SEL=Vref, 30->SAR_SEQ=Disable, 31->SAR_En=1
	*((uint32_t*)0x403A0000) |= ((0x6 << 4) | 
								 (0x1 << 7) | 
								 (0x7 << 9) | 
								 (0x1 << 30)| 
								 (0x1 << 31));

	// SAR_MUX_SWITCH0 -> select Vplus to P2.1
	*((uint32_t*)0x403A0300) = (0x1<<1u); 

	//SAR_SAMPLE_CTRL 1->Left/Right Align, 2->SingleEnded=Unsigned, 16->Continuous=True
	*((uint32_t*)0x403A0004) |= (0x0 << 1) | 
								(0x0 << 2) |
								(0x1 << 16);
	
	//SAMPLE_TIME01 -> set Time0 to 10 sampling adc clock cycles
	*((uint32_t*)0x403A0010) |= (0xA);
	
	// SAR_CHAN0_CONFIG -> 0-6 ->pin and port address to P2.1, 12&13->SAMPLE_TIME=0, 9->RESOLUTION=MAX(12)
	*((uint32_t*)0x403A0080) =  (0x1 << 0)  |
								(0x0 << 4) |
								(0x0 << 9) |
								(0x0 << 12);

								
	//SAR_CHAN_EN -> Channel 0 enable
	*((uint32_t*)0x403A0020) = (0x1<<0);

    enable_irq();

    for(;;)
    {

		// SAR_INTR-> check for EOS -Wail till ADC completes conversion
		while( (*((uint32_t*)0x403A0210) & 0x1) != 0x1) 
        { }

		// SAR_CHAN_RESULT0 -> Read result
		chanresult1 = (uint16_t)((*(uint32_t*)0x403A0180) & 0xFFF); 

		Delay(5000);
    }

    return 0;
}

/*Delay with simple for loops*/
void Delay(int32_t delayNumber)
{
    for(int32_t i=0; i<delayNumber; i++);
    for(int32_t i=0; i<delayNumber; i++);
}

/*Timer 2 interrupt*/
void tcpwm_interrupts_2_IRQHandler(void)
{
    uint32_t chanresult;
    /* Clear the terminal count interrupt */
    *((uint32_t *)0x402001B0) |= (1<<0); //clear interrupt  interrupt in TCPWM_CNT2_INTR
    for(int i=0;i<=10;i++){
        chanresult += (uint16_t)((*(uint32_t*)0x403A0180) & 0xFFF); 
    }
    chanresult = chanresult / 10; // Averaging the 10 ADC readings

    if (chanresult < 1000)
	{
        *((volatile uint32_t *)0x402001CC) = (uint32_t)duty_75;
	}
	else if (chanresult > 1500)
	{
        *((volatile uint32_t *)0x402001CC) = (uint32_t)duty_25;
	}
}

/*Peripheral clock initilizations*/
void init_peri_Clock_Config()
{
	/* ADC CLOCK CONFIGURATION*/
	*((uint32_t *)0x40010000) = (1<<30)|(1<<6)|(1<<0); // Disable the Divider 1 using PERI_DIV_CMD 
	*((uint32_t *)0x40010304) = (2 - 1) << 8 ; //Set the divider value in PERI_DIV_16_CTL1, We are configuring Divider 1 to 12MHz
	*((uint32_t *)0x40010000) |= (1<<31) |(3<<14) |(63<<8) |(1<<6)|(1<<0); //PERI_DIV_CMD 
	*((uint32_t *)0x40010148) = (1<<6)|(1<<0); // Specify Divider type 7:6 and Selected Divider 3:0 (Divider 1) in register PERI_PCLK_CTL18 ADC is PERIPHERAL 18
}
/*Peripheral clock initilizations*/
void init_peri_Clock_Config1()
{
    //TIMER 2 TIMER- CLOCK
    *((uint32_t *)0x40010000) = (1<<30); // Disable the Divider using PERI_DIV_CMD 
    //1KHz
    *((uint32_t *)0x4001030C) = (24000 - 1) << 8 ; //Set the divider value in PERI_DIV_16_CTL3, We are configuring Divider 3 

    *((uint32_t *)0x40010000) |= (1<<31) |(3<<14) |(63<<8) |(1<<6) | (3 << 0); //PERI_DIV_CMD 
    //Enable the divder 31:bit, Keep 3 at 15:14 and 63 13:8 this selects the HFCLK as reference , Select 16 bit divider 7:6, and Select the divider no 3 using 5:0;

    *((uint32_t *)0x40010120) = (1<<6)|(3<<0); // Specify Divider type 7:6 and Selected Divider 3:0 in register PERI_PCLK_CTL8 TCPWM2 is PERIPHERAL 8

}

void init_peri_Clock_Config2()
{
    // TIMER 3 PWM- CLOCK
    *((uint32_t *)0x40010000) = (1 << 30) | (1 << 6) | (0 << 0); // Disable the Divider 0 using PERI_DIV_CMD

    *((uint32_t *)0x40010300) = (240 - 1) << 8; // Set the divider value in PERI_DIV_16_CTL0, We are configuring Divider 0

    *((uint32_t *)0x40010000) |= (1 << 31) | (3 << 14) | (63 << 8) | (1 << 6) | (0 << 0); // PERI_DIV_CMD
    // Enable the divder 31:bit, Keep 3 at 15:14 and 63 13:8 this selects the HFCLK as reference , Select 16 bit divider 7:6, and Select the divider number 0 using 5:0

    *((uint32_t *)0x40010124) = (1 << 6) | (0 << 0); // Specify Divider type 7:6 and Selected Divider 3:0 (Divider 0) in register PERI_PCLK_CTL9 TCPWM3 is PERIPHERAL 9
}

void clock_config(void)
{
    *((uint32_t *)0x40030F08) = (0<<0); //selecting IMO clock frequency of 24MHz in CLK_IMO_ SELECT register.
    //*((uint32_t *)0x40030030)=(1<<31);//enbale the the IMO CLOCK Using CLK_IMO_CONFIG. By default it is one so no need to set this.
    *((uint32_t *)0x40030028)  = (0<<0)| (0<<2); //Selecting HFCLK_SEL as IMO[1:0] and HFCLK_DIV as '0'[3:2] in CLk_SELECT register.

}