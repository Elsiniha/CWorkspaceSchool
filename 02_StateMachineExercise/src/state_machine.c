#include "state_machines.h"
#include "led.h"
#include "button.h"

static state_t current_state = STATE_NONE;
static state_t previous_state;

void stateMachineInit(state_t init_state){
    current_state = INIT;
    previous_state = STATE_NONE;
}

void setState(state_t state){
    current_state = state;
}

state_t get_state(){
    return current_state;
}

uint8_t isEntryAction(state_t for_state){
    if(isExitAction(for_state)){
        previous_state = current_state;
        return 1;
    }
    return 0;
}

uint8_t isExitAction(state_t for_state){
    return current_state != previous_state;
}