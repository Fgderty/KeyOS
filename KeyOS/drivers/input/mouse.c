#include "mouse.h"
#include "../../arch/x86/io.h"
#include "../../drivers/video/vga.h"
#include "../../arch/x86/pic.h"

#include <stdint.h>

static uint8_t mouse_cycle = 0;
static uint8_t mouse_data[3];

static int32_t mouse_x = MOUSE_SCREEN_WIDTH >> 1;
static int32_t mouse_y = MOUSE_SCREEN_HEIGHT >> 1;
static int32_t mouse_pos;

static int32_t prev_mouse_pos = -1;
static uint16_t saved_cell = 0; 

void init_mouse(void){
    ps2_wait_write();
    geass_outb(PS2_COMMAND_PORT, PS2_CMD_ENABLE_MOUSE);
    ps2_wait_write();
    geass_outb(PS2_COMMAND_PORT, PS2_CMD_READ_CFG);
    ps2_wait_read();

    uint8_t status = sharingan_inb(PS2_DATA_PORT);
    status |= PS2_CFG_IRQ12;
    status |= PS2_CFG_IRQ1;
    status |= PS2_CFG_TRANSLATION;
    status &= ~(PS2_CFG_MOUSE_CLK_DIS);
    status &= ~(PS2_CFG_KBD_CLK_DIS);

    ps2_wait_write();
    geass_outb(PS2_COMMAND_PORT, PS2_CMD_WRITE_CFG);
    ps2_wait_write();
    geass_outb(PS2_DATA_PORT, status);
    ps2_wait_write();
    geass_outb(PS2_COMMAND_PORT, PS2_CMD_WRITE_MOUSE);
    ps2_wait_write();
    geass_outb(PS2_DATA_PORT, MOUSE_CMD_ENABLE);
    ps2_wait_read();
    uint8_t temp = sharingan_inb(PS2_DATA_PORT);


    uint8_t mask_master = sharingan_inb(PIC_MASTER_DATA);
    mask_master = mask_master & ~(1 << IRQ_CASCADE);
    geass_outb(PIC_MASTER_DATA, mask_master);

    uint8_t mask_slave = sharingan_inb(PIC_SLAVE_DATA);
    mask_slave = mask_slave & ~(1 << IRQ_MOUSE_SLAVE);
    geass_outb(PIC_SLAVE_DATA, mask_slave);
}

void mouse_handler(void){
    uint8_t mask_mouse = sharingan_inb(PS2_DATA_PORT);

    if(mouse_cycle == 0){
        if((mask_mouse & MOUSE_SYNC_BIT) == 0) return;
        mouse_data[0] = mask_mouse;
        ++mouse_cycle;
    }

    else if(mouse_cycle == 1){
        mouse_data[1] = mask_mouse;
        ++mouse_cycle;
    }

    else if(mouse_cycle == 2){
        mouse_data[2] = mask_mouse;
        mouse_cycle = 0;

        int32_t dx = (int8_t)mouse_data[1];
        int32_t dy = (int8_t)mouse_data[2];

        mouse_x += dx;
        mouse_y -= dy;

        if(mouse_x < 0) mouse_x = 0;
        if(mouse_y < 0) mouse_y = 0;

        if(mouse_x > MOUSE_SCREEN_WIDTH - 1) mouse_x = MOUSE_SCREEN_WIDTH - 1;
        if(mouse_y > MOUSE_SCREEN_HEIGHT - 1) mouse_y = MOUSE_SCREEN_HEIGHT - 1;

        uint32_t temp_pos = ((mouse_y * SCREEN_ROWS) / MOUSE_SCREEN_HEIGHT) * SCREEN_COLS + (mouse_x / MOUSE_CHAR_WIDTH);
        if(temp_pos >= SAFE_POSITION){
            if(temp_pos != cursor_pos) {
                mouse_pos = temp_pos;
                update_cursor(mouse_pos);
            }        
        }

        if(mouse_data[0] & MOUSE_BTN_LEFT){ 
            if(mouse_pos >= SAFE_POSITION) cursor_pos = mouse_pos;
        }
    }
}