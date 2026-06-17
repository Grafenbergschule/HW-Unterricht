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

class Trans_Initialisierung_Bereit : public Transition
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

            Trans_Initialisierung_Bereit();
            ~Trans_Initialisierung_Bereit();

};

class Trans_Bereit_Einfahren : public Transition //Transition von Bereit nach Einfahren hier ergänzen
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

		Trans_Bereit_Einfahren(); 
		~Trans_Bereit_Einfahren(); 

            

};




class Trans_Einfahren_Heizen : public Transition
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

            Trans_Einfahren_Heizen();
            ~Trans_Einfahren_Heizen();

};


class Trans_Heizen_Ausfahren : public Transition
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

            Trans_Heizen_Ausfahren();
            ~Trans_Heizen_Ausfahren();

};

class Trans_Heizen_Ausfahren_Zeit : public Transition
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

            Trans_Heizen_Ausfahren_Zeit();
            ~Trans_Heizen_Ausfahren_Zeit();

};


class Trans_Ausfahren_Bereit : public Transition
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

            Trans_Ausfahren_Bereit();
            ~Trans_Ausfahren_Bereit();

};


class Trans_Einfahren_Error : public Transition
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

            Trans_Einfahren_Error();
            ~Trans_Einfahren_Error();

};


class Trans_Ausfahren_Error : public Transition
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

            Trans_Ausfahren_Error();
            ~Trans_Ausfahren_Error();

};

class Trans_SoftReset : public Transition
{
		// properties
		private:
	
		public:
			bool guard();
			bool action();
			Events getEvent();
			bool decision();

            Trans_SoftReset();
            ~Trans_SoftReset();

};


#endif /* APPLICATIONTRANSITIONS_H_ */