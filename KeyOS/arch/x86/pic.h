#ifndef PIC_H
#define PIC_H

#define PIC_MASTER_COMMAND      0x20
#define PIC_MASTER_DATA         0x21
#define PIC_SLAVE_COMMAND       0xA0
#define PIC_SLAVE_DATA          0xA1
#define PIC_EOI                 0x20

#define IRQ_TIMER               0
#define IRQ_KEYBOARD            1
#define IRQ_CASCADE             2
#define IRQ_MOUSE_SLAVE         4

void pic_remap(void);

#endif