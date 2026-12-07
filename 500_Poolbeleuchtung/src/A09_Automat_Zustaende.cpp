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
#include <string>

//=============================================================================
// Zustandsklasse StateInitialisierung
//=============================================================================
void StateInitialisierung::entryAction(){

    ExtInterruptPins::init_ModPlus(); 
    LEDs::init(); // LEDs initialisieren 
    Display::init(); // Display initialisieren

    derAutomat.sendEvent(NoEvent); 
}

void StateInitialisierung::exitAction()
{
}

void StateInitialisierung::doAction()
{
    Seriell::print("Zustand INITIALISIERUNG\n");
}

std::string StateInitialisierung::getNameOfState()
{
    return "INIT";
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
// Zustandsklasse StateLICHT_AUS
//=============================================================================
void StateLICHT_AUS::entryAction()
{
}

void StateLICHT_AUS::exitAction()
{
}

void StateLICHT_AUS::doAction()
{
    Seriell::print("Zustand LICHT_AUS\n");
}

StateLICHT_AUS::StateLICHT_AUS()
{

}

StateLICHT_AUS::~StateLICHT_AUS()
{

}

std::string StateLICHT_AUS::getNameOfState()
{
    return "LICHT_AUS";
}

//=============================================================================
// Zustandsklasse StateVERLAUF
//=============================================================================
void StateVERLAUF::entryAction()
{
}

void StateVERLAUF::exitAction()
{
}

void StateVERLAUF::doAction()
{
    Sensor::istHell();
    Seriell::print("Zustand VERLAUF\n");
}

StateVERLAUF::StateVERLAUF()
{

}

StateVERLAUF::~StateVERLAUF()
{

}

std::string StateVERLAUF::getNameOfState()
{
    return "VERLAUF";
}

//=============================================================================
// Zustandsklasse StateBLAU
//=============================================================================
void StateBLAU::entryAction()
{
}

void StateBLAU::exitAction()
{
}

void StateBLAU::doAction()
{
    Sensor::istHell();
    Seriell::print("Zustand BLAU\n");
}

StateBLAU::StateBLAU()
{

}

StateBLAU::~StateBLAU()
{

}

std::string StateBLAU::getNameOfState()
{
    return "BLAU";
}

//=============================================================================
// Zustandsklasse StateGRUEN
//=============================================================================
void StateGRUEN::entryAction()
{
}

void StateGRUEN::exitAction()
{
}

void StateGRUEN::doAction()
{
    Sensor::istHell();
    Seriell::print("Zustand GRUEN\n");
}

StateGRUEN::StateGRUEN()
{

}

StateGRUEN::~StateGRUEN()
{

}

std::string StateGRUEN::getNameOfState()
{
    return "GRUEN";
}

//=============================================================================
// Zustandsklasse StateROT
//=============================================================================
void StateROT::entryAction()
{
}

void StateROT::exitAction()
{
}

void StateROT::doAction()
{
    Sensor::istHell();
    Seriell::print("Zustand ROT\n");
}

StateROT::StateROT()
{

}

StateROT::~StateROT()
{

}

std::string StateROT::getNameOfState()
{
    return "ROT";
}

//=============================================================================
// Zustandsklasse StateWEISS
//=============================================================================
void StateWEISS::entryAction()
{
}

void StateWEISS::exitAction()
{
}

void StateWEISS::doAction()
{
    Sensor::istHell();
    Seriell::print("Zustand WEISS\n");
}

StateWEISS::StateWEISS()
{

}

StateWEISS::~StateWEISS()
{

}

std::string StateWEISS::getNameOfState()
{
    return "WEISS";
}


