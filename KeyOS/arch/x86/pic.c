#include "pic.h"
#include "io.h"

#define POST_DELAY_PORT         0x80
#define ICW1_INIT               0x11
#define PIC_MASTER_OFFSET       0x20
#define PIC_SLAVE_OFFSET        0x28
#define PIC_MASTER_CASCADE      4
#define PIC_SLAVE_CASCADE       2
#define ICW4_8086               0x01
#define PIC_MASK_ALL            0xFF

static inline void __attribute__((always_inline)) io_wait(void) {
    geass_outb(POST_DELAY_PORT, 0);
}

void pic_remap(void) {
    geass_outb(PIC_MASTER_COMMAND, ICW1_INIT); io_wait();
    geass_outb(PIC_SLAVE_COMMAND,  ICW1_INIT); io_wait();

    geass_outb(PIC_MASTER_DATA, PIC_MASTER_OFFSET); io_wait();
    geass_outb(PIC_SLAVE_DATA,  PIC_SLAVE_OFFSET);  io_wait();

    geass_outb(PIC_MASTER_DATA, PIC_MASTER_CASCADE); io_wait();
    geass_outb(PIC_SLAVE_DATA,  PIC_SLAVE_CASCADE);  io_wait();

    geass_outb(PIC_MASTER_DATA, ICW4_8086); io_wait();
    geass_outb(PIC_SLAVE_DATA,  ICW4_8086); io_wait();

    geass_outb(PIC_MASTER_DATA, PIC_MASK_ALL); io_wait();
    geass_outb(PIC_SLAVE_DATA,  PIC_MASK_ALL); io_wait();
}