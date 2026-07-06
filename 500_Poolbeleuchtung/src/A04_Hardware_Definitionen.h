/*
 * A04_Hardware_Definitionen.h
 * Schritt 04:  Headerfile für Definitionen hardwarebasierter Komponenten
 *              z.B: Bits, Portpins, ...
 *              Organisation in namespaces
 *
 * Created: 21.01.2023 15:44:07
 *  Author: Thomas Heß
 */ 


#ifndef HARDWARE_HWDEFS_H_
#define HARDWARE_HWDEFS_H_



namespace ExtInterruptPins{

    #define S_START     PB0
    #define S_STOPP     PB3
   //  #define B_DRINNEN   PA1  // Sturm-Board
    #define B_DRINNEN PC13 // Didactic Elements, "User-Button"
    #define B_DRAUSSEN  PA6
    #define T_MOD_PLUS PB0

}

namespace LEDs
{
    #define LED_READY   PC5

    #define LED_RED PC6
    #define LED_GREEN PC7
    #define LED_BLUE PC8
}

namespace Motor
{
    #define MOTOR_A     PC0
    #define MOTOR_B     PC3
}

namespace Heizung
{
    #define HEIZUNG     PC7
}


namespace Timers 
{
    // #define für einzelne Konfigurationsbits

    // RCC_APB1ENR
    #define TIM6EN 4
    #define TIM7EN 5

    // TIMx_CR1, CEN... counter enable
    #define CEN 0

    // TIMx_DIER, UIE ... Update Interrupt Enable
    #define UIE 0

    // TIMx_SR, UIF ... Update Interrupt Flag
    #define UIF 0
}

namespace Bluetooth
{
    // BT TX-Pin
    #define BT_TX PB_10

    // BT RX-Pin
    #define BT_RX PB_11

    // BT enable pin
    #define BT_EN PB_12
}

namespace Sensor
{
    #define LICHTSENSOR PA0

    #define TEMPSENSOR_SCL PB8
    #define TEMPSENSOR_SDA PB9
}
#endif /* HARDWARE_HWDEFS_H_ */