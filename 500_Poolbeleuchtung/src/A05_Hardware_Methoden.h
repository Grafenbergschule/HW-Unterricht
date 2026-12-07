/*
 * A05_Hardware_Methoden.h
 * Schritt 05:  Headerfile zur Deklaration der Methoden für den Zugriff auf die Hardware-Ressourcen
 *              Organisation in namespaces
 * 
 *
 * Created: 21.01.2023 15:51:44
 *  Author: Thomas Heß
 */ 


#ifndef HARDWARE_H_
#define HARDWARE_H_

#include <stddef.h>  // für size_t
#include <stdint.h> // für uint8_t
#include <stdbool.h> // damit bool als (abgeleiteter) Datentyp existiert
//#include <WString.h>


namespace Display{
    void init();
    void locate(int, int);
    void print(const char*, ...);
    void lcdAusgWasserT_Modus(); 
}


namespace Seriell{
    void init(void);
    void print(const char*, ...);
}

namespace ExtInterruptPins{

    void init_ModPlus(); 

}

namespace LEDs
{
    void init(); // LEDs initialisieren
    void red(bool OnOff);
    void green(bool OnOff);
    void blue(bool OnOff);
}

namespace Timers{
    
    void init_TIM7_interrupt(void);
    void isr_TIM7(void);

    void TIM7_start(void);
    void TIM7_stop(void);
}

namespace Sensor
{
    void init_Lichtsensor(void);
    bool istHell(void);
    double Lichtsensor_messen(void);

    void init_Temperatursensor(void);
    int read_Temperatursensor(void); // returns temperature in °C as an integer
}

#endif /* HARDWARE_H_ */