#define FCY 32000000UL
#include <assert.h>
#include <stdbool.h>
#include "mcc_generated_files/system.h"
#include "mcc_generated_files/mcc.h"
#include <stdio.h>
#include <stdlib.h>
#include <libpic30.h>
#include <xc.h>
#include <string.h>
#include "command.h"
#include "proteus2.h"

#if defined(__dsPIC33E__)
	#include <p33exxxx.h>
#elif defined(__dsPIC33F__)
	#include <p33fxxxx.h>
#elif defined(__dsPIC30F__)
	#include <p30fxxxx.h>
#elif defined(__PIC24E__)
	#include <p24exxxx.h>
#elif defined(__PIC24H__)
	#include <p24hxxxx.h>
#elif defined(__PIC24F__) || defined(__PIC24FK__)
	#include <p24fxxxx.h>
#endif

#define SecurityMode_none       0
#define SecurityMode_JustWorks  2
#define SecurityMode_Passkey    3

uint8_t DeviceName[50] = "Bluetooth_PTT_Albrecht_MK1";                  // defienert "DeviceName"
char HardwareV[7] = "V1.0";                                             // definiert "HardwareV"
char SoftwareV[7] = "V1.1";                                             // definiert "SoftwareV"
bool Bluetooth_ConnectStatus = false;                                   // definiert "Bluetooth_ConnectStatus"

/*
                         Main application
 */
int main(void){                                                         // "main"
    SYSTEM_Initialize();                                                // ruft "SYSTEM_Initialize" auf 
    __delay_ms(100);                                                    // warte 100ms
    Audio_PTT_SetHigh();                                                // Setzt "Audio_PTT" auf 1
    Proteus_Init();                                                     // ruft "Proteus_Init" auf
    Proteus_SetDeviceName(DeviceName);                                  // ruft "Proteus_SetDeviceName" mit "DeviceName" auf
    Proteus_SecurityMode(SecurityMode_JustWorks);                       // ruft "Proteus_SecurityMode" mit "SecurityMode_JustWorks" auf
    
    while(1){                                                           // Endloschleif
        Proteus_Read();                                                 // ruft "Proteus_Read" auf
    }                                                                   //
}                                                                       //
