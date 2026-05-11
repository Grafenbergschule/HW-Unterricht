/* 
* A14_Variable_Global.h
* Deklaration globaler Variablen
* hier: Automat, damit z.B. Interrupt Service Routinen auf die öffentlichen Methoden des Automaten 
*                zugreifen können
* Schritt 14: Falls weitere zusätzliche globale Objekte benötigt werden
*
* Created: 12.05.2023 22:37:38
* Author: Thomas Heß
*/

#ifndef __GLOBALS_H_
#define __GLOBALS_H_

#include "A01_A12_Automat.h"

extern Automat derAutomat; // wird in main.cpp definiert und nur dort. Nur eine Deklaration im Projekt ist zulässig.



#endif // __GLOBALS_H_