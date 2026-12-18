// Demo application for the AVR template project
// Date:
// Name:  | OST

#define F_CPU 1000000UL

#include <avr/io.h>
#include <stdio.h>
#include "led.h"
#include <util/delay.h>
#include "button.h"

typedef enum{
    ALL_OFF,
    D2_On,
    D3_On,
} state_t;

typedef enum{
    NoButton,
    _S3 = PE0, 
    _S4 = PE1,
    _S5 = PE2,
    _S6 = PE3
} Button_t;

state_t current_state = ALL_OFF;
char gen_btn_pressed = 0;
Button_t last_btn = NoButton;


int main(void) {

    init_led(D2);
    init_led(D3);
    init_led(D4);
    init_led(D5);

    write_led(D2, AUS);
    write_led(D3, AUS);
    write_led(D4, AUS);
    write_led(D5, AUS);
    _delay_ms(500);

    initAllButtons();

    while(1){
        
        switch(current_state){
            case ALL_OFF:
                if(isButtonPressed(S3)){
                    current_state = D2_On;
                    write_led(D3, EIN);

                    while(isButtonPressed(S3)){
                        _delay_ms(20);
                    }
                }
                else if (isButtonPressed(S4))
                {
                    current_state = D3_On;
                    write_led(D3, EIN);

                    while(isButtonPressed(S4)){
                        _delay_ms(20);
                    }
                }
                break;

            case D2_On:
                if(isButtonPressed(S5)){
                    current_state = ALL_OFF;
                    write_led(D2, AUS);

                    while(isButtonPressed(S5)){
                        _delay_ms(20);
                    }
                }
                break;

            case D3_On:
                if(isButtonPressed(S5)){
                    current_state = ALL_OFF;
                    write_led(D3, AUS);
                    while(isButtonPressed(S5)){
                        _delay_ms(20);
                    }
                }
                break;

            default:
                printf("This state machine case has no implementation so far.");
        }

        _delay_ms(20);
        

    }
}