#ifndef SWITCH_H_
#define SWITCH_H_
/* switch.h: Schnittstellendefinition fuer externe Taster extS1 ... extS8 */

#include <stdint.h>

typedef enum {
    extS1, 
    extS2,
    extS3,
    extS4,
    extS5,
    extS6,
    extS7,
    extS8,
    SWITCH_COUNT
} SwitchId;

void switchInitAll(void);
uint8_t switchReadState(SwitchId sw); 

#endif /*SWITCH_H_*/
