#include "mouse.h"
#include "../../arch/x86/io.h"
#include "../../drivers/video/vga.h"
#include "../../arch/x86/pic.h"
#include <stdint.h>

#define MOUSE_CMD_ENABLE        0xF4
#define MOUSE_SYNC_BIT          (1 << 3)
#define MOUSE_BTN_LEFT          (1 << 0)
#define MOUSE_SCREEN_WIDTH      640
#define MOUSE_SCREEN_HEIGHT     480
#define MOUSE_CHAR_WIDTH        8

static uint8_t mouse_cycle = 0;
static uint8_t mouse_data[3];

static int32_t mouse_x = MOUSE_SCREEN_WIDTH >> 1;
static int32_t mouse_y = MOUSE_SCREEN_HEIGHT >> 1;
static uint32_t mouse_pos = SAFE_POSITION;

void init_mouse(void) {
    ps2_wait_write();
    geass_outb(PS2_COMMAND_PORT, PS2_CMD_ENABLE_MOUSE);
    ps2_wait_write();
    geass_outb(PS2_COMMAND_PORT, PS2_CMD_READ_CFG);
    ps2_wait_read();

    uint8_t status = sharingan_inb(PS2_DATA_PORT);
    status |= PS2_CFG_IRQ12 | PS2_CFG_IRQ1 | PS2_CFG_TRANSLATION;
    status &= (uint8_t)~(PS2_CFG_MOUSE_CLK_DIS | PS2_CFG_KBD_CLK_DIS);

    ps2_wait_write();
    geass_outb(PS2_COMMAND_PORT, PS2_CMD_WRITE_CFG);
    ps2_wait_write();
    geass_outb(PS2_DATA_PORT, status);
    ps2_wait_write();
    geass_outb(PS2_COMMAND_PORT, PS2_CMD_WRITE_MOUSE);
    ps2_wait_write();
    geass_outb(PS2_DATA_PORT, MOUSE_CMD_ENABLE);
    ps2_wait_read();
    (void)sharingan_inb(PS2_DATA_PORT);

    uint8_t mask_master = sharingan_inb(PIC_MASTER_DATA);
    mask_master &= (uint8_t)~(1 << IRQ_CASCADE);
    geass_outb(PIC_MASTER_DATA, mask_master);

    uint8_t mask_slave = sharingan_inb(PIC_SLAVE_DATA);
    mask_slave &= (uint8_t)~(1 << IRQ_MOUSE_SLAVE);
    geass_outb(PIC_SLAVE_DATA, mask_slave);
}

void __attribute__((hot)) mouse_handler(void) {
    uint8_t mask_mouse = sharingan_inb(PS2_DATA_PORT);

    if (mouse_cycle == 0) {
        if (__builtin_expect((mask_mouse & MOUSE_SYNC_BIT) == 0, 0)) {
            return;
        }
        mouse_data[0] = mask_mouse;
        ++mouse_cycle;
    } else if (mouse_cycle == 1) {
        mouse_data[1] = mask_mouse;
        ++mouse_cycle;
    } else {
        mouse_data[2] = mask_mouse;
        mouse_cycle = 0;

        int32_t dx = (int8_t)mouse_data[1];
        int32_t dy = (int8_t)mouse_data[2];

        mouse_x += dx;
        mouse_y -= dy;

        if (mouse_x < 0) mouse_x = 0;
        if (mouse_y < 0) mouse_y = 0;
        if (mouse_x > MOUSE_SCREEN_WIDTH - 1) mouse_x = MOUSE_SCREEN_WIDTH - 1;
        if (mouse_y > MOUSE_SCREEN_HEIGHT - 1) mouse_y = MOUSE_SCREEN_HEIGHT - 1;

        uint32_t temp_pos = (uint32_t)(((mouse_y * SCREEN_ROWS) / MOUSE_SCREEN_HEIGHT) * SCREEN_COLS
                                       + (mouse_x / MOUSE_CHAR_WIDTH));

        if (temp_pos >= SAFE_POSITION && temp_pos < SCREEN_SIZE) {
            if (temp_pos != cursor_pos) {
                mouse_pos = temp_pos;
                update_cursor((uint16_t)mouse_pos);
            }
        }

        if (mouse_data[0] & MOUSE_BTN_LEFT) {
            if (mouse_pos >= SAFE_POSITION && mouse_pos < SCREEN_SIZE) {
                cursor_pos = mouse_pos;
            }
        }
    }
}