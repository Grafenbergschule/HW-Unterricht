/*
 * A15_Zustand_Oberklasse.h
 * Alle Zustandsklassen erben aus dieser Basisklasse
 * Die Methoden werden in A09_Automat_Zustaende.cpp implementiert
 *
 * Created: 22.01.2023 10:24:22
 *  Author: Thomas Heß
 * This is the base class from which all the states of the fsm should be inherited
 */ 


#ifndef __CLASSSTATE_H__
#define __CLASSSTATE_H__

#include <stdint.h>
#include <string>

class State {
	public:
	virtual void entryAction() = 0;
	virtual void exitAction() = 0;
    virtual void doAction() = 0;
    virtual std::string getNameOfState() = 0;

};



#endif /* __CLASSSTATE_H__ */