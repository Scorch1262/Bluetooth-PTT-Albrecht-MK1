/** Includes **************************************************/
#define FCY 32000000UL

#include <xc.h>
#include <assert.h>
#include <stdbool.h>
#include <libpic30.h>
#include "mcc_generated_files/system.h"
#include "mcc_generated_files/mcc.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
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

extern uint8_t DeviceName[50];                                          // defienert "DeviceName"
extern uint8_t Host_BTMAC[13];                                          // definiert "Host_BTMAC"
extern char HardwareV[7];                                               // definiert "HardwareV"
extern char SoftwareV[7];                                               // definiert "SoftwareV"
uint8_t proteus_data_send[100];                                         // definiert "proteus_data_send"

/** Programm **************************************************/

void command_execute_std(uint8_t data[40]){                             // "command_execute_std"
    if(0 == strncmp((char *)data, "Status?", 7) ||                      // wenn in den ersten 7 byte von "date" "Status?" steht dann
       0 == strncmp((char *)data, "status?", 7) ||                      // oder wenn in den ersten 7 byte von "date" "status?" steht dann
       0 == strncmp((char *)data, "STATUS?", 7)){                       // oder wenn in den ersten 7 byte von "date" "STATUS?" steht dann  
        command_execute_Status();                                       // ruft "command_execute_Status" auf
    }                                                                   // 
    
    else if(0 == strncmp((char *)data, "Help?", 5) ||                   // wenn in den ersten 5 byte von "date" "Help?" steht dann
       0 == strncmp((char *)data, "help?", 5) ||                        // oder wenn in den ersten 5 byte von "help" "status?" steht dann
       0 == strncmp((char *)data, "HELP?", 5) ||                        // oder wenn in den ersten 5 byte von "HELP" "status?" steht dann
       0 == strncmp((char *)data, "hilfe?", 6) ||                       // oder wenn in den ersten 6 byte von "hilfe" "status?" steht dann
       0 == strncmp((char *)data, "Hilfe?", 6) ||                       // oder wenn in den ersten 6 byte von "Hilfe" "status?" steht dann
       0 == strncmp((char *)data, "HILFE?", 6)){                        // oder wenn in den ersten 6 byte von "HILFE" "STATUS?" steht dann  
        command_execute_Help();                                         // ruft "command_execute_Help" auf
    }                                                                   //
    
    else if(0 == strncmp((char *)data, "BT-MAC?", 7) ||                 // wenn in den ersten 7 byte von "date" "BT-MAC?" steht dann
            0 == strncmp((char *)data, "bt-mac?", 7) ||                 // oder wenn in den ersten 7 byte von "date" "bt-mac?" steht dann
            0 == strncmp((char *)data, "BT-mac?", 7) ||                 // oder wenn in den ersten 7 byte von "date" "BT-mac?" steht dann
            0 == strncmp((char *)data, "bt-MAC?", 7)){                  // oder wenn in den ersten 7 byte von "date" "bt-MAC?" steht dann  
        Proteus_MAC_GetValue();                                         // ruft "Proteus_MAC_GetValue" auf 
        command_execute_BT_MAC_Output();                                // ruft "command_execute_BT_MAC_Output" auf
    }                                                                   //   
    
    else if(0 == strncmp((char *)data, "PTT_ON", 6) ||                  // sonst wenn in den ersten 6 byte von "date" "PTT_ON" steht dann
            0 == strncmp((char *)data, "PTT-ON", 6) ||                  // oder wenn in den ersten 6 byte von "date" "PTT-ON" steht dann
            0 == strncmp((char *)data, "PTT ON", 6) ||                  // oder wenn in den ersten 6 byte von "date" "PTT ON" steht dann
            0 == strncmp((char *)data, "ptt-on", 6) ||                  // oder wenn in den ersten 6 byte von "date" "ptt-on" steht dann
            0 == strncmp((char *)data, "ptt_on", 6) ||                  // oder wenn in den ersten 6 byte von "date" "ptt_on" steht dann
            0 == strncmp((char *)data, "ptt on", 6)){                   // oder wenn in den ersten 6 byte von "date" "ptt on" steht dann  
        Audio_PTT_ON(true);                                             // ruft "Audio_PTT_ON" mit "true" auf
        Proteus_Write((uint8_t *)"PTT = ON");                           // ruft "Proteus_Write" mit "PTT = ON" auf
    }                                                                   //
    
    else if(0 == strncmp((char *)data, "PTT_OFF", 7) ||                 // sonst wenn in den ersten 7 byte von "date" "PTT_OFF" steht dann
            0 == strncmp((char *)data, "PTT-OFF", 7) ||                 // oder wenn in den ersten 7 byte von "date" "PTT-OFF" steht dann
            0 == strncmp((char *)data, "PTT OFF", 7) ||                 // oder wenn in den ersten 7 byte von "date" "PTT OFF" steht dann
            0 == strncmp((char *)data, "ptt-off", 7) ||                 // oder wenn in den ersten 7 byte von "date" "ptt-off" steht dann
            0 == strncmp((char *)data, "ptt_off", 7) ||                 // oder wenn in den ersten 7 byte von "date" "ptt_off" steht dann
            0 == strncmp((char *)data, "ptt off", 7)){                  // oder wenn in den ersten 7 byte von "date" "ptt off" steht dann  
        Audio_PTT_ON(false);                                            // ruft "Audio_PTT_ON" mit "false" auf
        Proteus_Write((uint8_t *)"PTT = OFF");                          // ruft "Proteus_Write" mit "PTT = OFF" auf
    }                                                                   //
    
    else{                                                               // sonst 
        Proteus_Write((uint8_t *)"ERROR:\r\nFalscher Befehl");          // ruft "Proteus_Write" mit "ERROR:\r\nFalscher Befehl" auf
    }                                                                   // 
}                                                                       // 

void command_execute_Status(void){                                      // "command_execute_Status"
    sprintf((char *)proteus_data_send, "Hardware-Version = %s\r\nSoftware-Version = %s",// schreibt "Hardware-Version = %s\r\nSoftware-Version = %s" in "proteus_data_send"
        HardwareV,                                                      // 
        SoftwareV);                                                     // 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
}                                                                       // 

void command_execute_Help(void){                                        // "command_execute_Help"
    sprintf((char *)proteus_data_send, "\"Status?\"\r\nAbfrage von Hardware und Software Version");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"Help?\"\r\nAuflistung aller moeglichen Befehle");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"BT-MAC?\"\r\nAbfrage von BT-MAC des Geraetes");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
    
    sprintf((char *)proteus_data_send, "\"PTT-ON\"\r\nSetzt PTT auf ON");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();       
    
    sprintf((char *)proteus_data_send, "\"PTT-OFF\"\r\nSetzt PTT auf OFF");// 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();       
}                                                                       //

void command_execute_BT_MAC_Output(void){                               // "command_execute_BT_MAC_Output"
    sprintf((char *)proteus_data_send, "Bluetooth MAC:\r\n%s",          // schreibt "Bluetooth MAC:\r\n%s" in "proteus_data_send"
        Host_BTMAC);                                                    // 
    Proteus_Write(proteus_data_send);                                   // ruft "Proteus_Write" mit "proteus_data_send" auf
    ArraysLoeschen();                                                   // ruft "ArraysLoeschen" auf
}                                                                       // 

void Audio_PTT_ON(bool status){                                         // "Audio_PTT_ON"
    if(status == true){                                                 // wenn "status" gleich "true"
        Audio_PTT_SetLow();                                             // setzt "Audio_PTT" auf 0
    }else{                                                              // sonst
        Audio_PTT_SetHigh();                                            // setzt "Audio_PTT" auf 1
    }                                                                   //  
}                                                                       // 

void ArraysLoeschen(void){                                              // "ArraysLoeschen"
    int i;                                                              // definiert "i"

    for(i=0; i<sizeof((char *)proteus_data_send);i++){                  // solange "i" kleiner ist als die l?nge von "proteus_data_send"
        proteus_data_send[i] = '\0';                                    // schreit "\0" in "proteus_data_send" position "i"
    }                                                                   //
}                                                                       //
