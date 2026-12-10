#include "io.h"

#include <stdint.h>

void ps2_wait_write(void){
    while(sharingan_inb(0x64) & 0x02);
}

void ps2_wait_read(void){
    while(!(sharingan_inb(0x64) & 0x01));
}