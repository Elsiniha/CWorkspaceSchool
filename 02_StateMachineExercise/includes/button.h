#ifndef BUTTON_H_
#define BUTTON_H_
/* button.h: Schnittstellendefinition fuer Taster */

#include <stdint.h>

typedef enum {
    S3, 
    S4,
    S5,
    S6,
    S7,
    S8,
    BUTTON_COUNT
} ButtonId;

//extern const uint8_t availableSwitches[];
//extern const uint8_t numSwitches;

uint8_t initButton(ButtonId button); 
void initAllButtons(void);

uint8_t isButtonPressed(ButtonId button); 

#endif /*BUTTON_H_*/
