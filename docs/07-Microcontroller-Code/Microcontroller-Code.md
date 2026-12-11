---
title: Microcontroller Code
---

## Overview

The program powers an IR LED in bursts at 56kHz and records the input from an IR Receiver and Op-Amp. 
The board sends a message over UART when the sensor first detects an object and when it stops detecting one. The IR LED is triggered for one millisecond using a PWM at 56kHz through Pin RB3. The receiver and op-amp return HIGH if an object is present. 
The Green LED is triggered through Pin RC1 if the variable objectPresent is true, and resets at each cycle start. At the end of each cycle, the program sets the variable previousObjectState to equal objectPresent. 
If objectPresent is true and previousObjectState is false, the program sends the message "OBJECT DETECTED\r\n" over UART using Pin RB1. This triggers the Red LED through Pin RC0. If objectPresent is false and previousObjectState is true, the program sends the message "OBJECT Cleared\r\n" over UART. This prevents the board from contantly sending updates over UART, only sending a message when the state changes.


```c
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
```


## Resources

The main.c file is available [*here*](main.c), and the Zip folder of the project [*here*](Project_Subsystem.zip).