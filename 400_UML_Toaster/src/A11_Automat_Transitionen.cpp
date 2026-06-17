/*
 * A11_Automat_Transitionen.cpp
 *
 * Schritt 11:  Definition der einzelnen Methoden für die Transitionsklassen aus A10_Automat_Transitionen.h
 *
 * Created: 12.02.2023 23:15:36
 *  Author: Thomas Heß
 */

#include <stdint.h>

#include "A10_Automat_Transitionen.h"
#include "A05_Hardware_Methoden.h" // Für die Transitionsaktionen
#include "A14_Variable_Global.h"   // Für Zugriff auf Methoden des Automaten

//=============================================================================
// Zustandsübergangsklasse Trans_Initialisierung_Bereit
//=============================================================================

// default constructor
Trans_Initialisierung_Bereit::Trans_Initialisierung_Bereit()
{
    ereignis = NoEvent; // unbedingter Übergang, also muss am ENde der entry() für Initialieierung
                        // sendEvent(NoEvent) kommen um diesen Übergang auszulösen.
}

bool Trans_Initialisierung_Bereit::guard()
{
    return true;
}
bool Trans_Initialisierung_Bereit::action()
{
    return true;
}
Events Trans_Initialisierung_Bereit::getEvent()
{
    return ereignis;
}
bool Trans_Initialisierung_Bereit::decision()
{
    return true;
}

// default destructor
Trans_Initialisierung_Bereit::~Trans_Initialisierung_Bereit()
{
}

//=============================================================================
// Zustandsübergangsklasse Trans_      Hier ergänzen: Übergangsklasse von Bereit nach Einfahren
//=============================================================================

// default constructor
Trans_Bereit_Einfahren::Trans_Bereit_Einfahren()
{
    ereignis = EndschalterDrinnen; //falscher Taster (PC13)
}
bool Trans_Bereit_Einfahren::guard()
{
    return true;
}
bool Trans_Bereit_Einfahren::action()
{
    return true;
}
Events Trans_Bereit_Einfahren::getEvent()
{
    return ereignis;
}
bool Trans_Bereit_Einfahren::decision()
{
    return true;
}

// default destructor
Trans_Bereit_Einfahren::~Trans_Bereit_Einfahren()
{
}

//=============================================================================
// Zustandsübergangsklasse Trans_Einfahren_Heizen
//=============================================================================

// default constructor
Trans_Einfahren_Heizen::Trans_Einfahren_Heizen()
{
    ereignis = EndschalterDrinnen;
}
bool Trans_Einfahren_Heizen::guard()
{
    return true;
}

bool Trans_Einfahren_Heizen::action()
{
    return true;
}
Events Trans_Einfahren_Heizen::getEvent()
{
    return ereignis;
}
bool Trans_Einfahren_Heizen::decision()
{
    return true;
}

// default destructor
Trans_Einfahren_Heizen::~Trans_Einfahren_Heizen()
{
}

//=============================================================================
// Zustandsübergangsklasse Trans_Heizen_Ausfahren
//=============================================================================

// default constructor
Trans_Heizen_Ausfahren::Trans_Heizen_Ausfahren()
{
    ereignis = TasterStopp;
}
bool Trans_Heizen_Ausfahren::guard()
{

    return true;
}
bool Trans_Heizen_Ausfahren::action()
{
    Display::locate(0, 1);
    Display::print("Guten Appetit!");
    return true;
}
Events Trans_Heizen_Ausfahren::getEvent()
{
    return ereignis;
}
bool Trans_Heizen_Ausfahren::decision()
{
    return true;
}

// default destructor
Trans_Heizen_Ausfahren::~Trans_Heizen_Ausfahren()
{
}

//=============================================================================
// Zustandsübergangsklasse Trans_Heizen_Ausfahren_Zeit
//=============================================================================

// default constructor
Trans_Heizen_Ausfahren_Zeit::Trans_Heizen_Ausfahren_Zeit()
{
    ereignis = Tick;
}
bool Trans_Heizen_Ausfahren_Zeit::guard()
{
    if (derAutomat.fsm_get_timeInState() >= 15)
    {
        return true;
    }
    else
    {
        return false;
    }
}
bool Trans_Heizen_Ausfahren_Zeit::action()
{
    Display::locate(0, 1);
    Display::print("Fast schwarz!");
    return true;
}
Events Trans_Heizen_Ausfahren_Zeit::getEvent()
{
    return ereignis;
}
bool Trans_Heizen_Ausfahren_Zeit::decision()
{
    return true;
}

// default destructor
Trans_Heizen_Ausfahren_Zeit::~Trans_Heizen_Ausfahren_Zeit()
{
}

//=============================================================================
// Zustandsübergangsklasse Trans_Ausfahren_Bereit
//=============================================================================

// default constructor
Trans_Ausfahren_Bereit::Trans_Ausfahren_Bereit()
{
    ereignis = EndschalterDraussen;
}
bool Trans_Ausfahren_Bereit::guard()
{

    return true;
}
bool Trans_Ausfahren_Bereit::action()
{

    return true;
}
Events Trans_Ausfahren_Bereit::getEvent()
{
    return ereignis;
}
bool Trans_Ausfahren_Bereit::decision()
{
    return true;
}

// default destructor
Trans_Ausfahren_Bereit::~Trans_Ausfahren_Bereit()
{
}




//=============================================================================
// Zustandsübergangsklasse Trans_Ausfahren_Error
//=============================================================================

// default constructor
Trans_Ausfahren_Error::Trans_Ausfahren_Error()
{
    ereignis = EndschalterDraussen;
}
bool Trans_Ausfahren_Error::guard()
{

    return true;
}
bool Trans_Ausfahren_Error::action()
{

    return true;
}
Events Trans_Ausfahren_Error::getEvent()
{
    return ereignis;
}
bool Trans_Ausfahren_Error::decision()
{
    return true;
}

// default destructor
Trans_Ausfahren_Error::~Trans_Ausfahren_Error()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_Einfahren_Error
//=============================================================================

// default constructor
Trans_Einfahren_Error::Trans_Einfahren_Error()
{
    ereignis = Tick; 
}
bool Trans_Einfahren_Error::guard()
{
    if (derAutomat.fsm_get_timeInState() >= 5)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Trans_Einfahren_Error::action()
{

    return true;
}
Events Trans_Einfahren_Error::getEvent()
{
    return ereignis;
}
bool Trans_Einfahren_Error::decision()
{
    return true;
}

// default destructor
Trans_Einfahren_Error::~Trans_Einfahren_Error()
{
}



//=============================================================================
// Zustandsübergangsklasse SoftReset
//=============================================================================

// default constructor
Trans_SoftReset::Trans_SoftReset()
{
    ereignis = Tick; 
}
bool Trans_SoftReset::guard()
{
    return Reset::softReset();
}

bool Trans_SoftReset::action()
{

    return true;
}
Events Trans_SoftReset::getEvent()
{
    return ereignis;
}
bool Trans_SoftReset::decision()
{
    return true;
}

// default destructor
Trans_SoftReset::~Trans_SoftReset()
{
}

