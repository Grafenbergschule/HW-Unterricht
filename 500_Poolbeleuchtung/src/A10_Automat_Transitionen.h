/*
 * A10_Automat_Transitionen.h
 * 
 * Schritt 10:	Definition der Transitionsklassen des Automaten inkl. ihrer Methoden
 * 				Für jede Transition wird eine eigene Klasse definiert und die zugehörigen Methoden deklariert
 * 
 * Created: 04.11.2023 22:54:01
 *  Author: Thomas Heß
 */ 


#ifndef APPLICATIONTRANSITIONS_H_
#define APPLICATIONTRANSITIONS_H_

#include "A03_Ereignisse_Transition_Oberklasse.h"

#include <stdint.h>

class Trans_INIT2LICHT_AUS : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_INIT2LICHT_AUS();
		~Trans_INIT2LICHT_AUS();

};

class Trans_LICHT_AUS2WEISS : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_LICHT_AUS2WEISS();
		~Trans_LICHT_AUS2WEISS();

};

class Trans_WEISS2ROT : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_WEISS2ROT();
		~Trans_WEISS2ROT();

};

class Trans_ROT2GRUEN : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_ROT2GRUEN();
		~Trans_ROT2GRUEN();

};

class Trans_GRUEN2BLAU : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_GRUEN2BLAU();
		~Trans_GRUEN2BLAU();

};

class Trans_BLAU2VERLAUF : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_BLAU2VERLAUF();
		~Trans_BLAU2VERLAUF();

};

class Trans_VERLAUF2LICHT_AUS : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_VERLAUF2LICHT_AUS();
		~Trans_VERLAUF2LICHT_AUS();

};

class Trans_BLAU2LICHT_AUS : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_BLAU2LICHT_AUS();
		~Trans_BLAU2LICHT_AUS();

};

class Trans_GRUEN2LICHT_AUS : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_GRUEN2LICHT_AUS();
		~Trans_GRUEN2LICHT_AUS();

};

class Trans_ROT2LICHT_AUS : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_ROT2LICHT_AUS();
		~Trans_ROT2LICHT_AUS();

};

class Trans_WEISS2LICHT_AUS : public Transition
{
	public:
		bool guard();
		bool action();
		Events getEvent();
		bool decision();

		Trans_WEISS2LICHT_AUS();
		~Trans_WEISS2LICHT_AUS();

};


#endif /* APPLICATIONTRANSITIONS_H_ */