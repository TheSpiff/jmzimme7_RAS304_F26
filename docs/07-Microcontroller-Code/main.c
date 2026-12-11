/*
 * File:   main.c
 * Author: Joseph Zimmerman
 *
 * Created on December 9, 2026, 11:24 AM
 */


#include <xc.h>
#include "mcc_generated_files/system/system.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

// Send a string through UART1
void UART2_sendString(const char *str)
{
    while (*str)
    {
        while (!UART2_IsTxReady());

        UART2_Write(*str++);
    }
}

//check whether E-Stop is HIGH
void EmergencyStopCheck(void)
{
    // Emergency stop activated when RC3 is HIGH
    if (IO_RC3_GetValue() == 1)
    {
        // Disable IR emitter
        PWM3_16BIT_Disable();
        IO_RC0_SetLow();
        IO_RC1_SetLow();

        // Turn off indicator output
        IO_RF3_SetLow();

        // Wait until emergency stop signal returns LOW
        while (IO_RC3_GetValue() == 1)
        {
            __delay_ms(10);
        }
        
    }
}

// Generate IR Burst and Check whether an object is detected
bool IR_ObjectDetected(void)
{
    
    PWM3_16BIT_Enable();
    //IO_RC1_SetHigh();

    // Approximately 56 cycles at 56 kHz
    __delay_us(1000);

    // TSSP4056 output is active Low, but inverted by the Op-Amp
    if (IO_RC4_GetValue() == 1)
    {
        PWM3_16BIT_Disable();
        //IO_RC1_SetLow();
        return true;
    }

    PWM3_16BIT_Disable();
    //IO_RC1_SetLow();
    return false;
}

void main(void) {
    
    SYSTEM_Initialize();
    PWM3_16BIT_Initialize();
    UART2_Initialize();
    
    
    bool objectPresent = false;
    bool previousObjectState = false;
    
    while(1) {
    
        
        EmergencyStopCheck();
        
        objectPresent = IR_ObjectDetected();
        
        if(objectPresent == true){
           IO_RC1_SetHigh();
        } else {
           IO_RC1_SetLow();
        }
       
        // Object has just been detected
        if (objectPresent && !previousObjectState){
            UART2_sendString("OBJECT DETECTED\r\n");

            IO_RC0_SetHigh();
        }else if (!objectPresent && previousObjectState){ // Object has just left detection range
            UART2_sendString("OBJECT CLEARED\r\n");

            IO_RC0_SetLow();
        }
       
        previousObjectState = objectPresent;
        
        // Allow time between measurements
        __delay_ms(20);
        
        
        
        // ELECTRICAL TEST CODE - UNUSED
        //PWM3_16BIT_Enable();
        //IO_RC1_SetHigh();
        //if(IO_RC4_GetValue()){
        //    IO_RF3_SetLow();
        //}else{
        //    IO_RF3_SetHigh();
        //}
        //__delay_ms(2000); 
        //PWM3_16BIT_Disable();
        //IO_RC1_SetLow();
        //if(IO_RC4_GetValue()){
        //    IO_RF3_SetLow();
        //}else{
        //    IO_RF3_SetHigh();
        //}
        //__delay_ms(2000);
        
    }
}
