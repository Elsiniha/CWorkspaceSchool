#ifndef STATE_MACHINE_H_
#define STATE_MACHINE_H_

#include <stdint.h>

typedef enum{
    STATE_NONE, 
    INIT, 
    D2_ON, 
    D3_ON, 
    ALL_OFF
} state_t;

void stateMachineInit(state_t init_state);

void setState(state_t state);

state_t get_state();

uint8_t isEntryAction(state_t for_state);

uint8_t isExitAction(state_t for_state);

#define ENTRY_ACTION if (isEntryAction()) //definiert ein Makro welches den return wert der Methode annimmt
#define EXIT_ACTION if (isExitAction())

#endif /*STATE_MACHINE_H_*/