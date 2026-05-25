/**
 * System Driver Source File
 * 
 * @file system.c
 * 
 * @ingroup systemdriver
 * 
 * @brief This file contains the API implementation for the System driver.
 *
 * @version Driver Version 1.0.2
 *
 * @version Package Version 1.0.3
*/

/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/

#include "../system.h"

void PMD_Initialize(void);


void SYSTEM_Initialize(void)
{
    CLOCK_Initialize();
    PIN_MANAGER_Initialize();
    ADC_Initialize();
    TMR2_Initialize();
    PMD_Initialize();
    VDDIO2_Initialize();
    MTOUCH_Initialize();
    INTERRUPT_Initialize();
}

void PMD_Initialize(void)
{
    //IOCMD IOC disabled; CLKRMD CLKR disabled; SCANMD SCANNER disabled; CRCMD CRC disabled; FVRMD FVR disabled; SYSCMD SYSCLK enabled; HLVDMD HLVD disabled; 
    PMD0 = 0x7B;
    //TMR0MD TMR0 disabled; TMR1MD TMR1 disabled; TMR2MD TMR2 enabled; TMR3MD TMR3 disabled; TMR4MD TMR4 disabled; TMR6MD TMR6 disabled; CM1MD CM1 disabled; ZCD1MD ZCD1 disabled; 
    PMD1 = 0xFB;
    //ADCMD ADC enabled; DAC1MD DAC1 disabled; CWG1MD CWG1 disabled; CM2MD CM2 disabled; ACTMD ACT disabled; NCO1MD NCO1 disabled; CCP1MD CCP1 disabled; CCP2MD CCP2 disabled; 
    PMD2 = 0xFD;
    //SPI2MD SPI2 disabled; SPI1MD SPI1 disabled; I2C1MD I2C1 disabled; PWM1MD PWM1 disabled; PWM2MD PWM2 disabled; PWM3MD PWM3 disabled; U1MD UART1 disabled; U2MD UART2 disabled; 
    PMD3 = 0xFF;
    //CLC1MD CLC1 disabled; CLC2MD CLC2 disabled; CLC3MD CLC3 disabled; CLC4MD CLC4 disabled; DMA1MD DMA1 disabled; DMA2MD DMA2 disabled; DMA3MD DMA3 disabled; I2C2MD I2C2 disabled; 
    PMD4 = 0xFF;
    //DMA4MD DMA4 disabled; CLC5MD CLC5 disabled; CLC6MD CLC6 disabled; CLC7MD CLC7 disabled; CLC8MD CLC8 disabled; ZCD2MD ZCD2 disabled; TU16BMD UT16B disabled; TU16AMD UT16A disabled; 
    PMD5 = 0xFF;
    //PORTWMD PORTW disabled; 
    PMD6 = 0x1;
}

