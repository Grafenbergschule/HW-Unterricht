/* 
* A01_A11_Automat.h
* Headerfile für die Automatenklasse
* Schritt 01: Attribute und Methoden des Automaten, Größe EventQueueSize des Ringspeichers 
*
* Schritt 12: 	Instanziierung der Zustände und Transitionen
* 				Zustandsfolgetabelle
*
* Created: 14.05.2023 19:51:05
* Author: Thomas Heß
*
*
*/


#ifndef __CLASSAUTOMAT_H__
#define __CLASSAUTOMAT_H__

#include <cstdint>
#include <stddef.h>  // für NULL
#include <stdint.h>
#include "A15_Zustand_Oberklasse.h"
#include "A03_Ereignisse_Transition_Oberklasse.h" // Definition of all possible Events
#include "A10_Automat_Transitionen.h"
#include "A08_Automat_Zustaende.h"
#include "A16_StateMachine.h"
#include "A05_Hardware_Methoden.h" // Damit Automat auf die Hardware (GPIO, ADC, UART, ...) zugreifen kann




enum {
	/** Size of Event Queue */
	EventQueueSize = 4
};



class Automat
{
//variables
protected:
private:





	// Zustände, Objekte aus den jeweiligen Zustandsklassen in A08_Automat_Zustaende.h

	 StateInitialisierung 	initialisierung;
	 StateLICHT_AUS			lichtAus;
	 StateWEISS				weiss;
	 StateROT				rot;
	 StateGRUEN				gruen;
	 StateBLAU				blau;
	 StateVERLAUF			verlauf;
     

	State* const                initState = &initialisierung; // Erster Zustand nach Pseudo-Start-Zustand

	// Transitionen, Objekte aus den jeweiligen Zustandsklassen in ClassTransitions.h

	Trans_INIT2LICHT_AUS			init2lichtAus;
	Trans_LICHT_AUS2WEISS			lichtAus2weiss;
	Trans_WEISS2ROT				weiss2rot;
	Trans_ROT2GRUEN				rot2gruen;
	Trans_GRUEN2BLAU				gruen2blau;
	Trans_BLAU2VERLAUF				blau2verlauf;
	Trans_VERLAUF2LICHT_AUS			verlauf2lichtAus;
	Trans_BLAU2LICHT_AUS			blau2lichtAus;
	Trans_GRUEN2LICHT_AUS			gruen2lichtAus;
	Trans_ROT2LICHT_AUS				rot2lichtAus;
	Trans_WEISS2LICHT_AUS			weiss2lichtAus;

	// Finite State Machine, Objekt aus StateMachine.h
	StateMachine eineFSM;

	// Zustandsfolgetabelle für diesen Automaten

 
	State2State fsmApp[11] = {
		// currentState State*   transition	ClassTransition*					   nextState State*	altState State*
		{&initialisierung   ,   &init2lichtAus,                                       &lichtAus,         NULL           },
		{&lichtAus          ,   &lichtAus2weiss,                                      &weiss,            NULL           },
		{&weiss             ,   &weiss2rot,                                           &rot,               NULL           },
		{&rot               ,   &rot2gruen,                                           &gruen,             NULL           },
		{&gruen             ,   &gruen2blau,                                          &blau,              NULL           },
		{&blau              ,   &blau2verlauf,                                        &verlauf,           NULL           },
		{&verlauf           ,   &verlauf2lichtAus,                                    &lichtAus,          NULL           },
		{&blau              ,   &blau2lichtAus,                                       &lichtAus,          NULL           },
		{&gruen             ,   &gruen2lichtAus,                                      &lichtAus,          NULL           },
		{&rot               ,   &rot2lichtAus,                                        &lichtAus,          NULL           },
		{&weiss             ,   &weiss2lichtAus,                                      &lichtAus,          NULL           },
	};

	volatile Events evQueue[EventQueueSize]; // Feld aus Event-enum, in der die einzelnen aufgetretenen Ereignisse abgelegt werden

//functions
public:
	Automat();
	~Automat();
	 
	/* Initializes the Finite State Machine  */
	void init(); // ruft init() aus StateMachine auf!
	
	/* Send an Event to the Application, note: The Event must be processed by process() */
	void sendEvent(Events); // ruft sendEvent() aus StateMachine auf!
	
	 /* Process Event if one is available and perform change of state, return True if there was an Event available */
	 bool process_StateChange(); // ruft StateChange() aus StateMachine auf!
	 

     uint16_t fsm_get_timeInState(); // ruft get_timeInState() aus der StateMachine auf!

     void fsm_set_timeInState(uint16_t); // ruft set_timeInState() aus der StateMachine auf!
     


}; // ClassAutomat

#endif //__CLASSAUTOMAT_H__
