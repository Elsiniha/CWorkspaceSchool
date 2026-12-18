/*
switch.c: Implementation für esterne Schalter
this source file will be part of the ostboard-Library

R. Christen
November 2026 | OST
*/

#include "switch.h"
#include <avr/io.h>

typedef struct {
    volatile uint8_t *reg;
    volatile uint8_t *ddr;
    uint8_t pin;
} GpioOutputPin;

static const GpioOutputPin switch_list[SWITCH_COUNT] = {
    [extS1] = {&PINA, &DDRA, PA0}, 
    [extS2] = {&PINA, &DDRA, PA1}, 
    [extS3] = {&PINA, &DDRA, PA2}, 
    [extS4] = {&PINA, &DDRA, PA3},
    [extS5] = {&PINA, &DDRA, PA4}, 
    [extS6] = {&PINA, &DDRA, PA5},
    [extS7] = {&PINA, &DDRA, PA6}, 
    [extS8] = {&PINA, &DDRA, PA7}
};

static uint8_t isValidSwitch(SwitchId sw) {
    if (sw < SWITCH_COUNT && sw >= 0) {
        return 1;
    } else {
        return 0;
    }
}

static uint8_t initSwitch(SwitchId id) {
    if (!isValidSwitch(id)) {
        return 1;
    }
    *(switch_list[id].ddr) &= ~(1 << switch_list[id].pin);
    return 0;
}

void switchInitAll() {
    for (SwitchId id = 0; id < SWITCH_COUNT; id++) {
        initSwitch(id);
    }
}

uint8_t switchReadState(SwitchId id) {
    if (!isValidSwitch(id)) {
        // A not existing buttion can never be pressed, hence the return value is 0
        return 0; 
    }
    return (*(switch_list[id].reg) & (1 << switch_list[id].pin));
}
