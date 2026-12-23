#include "io.h"
#include <stdint.h>

#define PS2_WAIT_TIMEOUT 100000U

void ps2_wait_write(void) {
    uint32_t timeout = PS2_WAIT_TIMEOUT;
    while ((sharingan_inb(PS2_STATUS_PORT) & PS2_STATUS_IBF) && --timeout) {
    }
}

void ps2_wait_read(void) {
    uint32_t timeout = PS2_WAIT_TIMEOUT;
    while (!(sharingan_inb(PS2_STATUS_PORT) & PS2_STATUS_OBF) && --timeout) {
    }
}