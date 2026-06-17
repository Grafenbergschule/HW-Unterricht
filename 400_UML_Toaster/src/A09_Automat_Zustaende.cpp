/*
 * A09_Automat_Zustaende.cpp
 *
 * Schrit 09: Definition der einzelnen Methoden für die Zustandsklassen aus A08_Automat_Zustaende.h
 *
 * Created: 22.01.2023 10:41:44
 *  Author: Thomas Heß
 * Implementierung der Methoden entry(), exit() und do() für die einzelnen Zustandsklassen (die Objekte werden erst in ClassAutomat.cpp erzeugt)
 */ 

#include "A08_Automat_Zustaende.h"
#include "A05_Hardware_Methoden.h"
#include "A14_Variable_Global.h"


#include <cstdint>
#include <stdint.h>

//=============================================================================
// Zustandsklasse StateInitialisierung
//=============================================================================
void StateInitialisierung::entryAction(){

    
    // Seriell::init(); // muss in void setup() aufgerufen werden! :-(
    Display::init();
    LEDs::init();
    ExtInterruptPins::init_extint_Start();
    ExtInterruptPins::init_extint_Stopp();
    ExtInterruptPins::init_extint_Drinnen();
    ExtInterruptPins::init_extint_Draussen();

    Motor::init();
    Heizung::init();
    Reset::init(); 

    Timers::init_TIM7_interrupt();
    Timers::TIM7_start();

    derAutomat.sendEvent(NoEvent); // Hiermit wird die Transition nach Bereit ausgelöst

}

void StateInitialisierung::exitAction(){

}

void StateInitialisierung::doAction(){

}

// default constructor
StateInitialisierung::StateInitialisierung()
{

}
// default destructor
StateInitialisierung::~StateInitialisierung()
{

}

//=============================================================================
// Zustandsklasse StateBereit
//=============================================================================
void StateBereit::entryAction() {

    Display::locate(0, 0);
    Display::print("Toaster");

    Seriell::print("Toaster\n");

    LEDs::ready(true);  
    

    
}

//-----------------------------------------------------------------------------
void StateBereit::exitAction() {
    Display::locate(0, 1);
    Display::print("Let's go!");

    Seriell::print("Let's go! \n");

    LEDs::ready(false);  

}

//-----------------------------------------------------------------------------

void StateBereit::doAction() 
{

}	

// default constructor
StateBereit::StateBereit()
{

}
// default destructor
StateBereit::~StateBereit()
{

}

//=============================================================================
// Zustandsklasse StateEinfahren
//=============================================================================
void StateEinfahren::entryAction() {
   
    Motor::linkslauf(); //Aktion ergänzen: Motor soll Toast einfahren
}

//-----------------------------------------------------------------------------
void StateEinfahren::exitAction() {

    Motor::stopp(); //Aktion ergänzen: Motor soll stoppen

}

//-----------------------------------------------------------------------------

void StateEinfahren::doAction() {
    Display::clear();
    Display::print("Einfahren...");
}	

// default constructor
StateEinfahren::StateEinfahren()
{
    
}
// default destructor
StateEinfahren::~StateEinfahren()
{

}



//=============================================================================
// Zustandsklasse StateHeizen
//=============================================================================
void StateHeizen::entryAction() {
   
    Heizung::heizelement(true); 
}

//-----------------------------------------------------------------------------
void StateHeizen::exitAction() {

    Heizung::heizelement(false);

}

//-----------------------------------------------------------------------------

void StateHeizen::doAction() {
    Display::clear();
    Display::print("Heizen...");
}	

// default constructor
StateHeizen::StateHeizen()
{
    
}
// default destructor
StateHeizen::~StateHeizen()
{

}


//=============================================================================
// Zustandsklasse StateAusfahren
//=============================================================================
void StateAusfahren::entryAction() {
   
    Motor::rechtslauf(); 
    Display::clear();
    Display::print("Heizen...");
}

//-----------------------------------------------------------------------------
void StateAusfahren::exitAction() {

    Motor::stopp();

}

//-----------------------------------------------------------------------------

void StateAusfahren::doAction() {
    
    
}	

// default constructor
StateAusfahren::StateAusfahren()
{
    
}
// default destructor
StateAusfahren::~StateAusfahren()
{

}


//=============================================================================
// Zustandsklasse StateFehler
//=============================================================================
void StateFehler::entryAction() {
   
    LEDs::error(true); // Fehler-LED an
    Display::clear();
}

//-----------------------------------------------------------------------------
void StateFehler::exitAction() {

}

//-----------------------------------------------------------------------------

void StateFehler::doAction() {
    Display::clear();
    Display::print("Fehler");
    
}	

// default constructor
StateFehler::StateFehler()
{
    
}
// default destructor
StateFehler::~StateFehler()
{

}

