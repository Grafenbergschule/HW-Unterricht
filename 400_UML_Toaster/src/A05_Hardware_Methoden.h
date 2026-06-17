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
#include <WString.h>


namespace Display{
    void init();
    void clear(); 
    void locate(int, int);
    void print(const char*, ...);
}




namespace Seriell{
    void init(void);
    void print(const char*, ...);
}

namespace ExtInterruptPins{
    void isr_Start(void);
    void isr_Stopp(void);
    void isr_Drinnen(void);
    void isr_Draussen(void);
    
    
    void isr_SoftReset(void);
    void init_extint_SoftReset(void);

    void init_extint_Start(void);
    void init_extint_Stopp(void);
    void init_extint_Drinnen(void);
    void init_extint_Draussen(void);



    void extint_Start_enable(void);
    void extint_Start_disable(void);

    void extint_Stopp_enable(void);
    void extint_Stopp_disable(void);

    void extint_Drinnen_enable(void);
    void extint_Drinnen_disable(void);

    void extint_SoftReset_enable(void);
    void extint_SoftReset_disable(void);
    void extint_Draussen_enable(void);
    void extint_Draussen_disable(void);
    

}


namespace Reset
{
    void init();
    bool softReset();
    void hardReset();
}
namespace LEDs
{
    void init(); // LEDs initialisieren
    void ready(bool OnOff); // LED_READY an- bzw. abschalten
    void error(bool OnOff); // Fehler-LED an- bzw. abschalten
}

namespace Motor
{
    void init(); // Motor initialisieren
    void linkslauf();
    void rechtslauf();
    void stopp();
}

namespace Heizung
{
    void init(); // Heizung initialisieren
    void heizelement(bool OnOff);
}

namespace Timers{
    
    void init_TIM7_interrupt(void);
    void isr_TIM7(void);

    void TIM7_start(void);
    void TIM7_stop(void);
}

namespace Bluetooth
{

    void HM10_init(void);
    int HM10_available(void);
    
    int HM10_read(void);
    
    unsigned int HM10_readString(String* buf);

}

#endif /* HARDWARE_H_ */