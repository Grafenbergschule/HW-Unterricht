/*
 * A08_Automat_Zustaende.h
 *
 *
 * Schritt 08:  Definition der Zustandsklassen des Automaten inkl. ihrer Methoden
 *              Für jeden Zustand wird eine eigene Klasse definiert und die zugehörigen Methoden deklariert
 *
 * Created: 22.01.2023 10:32:23
 *  Author: Thomas Heß
 *  Implements all the states of the finite state machine
 *  ApplicationState States of FSM
 */ 


#ifndef CLASSAPPLICATIONSTATES_H_
#define CLASSAPPLICATIONSTATES_H_

#include "A15_Zustand_Oberklasse.h"

#include <stdint.h> 

/*
 *  Initialisierungszustand
*/
class StateInitialisierung : public State {
  public: 
    void entryAction();
    void exitAction();
    void doAction();

    std::string getNameOfState();

    StateInitialisierung();
    ~StateInitialisierung();
    
};

/*
 *  Licht aus Zustand
*/
class StateLICHT_AUS : public State {
  public:
    void entryAction();
    void exitAction();
    void doAction();
    std::string getNameOfState();

    StateLICHT_AUS();
    ~StateLICHT_AUS();
};

/*
 *  Verlauf Zustand
*/
class StateVERLAUF : public State {
  public:
    void entryAction();
    void exitAction();
    void doAction();
    std::string getNameOfState();

    StateVERLAUF();
    ~StateVERLAUF();
};

/*
 *  Blau Zustand
*/
class StateBLAU : public State {
  public:
    void entryAction();
    void exitAction();
    void doAction();
    std::string getNameOfState();

    StateBLAU();
    ~StateBLAU();
};

/*
 *  Gruen Zustand
*/
class StateGRUEN : public State {
  public:
    void entryAction();
    void exitAction();
    void doAction();
    std::string getNameOfState();

    StateGRUEN();
    ~StateGRUEN();
};

/*
 *  Rot Zustand
*/
class StateROT : public State {
  public:
    void entryAction();
    void exitAction();
    void doAction();
    std::string getNameOfState();

    StateROT();
    ~StateROT();
};

/*
 *  Weiss Zustand
*/
class StateWEISS : public State {
  public:
    void entryAction();
    void exitAction();
    void doAction();
    std::string getNameOfState();

    StateWEISS();
    ~StateWEISS();
};









#endif /* CLASSAPPLICATIONSTATES_H_ */