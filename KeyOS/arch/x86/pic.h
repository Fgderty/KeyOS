#ifndef PIC_H
#define PIC_H

#include <stdint.h>

#define PIC_MASTER_COMMAND      0x20
#define PIC_MASTER_DATA         0x21
#define PIC_SLAVE_COMMAND       0xA0
#define PIC_SLAVE_DATA          0xA1
#define POST_DELAY_PORT         0x80

#define ICW1_INIT               0x11
#define PIC_MASTER_OFFSET       0x20
#define PIC_SLAVE_OFFSET        0x28
#define PIC_MASTER_CASCADE      4
#define PIC_SLAVE_CASCADE       2
#define ICW4_8086               0x01
#define PIC_MASK_ALL            0xFF
#define PIC_EOI                 0x20

#define IRQ_TIMER           0
#define IRQ_KEYBOARD        1
#define IRQ_CASCADE         2
#define IRQ_MOUSE_SLAVE     4

void pic_remap(void);

#endif