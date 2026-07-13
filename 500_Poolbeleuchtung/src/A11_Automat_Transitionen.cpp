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
#include "A14_Variable_Global.h" // Für Zugriff auf Methoden des Automaten


//=============================================================================
// Zustandsübergangsklasse Trans_INIT2LICHT_AUS
//=============================================================================

Trans_INIT2LICHT_AUS::Trans_INIT2LICHT_AUS()
{
    ereignis = NoEvent;
}

bool Trans_INIT2LICHT_AUS::guard()
{
    return true;
}

bool Trans_INIT2LICHT_AUS::action()
{
    return true;
}

Events Trans_INIT2LICHT_AUS::getEvent()
{
    return ereignis;
}

bool Trans_INIT2LICHT_AUS::decision()
{
    return true;
}

Trans_INIT2LICHT_AUS::~Trans_INIT2LICHT_AUS()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_LICHT_AUS2WEISS
//=============================================================================

Trans_LICHT_AUS2WEISS::Trans_LICHT_AUS2WEISS()
{
    ereignis = TasterModPlus;
}

bool Trans_LICHT_AUS2WEISS::guard()
{
    return true;
}

bool Trans_LICHT_AUS2WEISS::action()
{
    return true;
}

Events Trans_LICHT_AUS2WEISS::getEvent()
{
    return ereignis;
}

bool Trans_LICHT_AUS2WEISS::decision()
{
    return true;
}

Trans_LICHT_AUS2WEISS::~Trans_LICHT_AUS2WEISS()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_WEISS2ROT
//=============================================================================

Trans_WEISS2ROT::Trans_WEISS2ROT()
{
    ereignis = TasterModPlus;
}

bool Trans_WEISS2ROT::guard()
{
    return true;
}

bool Trans_WEISS2ROT::action()
{
    return true;
}

Events Trans_WEISS2ROT::getEvent()
{
    return ereignis;
}

bool Trans_WEISS2ROT::decision()
{
    return true;
}

Trans_WEISS2ROT::~Trans_WEISS2ROT()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_ROT2GRUEN
//=============================================================================

Trans_ROT2GRUEN::Trans_ROT2GRUEN()
{
    ereignis = TasterModPlus;
}

bool Trans_ROT2GRUEN::guard()
{
    return true;
}

bool Trans_ROT2GRUEN::action()
{
    return true;
}

Events Trans_ROT2GRUEN::getEvent()
{
    return ereignis;
}

bool Trans_ROT2GRUEN::decision()
{
    return true;
}

Trans_ROT2GRUEN::~Trans_ROT2GRUEN()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_GRUEN2BLAU
//=============================================================================

Trans_GRUEN2BLAU::Trans_GRUEN2BLAU()
{
    ereignis = TasterModPlus;
}

bool Trans_GRUEN2BLAU::guard()
{
    return true;
}

bool Trans_GRUEN2BLAU::action()
{
    return true;
}

Events Trans_GRUEN2BLAU::getEvent()
{
    return ereignis;
}

bool Trans_GRUEN2BLAU::decision()
{
    return true;
}

Trans_GRUEN2BLAU::~Trans_GRUEN2BLAU()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_BLAU2VERLAUF
//=============================================================================

Trans_BLAU2VERLAUF::Trans_BLAU2VERLAUF()
{
    ereignis = TasterModPlus;
}

bool Trans_BLAU2VERLAUF::guard()
{
    return true;
}

bool Trans_BLAU2VERLAUF::action()
{
    return true;
}

Events Trans_BLAU2VERLAUF::getEvent()
{
    return ereignis;
}

bool Trans_BLAU2VERLAUF::decision()
{
    return true;
}

Trans_BLAU2VERLAUF::~Trans_BLAU2VERLAUF()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_VERLAUF2LICHT_AUS
//=============================================================================

Trans_VERLAUF2LICHT_AUS::Trans_VERLAUF2LICHT_AUS()
{
    ereignis = NoEvent;
}

bool Trans_VERLAUF2LICHT_AUS::guard()
{
    if (Sensor::istHell() == true)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Trans_VERLAUF2LICHT_AUS::action()
{
    return true;
}

Events Trans_VERLAUF2LICHT_AUS::getEvent()
{
    return ereignis;
}

bool Trans_VERLAUF2LICHT_AUS::decision()
{
    return true;
}

Trans_VERLAUF2LICHT_AUS::~Trans_VERLAUF2LICHT_AUS()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_BLAU2LICHT_AUS
//=============================================================================

Trans_BLAU2LICHT_AUS::Trans_BLAU2LICHT_AUS()
{
    ereignis = NoEvent;
}

bool Trans_BLAU2LICHT_AUS::guard()
{
    if (Sensor::istHell() == true)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Trans_BLAU2LICHT_AUS::action()
{
    return true;
}

Events Trans_BLAU2LICHT_AUS::getEvent()
{
    return ereignis;
}

bool Trans_BLAU2LICHT_AUS::decision()
{
    return true;
}

Trans_BLAU2LICHT_AUS::~Trans_BLAU2LICHT_AUS()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_GRUEN2LICHT_AUS
//=============================================================================

Trans_GRUEN2LICHT_AUS::Trans_GRUEN2LICHT_AUS()
{
    ereignis = NoEvent;
}

bool Trans_GRUEN2LICHT_AUS::guard()
{
    if (Sensor::istHell() == true)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Trans_GRUEN2LICHT_AUS::action()
{
    return true;
}

Events Trans_GRUEN2LICHT_AUS::getEvent()
{
    return ereignis;
}

bool Trans_GRUEN2LICHT_AUS::decision()
{
    return true;
}

Trans_GRUEN2LICHT_AUS::~Trans_GRUEN2LICHT_AUS()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_ROT2LICHT_AUS
//=============================================================================

Trans_ROT2LICHT_AUS::Trans_ROT2LICHT_AUS()
{
    ereignis = NoEvent;
}

bool Trans_ROT2LICHT_AUS::guard()
{
    if (Sensor::istHell() == true)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Trans_ROT2LICHT_AUS::action()
{
    return true;
}

Events Trans_ROT2LICHT_AUS::getEvent()
{
    return ereignis;
}

bool Trans_ROT2LICHT_AUS::decision()
{
    return true;
}

Trans_ROT2LICHT_AUS::~Trans_ROT2LICHT_AUS()
{
}


//=============================================================================
// Zustandsübergangsklasse Trans_WEISS2LICHT_AUS
//=============================================================================

Trans_WEISS2LICHT_AUS::Trans_WEISS2LICHT_AUS()
{
    ereignis = NoEvent;
}

bool Trans_WEISS2LICHT_AUS::guard()
{
    if (Sensor::istHell() == true)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Trans_WEISS2LICHT_AUS::action()
{
    return true;
}

Events Trans_WEISS2LICHT_AUS::getEvent()
{
    return ereignis;
}

bool Trans_WEISS2LICHT_AUS::decision()
{
    return true;
}

Trans_WEISS2LICHT_AUS::~Trans_WEISS2LICHT_AUS()
{
}


