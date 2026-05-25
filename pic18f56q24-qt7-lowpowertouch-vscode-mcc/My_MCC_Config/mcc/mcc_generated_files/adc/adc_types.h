/**
 * ADC Type Definitions Header File
 *
 * @file adc_types.h
 *
 * @defgroup adc ADC
 *
 * @brief This file provides type definitions for the ADC module.
 *
 * @version ADC Driver Version 2.0.1
 * 
 * @version ADC Package Version 2.0.3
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

#ifndef ADC_TYPES_H
#define	ADC_TYPES_H

// Section: Macros

/**
 @ingroup adc
 @brief ADC resolution value.
*/
#define ADC_RESOLUTION 10U

/**
 @ingroup adc
 @brief ADC bit set value.
*/
#define ADC_BIT_SET 1U

/**
 @ingroup adc
 @brief ADC bit clear value.
*/
#define ADC_BIT_CLEAR 0U

// Section: Types

/**
 @ingroup adc
 @typedef adc_result_t
 @brief ADC conversion result type.
*/
typedef int16_t adc_result_t;

/**
 @ingroup adc
 @typedef adc_accumulate_t
 @brief ADC conversion accumulator type.
*/
typedef int32_t adc_accumulate_t;

/**
 @ingroup adc
 @typedef adc_threshold_t
 @brief ADC conversion threshold type.
*/
typedef int16_t adc_threshold_t;

/**
 @ingroup adc
 @typedef adc_repeat_count_t
 @brief ADC conversion repeat count type.
*/
typedef uint8_t adc_repeat_count_t;

// Section: Enumerations

/**
 * @ingroup adc
 * @enum adc_channel_t
 * @brief Enumeration that describes the available ADC channels.
*/
typedef enum
{
    ADC_CHANNEL_VDDIO2_BY_10 =  0x39, /**< VDDIO2_by_10*/ 
    ADC_CHANNEL_ADCG1 =  0x3a, /**< ADCG1*/ 
    ADC_CHANNEL_VSS =  0x3b, /**< VSS*/ 
    ADC_CHANNEL_TEMP =  0x3c, /**< Temp*/ 
    ADC_CHANNEL_DAC1OUT =  0x3d, /**< DAC1OUT*/ 
    ADC_CHANNEL_FVR_BUFFER1 =  0x3e, /**< FVR_Buffer1*/ 
    ADC_CHANNEL_FVR_BUFFER2 =  0x3f, /**< FVR_Buffer2*/ 
    ADC_CHANNEL_ANA0 =  0x0 /**< IO_RA0: RA0*/ 
} adc_channel_t;

/**
 * @ingroup adc
 * @typedef adc_computation_mode_t
 * @brief Enumeration for the ADC computation modes.
 */
typedef enum
{
    ADC_BASIC = 0x0, /**< Basic_mode*/  
    ADC_SERIES_ACCUMULATE = 0x1, /**< Accumulate_mode*/  
    ADC_SERIES_AVERAGE = 0x2, /**< Average_mode*/  
    ADC_BURST_AVERAGE = 0x3, /**< Burst_average_mode*/  
    ADC_LOW_PASS_FILTER = 0x4 /**< Low_pass_filter_mode*/  
} adc_computation_mode_t;

/**
 * @ingroup adc
 * @typedef adc_calculation_mode_t
 * @brief Enumeration for the ADC error calculation modes.
 */
typedef enum
{
    ADC_FIRST_DERIVATIVE_OF_SINGLE_MEASUREMENT = 0x0, /**< First Derivative Of Single Measurement*/  
    ADC_ACTUAL_RESULT_VS_SETPOINT = 0x1, /**< Actual Result Vs Setpoint*/  
    ADC_ACTUAL_RESULT_VS_FILTERED_VALUE = 0x2, /**< Actual Result Vs Filtered Value*/  
    ADC_FIRST_DERIVATIVE_OF_FILTERED_VALUE = 0x4, /**< First Derivative Of Filtered Value*/  
    ADC_FILTERED_VALUE_VS_SETPOINT = 0x5 /**< Filtered Value Vs Setpoint*/  
} adc_calculation_mode_t;

/**
 * @ingroup adc
 * @typedef adc_threshold_mode_t 
 * @brief Enumeration for the ADC threshold modes.
 */
typedef enum
{
    ADC_NEVER_INTERRUPT = 0x0, /**< Disabled*/  
    ADC_BELOW_LOWER_THRESHOLD = 0x1, /**< ADERR < ADLTH*/  
    ADC_ABOVE_LOWER_THRESHOLD = 0x2, /**< ADERR >= ADLTH*/  
    ADC_INSIDE_LOWER_AND_UPPER_THRESHOLD = 0x3, /**< ADERR > ADLTH And ADERR < ADUTH*/  
    ADC_OUTSIDE_LOWER_AND_UPPER_THRESHOLD = 0x4, /**< ADERR < ADLTH Or ADERR > ADUTH*/  
    ADC_BELOW_UPPER_THRESHOLD = 0x5, /**< ADERR <= ADUTH*/  
    ADC_ABOVE_UPPER_THRESHOLD = 0x6, /**< ADERR > ADUTH*/  
    ADC_ALWAYS_INTERRUPT = 0x7 /**< Enabled*/  
} adc_threshold_mode_t ;

/**
 * @ingroup adc
 * @typedef adc_trigger_source_t 
 * @brief Enumeration for the ADC auto-trigger sources.
 */
typedef enum
{
    ADC_TRIGGER_SOURCE_DISABLED = 0x0, /**< Disabled*/
    ADC_TRIGGER_SOURCE_ADACTPPS = 0x1, /**< ADACTPPS*/
    ADC_TRIGGER_SOURCE_TMR0 = 0x2, /**< TMR0*/
    ADC_TRIGGER_SOURCE_TMR1 = 0x3, /**< TMR1*/
    ADC_TRIGGER_SOURCE_TMR2 = 0x4, /**< TMR2*/
    ADC_TRIGGER_SOURCE_TMR3 = 0x5, /**< TMR3*/
    ADC_TRIGGER_SOURCE_TMR4 = 0x6, /**< TMR4*/
    ADC_TRIGGER_SOURCE_TMR6 = 0x7, /**< TMR6*/
    ADC_TRIGGER_SOURCE_CCP1_OUT = 0x8, /**< CCP1_OUT*/
    ADC_TRIGGER_SOURCE_CCP2_OUT = 0x9, /**< CCP2_OUT*/
    ADC_TRIGGER_SOURCE_PWM1_OUT1 = 0xa, /**< PWM1-OUT1*/
    ADC_TRIGGER_SOURCE_PWM1_OUT2 = 0xb, /**< PWM1-OUT2*/
    ADC_TRIGGER_SOURCE_PWM2_OUT1 = 0xc, /**< PWM2-OUT1*/
    ADC_TRIGGER_SOURCE_PWM2_OUT2 = 0xd, /**< PWM2-OUT2*/
    ADC_TRIGGER_SOURCE_PWM3_OUT1 = 0xe, /**< PWM3-OUT1*/
    ADC_TRIGGER_SOURCE_PWM3_OUT2 = 0xf, /**< PWM3-OUT2*/
    ADC_TRIGGER_SOURCE_NCO1_OUT = 0x10, /**< NCO1_OUT*/
    ADC_TRIGGER_SOURCE_C1_OUT = 0x11, /**< C1_OUT*/
    ADC_TRIGGER_SOURCE_C2_OUT = 0x12, /**< C2_OUT*/
    ADC_TRIGGER_SOURCE_IOC = 0x13, /**< IOC*/
    ADC_TRIGGER_SOURCE_CLC1 = 0x14, /**< CLC1*/
    ADC_TRIGGER_SOURCE_CLC2 = 0x15, /**< CLC2*/
    ADC_TRIGGER_SOURCE_CLC3 = 0x16, /**< CLC3*/
    ADC_TRIGGER_SOURCE_CLC4 = 0x17, /**< CLC4*/
    ADC_TRIGGER_SOURCE_CLC5 = 0x18, /**< CLC5*/
    ADC_TRIGGER_SOURCE_CLC6 = 0x19, /**< CLC6*/
    ADC_TRIGGER_SOURCE_CLC7 = 0x1a, /**< CLC7*/
    ADC_TRIGGER_SOURCE_CLC8 = 0x1b, /**< CLC8*/
    ADC_TRIGGER_SOURCE_ADERRH = 0x1c, /**< ADERRH*/
    ADC_TRIGGER_SOURCE_ADRESH = 0x1d, /**< ADRESH*/
    ADC_TRIGGER_SOURCE_ADPCH = 0x1e, /**< ADPCH*/
    ADC_TRIGGER_SOURCE_TU16A_OUT = 0x1f, /**< TU16A_OUT*/
    ADC_TRIGGER_SOURCE_TU16B_OUT = 0x20, /**< TU16B_OUT*/
    ADC_TRIGGER_SOURCE_PORTW_IOC_RW0 = 0x21, /**< PORTW IOC RW0*/
    ADC_TRIGGER_SOURCE_PORTW_IOC_RW1 = 0x22, /**< PORTW IOC RW1*/
    ADC_TRIGGER_SOURCE_PORTW_IOC_RW2 = 0x23, /**< PORTW IOC RW2*/
    ADC_TRIGGER_SOURCE_PORTW_IOC_RW3 = 0x24, /**< PORTW IOC RW3*/
    ADC_TRIGGER_SOURCE_PORTW_IOC_RW4 = 0x25, /**< PORTW IOC RW4*/
    ADC_TRIGGER_SOURCE_PORTW_IOC_RW5 = 0x26, /**< PORTW IOC RW5*/
    ADC_TRIGGER_SOURCE_PORTW_IOC_RW6 = 0x27, /**< PORTW IOC RW6*/
    ADC_TRIGGER_SOURCE_PORTW_IOC_RW7 = 0x28 /**< PORTW IOC RW7*/
} adc_trigger_source_t ;

/**
 * @ingroup adc
 * @typedef adc_conversion_stage_t
 * @brief Enumeration for the ADC conversion stage statuses.
 */
typedef enum
{
    ADC_NOT_CONVERTING = 0x0, /**< Not Converting*/  
    ADC_1ST_PRECHARGE = 0x1, /**< 1st Precharge*/  
    ADC_1ST_ACQUISITION = 0x2, /**< 1st Acquisition*/  
    ADC_1ST_CONVERSION = 0x3, /**< 1st Conversion*/  
    ADC_SUSPENDED_BETWEEN_1ST_AND_2ND_SAMPLE = 0x4, /**< Suspended Between 1st And 2nd Sample*/  
    ADC_2ND_PRECHARGE = 0x5, /**< 2nd Precharge*/  
    ADC_2ND_ACQUISITION = 0x6, /**< 2nd Acquisition*/  
    ADC_2ND_CONVERSION = 0x7 /**< 2nd Conversion*/  
} adc_conversion_stage_t;

#endif // ADC_TYPES_H