#ifndef IO_H
#define IO_H

#include <stdint.h>

#define PS2_DATA_PORT               0x60
#define PS2_STATUS_PORT             0x64
#define PS2_COMMAND_PORT            0x64

#define PS2_STATUS_OBF              (1 << 0)
#define PS2_STATUS_IBF              (1 << 1)

#define PS2_CMD_READ_CFG            0x20
#define PS2_CMD_WRITE_CFG           0x60
#define PS2_CMD_ENABLE_MOUSE        0xA8
#define PS2_CMD_WRITE_MOUSE         0xD4
#define PS2_CFG_IRQ12               (1 << 1)
#define PS2_CFG_MOUSE_CLK_DIS       (1 << 5)
#define PS2_CFG_IRQ1                (1 << 0)
#define PS2_CFG_KBD_CLK_DIS         (1 << 4)
#define PS2_CFG_TRANSLATION         (1 << 6)

extern void geass_outb(uint16_t port, uint8_t value);
extern uint8_t sharingan_inb(uint16_t port);

void ps2_wait_write(void);
void ps2_wait_read(void);

#endif