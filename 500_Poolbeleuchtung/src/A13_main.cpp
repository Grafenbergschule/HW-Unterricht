/* 
* A13_main.cpp
* Hauptprogramm: Zyklischer Aufruf der Statemachine um ggf. einen Zustandsübergang durchzuführen
* 
* Schritt 13:   Verarbeitung per Polling (z.B. Portpins, serielle Schnittstelle ...) wird hier realisiert
*               Polling muss nicht blockierend implementiert werden um Zustandsübergänge zu ermöglichen
*
* Created: 12.02.2023 22:37:38
* Author: Thomas Heß
*/

/* mbed Microcontroller Library
 * Copyright (c) 2019 ARM Limited
 * SPDX-License-Identifier: Apache-2.0
 */
// #undef __ARM_FP

#include <Arduino.h>
#include "A01_A12_Automat.h"
#include "A05_Hardware_Methoden.h"  // für Zugriff auf die Hardware (GPIO, UART, ADC, ...) z.B. für Polling
#include "A14_Variable_Global.h"  // Definition der globalen Variablen, die von anderen Funktionen in anderen cpp-files benötigt werden
#include <cstdint>
#include <cstdio>



/************************************************************
 * Angeschlossene Hardware:
 *
 * Tasten:      Start   PB_0    extInt, steigende Flanke
 *              
 *              
 *Timer:
 *              TIM7            Interrupt jede Sekunde, erhöht timeInState
 *
 ************************************************************/

Automat derAutomat;  // Deklaration der globalen Variable derAutomat, die in Variable_Global.h extern definiert ist
                            // nur in einem cpp-file deklarieren, in den anderen cpp-files nur per 
                            // #include "A13_Variable_Global.h" verfügbar machen
                            // Im Konstruktor von Automat wird init() aufgerufen um die FSM zu initialisieren


void setup()
{
// Aufruf der Initialisierung für den seriellen Monitor MUSS hier stattfinden #Quirk!
// Nur dann funktioniert der serielle Monitor :-()

Seriell::init();


}


// int main()
void loop()
{
    

    while (true) 
    {
        
        
    
        derAutomat.process_StateChange();

    } // of while(true)

    // return 1;
}
