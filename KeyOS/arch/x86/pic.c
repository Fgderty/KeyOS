#include "pic.h"
#include "io.h"

static void io_wait(){
    geass_outb(POST_DELAY_PORT, 0);
}

void pic_remap(){
    geass_outb(PIC_MASTER_COMMAND, ICW1_INIT);io_wait();
    geass_outb(PIC_SLAVE_COMMAND, ICW1_INIT);io_wait();

    geass_outb(PIC_MASTER_DATA, PIC_MASTER_OFFSET);io_wait();
    geass_outb(PIC_SLAVE_DATA, PIC_SLAVE_OFFSET);io_wait();

    geass_outb(PIC_MASTER_DATA, PIC_MASTER_CASCADE);io_wait();
    geass_outb(PIC_SLAVE_DATA, PIC_SLAVE_CASCADE);io_wait();

    geass_outb(PIC_MASTER_DATA, ICW4_8086);io_wait();
    geass_outb(PIC_SLAVE_DATA, ICW4_8086);io_wait();

    geass_outb(PIC_MASTER_DATA, PIC_MASK_ALL);io_wait();
    geass_outb(PIC_SLAVE_DATA, PIC_MASK_ALL);io_wait();
}