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

#include <xc.h>
#include <stdint.h>
#include "mtouch.h"
#include "../system/system.h"

/* ======================================================================= *
 * Definitions
 * ======================================================================= */
#define MTOUCH_SCAN_TIMER_TICK                  32.258 //unit us
#define MTOUCH_MAX_TIMER_PERIOD                 264 //unit ms

#define MTOUCH_SCAN_PERIOD                      (uint16_t)MTOUCH_SCAN_INTERVAL
#define MTOUCH_TMR2_TICK_COUNT                  (uint16_t)((MTOUCH_SCAN_PERIOD*1000.0)/MTOUCH_SCAN_TIMER_TICK)
#define MTOUCH_TMR2_PRE_SCALER                  (uint8_t)((MTOUCH_TMR2_TICK_COUNT <= 256u)?0u : (MTOUCH_TMR2_TICK_COUNT <= 512u)?1u : (MTOUCH_TMR2_TICK_COUNT <= 1024u)?2u : (MTOUCH_TMR2_TICK_COUNT <= 2048u)?3u : \
                                                (MTOUCH_TMR2_TICK_COUNT <= 4096u)?4u : (MTOUCH_TMR2_TICK_COUNT <= 8192)?5u : (MTOUCH_TMR2_TICK_COUNT <= 16384u)?6u : 7u)
#define MTOUCH_TMR2_PERIOD                      (uint8_t)((MTOUCH_TMR2_TICK_COUNT/(1u<<MTOUCH_TMR2_PRE_SCALER))-1u)

#define MTOUCH_LOWPOWER_SCAN_PERIOD             (uint16_t)MTOUCH_LOWPOWER_SCAN_INTERVAL
#define MTOUCH_LOWPOWER_SCAN_PERIOD             (uint16_t)MTOUCH_LOWPOWER_SCAN_INTERVAL
#define MTOUCH_LOWPOWER_TMR2_TICK_COUNT         (uint16_t)((MTOUCH_LOWPOWER_SCAN_PERIOD*1000.0)/MTOUCH_SCAN_TIMER_TICK)
#define MTOUCH_LOWPOWER_TMR2_PRE_SCALER         (uint8_t)((MTOUCH_LOWPOWER_TMR2_TICK_COUNT <= 256u)?0u : (MTOUCH_LOWPOWER_TMR2_TICK_COUNT <= 512u)?1u : (MTOUCH_LOWPOWER_TMR2_TICK_COUNT <= 1024u)?2u : (MTOUCH_LOWPOWER_TMR2_TICK_COUNT <= 2048u)?3u : \
                                                (MTOUCH_LOWPOWER_TMR2_TICK_COUNT <= 4096u)?4u : (MTOUCH_LOWPOWER_TMR2_TICK_COUNT <= 8192)?5u : (MTOUCH_LOWPOWER_TMR2_TICK_COUNT <= 16384u)?6u : 7u)
#define MTOUCH_TMR2_PERIOD_LOWPOWER             (uint8_t)((MTOUCH_LOWPOWER_TMR2_TICK_COUNT/(1<<MTOUCH_LOWPOWER_TMR2_PRE_SCALER))-1u)

#define MTOUCH_LOWPOWER_INACTIVE_TIMEOUT_CYCLE  (uint16_t)(MTOUCH_LOWPOWER_INACTIVE_TIMEOUT/MTOUCH_SCAN_INTERVAL)
#define MTOUCH_LOWPOWER_BASELINEUPDATE_CYCLE    (uint16_t)(MTOUCH_LOWPOWER_BASELINEUPDATE_TIME/MTOUCH_LOWPOWER_SCAN_INTERVAL)


/* ======================================================================= *
 * Local Variable
 * ======================================================================= */

static bool mtouch_time_toScan = false;
static bool mtouch_request_init = false;
static bool mtouch_lowpowerEnabled = true;
static bool mtouch_lowpowerActivated = false;
static uint16_t mtouch_inactive_counter = 0;
static uint16_t mtouch_sleep_baseline_counter = 0;
const  uint8_t mtouch_sleep_sensors[MTOUCH_LOWPOWER_SENSORS] = MTOUCH_LOWPOWER_SENSOR_LIST;

/*
 * =======================================================================
 *  Local Functions
 * =======================================================================
 */

static void MTOUCH_ScanScheduler(void); 
static void MTOUCH_SetTMR2Period(uint16_t scanPeriod); 
static void MTOUCH_Lowpower_Initialize();
static bool MTOUCH_needReburst(void);

/*
 * =======================================================================
 * MTOUCH_ScanScheduler()
 * =======================================================================
 *  The interrupt handler callback for scanrate timer  
 */
static void MTOUCH_ScanScheduler(void)         
{
    
    //schedule the scan
    mtouch_time_toScan = true;  

}

/*
 * =======================================================================
 * MTOUCH_SetTMR2Config
 * =======================================================================
 *  set TMR2 period register and the postscaler   
 */
static void MTOUCH_SetTMR2Config(void) 
{
    if(mtouch_lowpowerActivated)
    {
        /* Set timer period and control register */
        T2CON = 0x00;                        /* Timer OFF */
        TMR2_PeriodSet(MTOUCH_TMR2_PERIOD_LOWPOWER);     /* set period */
        T2CON = ((1u << _T2CON_ON_POSN) | (MTOUCH_LOWPOWER_TMR2_PRE_SCALER<<_T2CON_CKPS_POSN));  /* set pre-scaler, Timer ON */
    }
    else
    {
        T2CON = 0x00; 
        TMR2_PeriodSet(MTOUCH_TMR2_PERIOD);     
        T2CON = ((1u << _T2CON_ON_POSN) | (MTOUCH_TMR2_PRE_SCALER<<_T2CON_CKPS_POSN));  
    }
} 

/*
 * =======================================================================
 * MTOUCH_Service_isInProgress()
 * =======================================================================
 *  indicate the mTouch service status
 */

bool MTOUCH_Service_isInProgress()
{
    return mtouch_time_toScan;
}

/*
 * =======================================================================
 * MTOUCH_Lowpower_Initialize()
 * =======================================================================
 *  initialize the registers and settings for low power operation
 */
static void MTOUCH_Lowpower_Initialize()
{
    VREGCONbits.VREGPM = 2;
}

/*
 * =======================================================================
 * MTOUCH_Init()
 * =======================================================================
 *  Root initialization routine for all enabled mTouch library modules.
 */
void MTOUCH_Initialize(void)
{   
    MTOUCH_Sensor_InitializeAll();
    MTOUCH_Button_InitializeAll();
    MTOUCH_Sensor_Sampled_ResetAll();
    MTOUCH_Sensor_Scan_Initialize();
    MTOUCH_Lowpower_Initialize();
    MTOUCH_SetTMR2Config();
    Touch_Timer.TimeoutCallbackRegister(MTOUCH_ScanScheduler);

}

/*
 * =======================================================================
 * MTOUCH_Service_Mainloop()
 * =======================================================================
 *  Root mainloop service routine for all enabled mTouch library modules.
 */
bool MTOUCH_Service_Mainloop(void)
{
    if(mtouch_request_init)
    {
        MTOUCH_Initialize();
        mtouch_request_init = false;
    }
    
    if(mtouch_time_toScan)               
    {
        if(mtouch_lowpowerActivated && mtouch_lowpowerEnabled)
        {
            if(MTOUCH_Lowpower_Sensor_isSamplingComplete() == false)
            {
                
                /* Enable idle sleep mode for ADC */
                CPUDOZEbits.IDLEN = 1u;
                NOP();
                SLEEP();
                CPUDOZEbits.IDLEN = 0u;
                NOP();
            }    
            else    
            {
                mtouch_time_toScan = false;
                MTOUCH_Sensor_Sampled_ResetAll();  
                
                if(MTOUCH_Lowpower_Sensor_isAnySensorActive())
                {
                    MTOUCH_Service_exitLowpower();
                    mtouch_inactive_counter = 0;
                }
                else
                {
                    /* Exit low power temporarily for baseline update */
                    if((0u != MTOUCH_LOWPOWER_BASELINEUPDATE_CYCLE) &&
                       (++mtouch_sleep_baseline_counter == MTOUCH_LOWPOWER_BASELINEUPDATE_CYCLE)) 
                    {
                        MTOUCH_Button_Baseline_ForceUpdate();
                        MTOUCH_Service_exitLowpower();
                        mtouch_sleep_baseline_counter = 0;
                        mtouch_inactive_counter = 
                                MTOUCH_LOWPOWER_INACTIVE_TIMEOUT_CYCLE - 1;
                    }
                    SLEEP();
                    NOP();
                    NOP();
                    
                }
                
                
            }
            return false; 
        }
        else
        {
            if(MTOUCH_Sensor_SampleAll() == false)
            {
                if(mtouch_lowpowerEnabled)
                {
                    /* Enable idle sleep mode for ADC */
                    CPUDOZEbits.IDLEN = 1u;
                    NOP();
                    SLEEP();
                    CPUDOZEbits.IDLEN = 0u;
                    NOP();
                }     
                return false;
            }
            MTOUCH_Button_ServiceAll();             /* Execute state machine for all buttons w/scanned sensors */
            mtouch_time_toScan = MTOUCH_needReburst();
            MTOUCH_Sensor_Sampled_ResetAll();  
            MTOUCH_Tick();
            if(mtouch_lowpowerEnabled)
            {
                if(MTOUCH_Button_Buttonmask_Get())
                {
                    mtouch_inactive_counter = 0;
                }
                else
                {
                    if(++mtouch_inactive_counter == 
                       MTOUCH_LOWPOWER_INACTIVE_TIMEOUT_CYCLE)
                    {
                        MTOUCH_Service_enterLowpower();
                        mtouch_sleep_baseline_counter = 0;
                        SLEEP();
                        NOP();
                        NOP();
                    }
                }
            }
            return true;
        }   
    }
    else                              
    {
        return false;                
    }
}

/*
 * =======================================================================
 * MTOUCH_Tick
 * =======================================================================
 */
void MTOUCH_Tick(void)
{
    MTOUCH_Button_Tick();
}

/*
 * =======================================================================
 * MTOUCH_Reburst
 * =======================================================================
 */
 static bool MTOUCH_needReburst(void)
 {
    bool needReburst = false;
    
    return needReburst;
 }

/*
 * =======================================================================
 * MTOUCH_Service_enterLowpower
 * =======================================================================
 */
void MTOUCH_Service_enterLowpower(void)
{

    VREGCONbits.VREGPM = 2;
    
    uint8_t i;

    mtouch_lowpowerActivated = true;
    
    for(i=0;i<MTOUCH_SENSORS;i++)
    {
        MTOUCH_Sensor_Disable (i);
    }
    
    for(i=0;i < sizeof(mtouch_sleep_sensors);i++)
    {
        MTOUCH_Sensor_Enable(mtouch_sleep_sensors[i]);
    }

    MTOUCH_SetTMR2Config();  
    
    MTOUCH_Sensor_startLowpower();
}

/*
 * =======================================================================
 * MTOUCH_Service_exitLowpower
 * =======================================================================
 */
void MTOUCH_Service_exitLowpower(void)
{
    VREGCONbits.VREGPM = 2;

    uint8_t i;
    
    mtouch_lowpowerActivated = false;

    MTOUCH_SetTMR2Config(); 
    
    for(i=0;i < MTOUCH_SENSORS;i++)
    {
        MTOUCH_Sensor_Enable (i);
    }
    MTOUCH_Sensor_exitLowpower ();
}

/*
 * =======================================================================
 * MTOUCH_Service_LowpowerState_Get
 * =======================================================================
 */
bool MTOUCH_Service_LowpowerState_Get(void)
{
    return mtouch_lowpowerActivated;
}
 

/*
 * =======================================================================
 * MTOUCH_Service_disableLowpower
 * =======================================================================
 */
void MTOUCH_Service_disableLowpower(void)
{
     mtouch_lowpowerEnabled = false;
}
 
/*
 * =======================================================================
 * MTOUCH_Service_enableLowpower
 * =======================================================================
 */
void MTOUCH_Service_enableLowpower(void)
{
    mtouch_lowpowerEnabled = true;
}


/*
 * =======================================================================
 * Request the initialization of mTouch library
 * note: this is designed to use in the Interrupt context so that the compiler
 *  does not duplicate the MTOUCH_Initialize() and causing possible hardware 
 *  stack overflow.
 * =======================================================================
 */
 void MTOUCH_requestInitSet(void)
 {
     mtouch_request_init = true;
 }

 bool MTOUCH_requestInitGet(void)
 {
     return mtouch_request_init;
 }
