/*
button.c: Implementation für Taster auf EvalBoard
this source file will be part of the ostboard-Library

R. Christen
July 2026 | OST
*/

#include "button.h"
#include <avr/io.h>

typedef struct {
    volatile uint8_t *reg;
    volatile uint8_t *ddr;
    uint8_t pin;
} GpioOutputPin;

static const GpioOutputPin button_list[BUTTON_COUNT] = {
    [S3] = {&PINE, &DDRE, PE0}, 
    [S4] = {&PINE, &DDRE, PE1},
    [S5] = {&PINE, &DDRE, PE3}, 
    [S6] = {&PINE, &DDRE, PE4},
    [S7] = {&PINE, &DDRE, PE6}, 
    [S8] = {&PINE, &DDRE, PE5}
};

static uint8_t isValidButton(ButtonId button) {
    if (button < BUTTON_COUNT && button >= 0) {
        return 1;
    } else {
        return 0;
    }
}

uint8_t initButton(ButtonId id) {
    if (!isValidButton(id)) {
        return 1;
    }
    *(button_list[id].ddr) &= ~(1 << button_list[id].pin);
    return 0;
}

void initAllButtons() {
    for (ButtonId id = 0; id < BUTTON_COUNT; id++) {
        initButton(id);
    }
}

uint8_t isButtonPressed(ButtonId id) {
    if (!isValidButton(id)) {
        // A not existing buttion can never be pressed, hence the return value is 0
        return 0; 
    }
    return !(*(button_list[id].reg) & (1 << button_list[id].pin));
}
