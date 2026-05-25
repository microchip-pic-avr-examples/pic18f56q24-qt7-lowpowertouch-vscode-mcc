/*
    MICROCHIP SOFTWARE NOTICE AND DISCLAIMER:

    Subject to your compliance with the terms below and any license terms accompanying this software, you may use this software, and any derivatives created by any person or
    entity by or on your behalf, exclusively with Microchip's products.
    Microchip and its subsidiaries ("Microchip"), and its licensors, retain all
    ownership and intellectual property rights in the accompanying software and
    in all derivatives hereto.

    This software and any accompanying information is for suggestion only. It
    does not modify Microchip's standard warranty for its products.  You agree
    that you are solely responsible for testing the software and determining
    its suitability.  Microchip has no obligation to modify, test, certify, or
    support the software.

    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER
    EXPRESS, IMPLIED OR STATUTORY, INCLUDING, BUT NOT LIMITED TO, IMPLIED
    WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
    PARTICULAR PURPOSE APPLY TO THIS SOFTWARE, ITS INTERACTION WITH MICROCHIP'S
    PRODUCTS, COMBINATION WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.

    IN NO EVENT, WILL MICROCHIP BE LIABLE, WHETHER IN CONTRACT, WARRANTY, TORT
    (INCLUDING NEGLIGENCE OR BREACH OF STATUTORY DUTY), STRICT LIABILITY,
    INDEMNITY, CONTRIBUTION, OR OTHERWISE, FOR ANY INDIRECT, SPECIAL, PUNITIVE,
    EXEMPLARY, INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, FOR COST OR EXPENSE OF
    ANY KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWSOEVER CAUSED, EVEN IF
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE
    FORESEEABLE.  TO THE FULLEST EXTENT ALLOWABLE BY LAW, MICROCHIP'S TOTAL
    LIABILITY ON ALL CLAIMS IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED
    THE AMOUNT OF FEES, IF ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR
    THIS SOFTWARE.

    MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF
    THESE TERMS.
*/
#ifndef MTOUCH_CONFIG_H
#define MTOUCH_CONFIG_H

#include <stdint.h>
#include <stdbool.h>
#include "mtouch_sensor.h"
#include "mtouch_button.h"


/*
 * =======================================================================
 * Application / Configuration Settings
 * =======================================================================
 */
    #define MTOUCH_SENSORS          4u
    #define MTOUCH_BUTTONS          4u


    /* 
     * =======================================================================
     * Sensor Parameters
     * =======================================================================
     */

    /*
     *  Defines the scan interval (milliseconds)
     *  Range - 1 to 255
     */
    #define MTOUCH_SCAN_INTERVAL    20u  // Do not modify. Any changes here do not affect scan rate. This is for indication purpose only. 
    
    #define MTOUCH_SENSOR_ADPCH_Sensor_ANC1              0x11
    #define MTOUCH_SENSOR_PRECHARGE_Sensor_ANC1          48u
    #define MTOUCH_SENSOR_ACQUISITION_Sensor_ANC1        16u
    #define MTOUCH_SENSOR_OVERSAMPLING_Sensor_ANC1       32u
    #define MTOUCH_SENSOR_ADDITIONALCAP_Sensor_ANC1      0u
    /*-----------------------------------------------------------------------------*/
    #define MTOUCH_SENSOR_ADPCH_Sensor_ANF5              0x2d
    #define MTOUCH_SENSOR_PRECHARGE_Sensor_ANF5          48u
    #define MTOUCH_SENSOR_ACQUISITION_Sensor_ANF5        16u
    #define MTOUCH_SENSOR_OVERSAMPLING_Sensor_ANF5       32u
    #define MTOUCH_SENSOR_ADDITIONALCAP_Sensor_ANF5      0u
    /*-----------------------------------------------------------------------------*/
    #define MTOUCH_SENSOR_ADPCH_Sensor_ANA2              0x2
    #define MTOUCH_SENSOR_PRECHARGE_Sensor_ANA2          48u
    #define MTOUCH_SENSOR_ACQUISITION_Sensor_ANA2        16u
    #define MTOUCH_SENSOR_OVERSAMPLING_Sensor_ANA2       32u
    #define MTOUCH_SENSOR_ADDITIONALCAP_Sensor_ANA2      0u
    /*-----------------------------------------------------------------------------*/
    #define MTOUCH_SENSOR_ADPCH_Sensor_Lump0              ADC_CHANNEL_ADCG1
    #define MTOUCH_SENSOR_PRECHARGE_Sensor_Lump0          48u
    #define MTOUCH_SENSOR_ACQUISITION_Sensor_Lump0        16u
    #define MTOUCH_SENSOR_OVERSAMPLING_Sensor_Lump0       32u
    #define MTOUCH_SENSOR_ADDITIONALCAP_Sensor_Lump0      0u
    /*-----------------------------------------------------------------------------*/
    #define MTOUCH_SENSOR_ACTIVE_THRESHOLD               MTOUCH_LOWPOWER_DETECT_THRESHOLD 

    /* 
     * =======================================================================
     * Button Parameters
     * =======================================================================
     */

    #define MTOUCH_BUTTON_READING_GAIN              ((uint8_t)2u)
    #define MTOUCH_BUTTON_BASELINE_GAIN             ((uint8_t)4u)
    #define MTOUCH_BUTTON_BASELINE_INIT             ((mtouch_button_baselinecounter_t)16u)
    #define MTOUCH_BUTTON_BASELINE_RATE             ((mtouch_button_baselinecounter_t)64u)
    #define MTOUCH_BUTTON_BASELINE_HOLD             ((mtouch_button_baselinecounter_t)1024u)
    #define MTOUCH_BUTTON_NEGATIVEDEVIATION         ((mtouch_button_statecounter_t)64u)
    #define MTOUCH_BUTTON_PRESSTIMEOUT              ((mtouch_button_statecounter_t)1000u)

    #define MTOUCH_BUTTON_SENSOR_Button0             Sensor_ANC1
    #define MTOUCH_BUTTON_SENSOR_Button1             Sensor_ANF5
    #define MTOUCH_BUTTON_SENSOR_Button2             Sensor_ANA2
    #define MTOUCH_BUTTON_SENSOR_Lump0             Sensor_Lump0

    #define MTOUCH_BUTTON_THRESHOLD_Button0          100u
    #define MTOUCH_BUTTON_THRESHOLD_Button1          100u
    #define MTOUCH_BUTTON_THRESHOLD_Button2          100u
    #define MTOUCH_BUTTON_THRESHOLD_Lump0          100u
    
    #define MTOUCH_BUTTON_SCALING_Button0            1u
    #define MTOUCH_BUTTON_SCALING_Button1            1u
    #define MTOUCH_BUTTON_SCALING_Button2            1u
    #define MTOUCH_BUTTON_SCALING_Lump0            1u

    #define MTOUCH_BUTTON_COMMON_HYSTERESIS         HYST_50_PERCENT





    /* 
     * =======================================================================
     * Low power Parameters
     * =======================================================================
     */
     #define MTOUCH_LOWPOWER_SENSORS                1u
     #define MTOUCH_LOWPOWER_SENSOR_LIST            {  3 }
     #define MTOUCH_LOWPOWER_DETECT_THRESHOLD       150u 
     #define MTOUCH_LOWPOWER_SCAN_INTERVAL          128u   //unit ms
     #define MTOUCH_LOWPOWER_INACTIVE_TIMEOUT       5000u   //unit ms   
     #define MTOUCH_LOWPOWER_BASELINEUPDATE_TIME    2000u   //unit ms  


#endif // MTOUCH_CONFIG_H
/**
 End of File
*/
