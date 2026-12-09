#include "mouse.h"
#include "io.h"
#include "vga.h"

#include <stdint.h>

#define VGA_MEMORY      0xB8000
#define SCREEN_COLS     80
#define SCREEN_ROWS     25
#define SCREEN_SIZE     (SCREEN_ROWS * SCREEN_COLS)
#define SAFE_ROWS       6
#define SAFE_POSITION   (SAFE_ROWS * SCREEN_COLS)

static uint8_t mouse_cycle = 0;
static uint8_t mouse_data[3];

static int32_t mouse_x = 320;
static int32_t mouse_y = 240;

void init_mouse(void){
    uint8_t mask_master = sharingan_inb(0x21);
    mask_master = mask_master & ~(1 << 2);
    geass_outb(0x21, mask_master);

    uint8_t mask_slave = sharingan_inb(0xA1);
    mask_slave = mask_slave & ~(1 << 4);
    geass_outb(0xA1, mask_slave);

    
    geass_outb(0x64, 0xA8);
    geass_outb(0x64, 0xD4);
    geass_outb(0x60, 0xF4);

    uint8_t answer = sharingan_inb(0x60);
}

void mouse_handler(void){
    uint8_t mask_mouse = sharingan_inb(0x60);

    if(mouse_cycle == 0){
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

        if(mouse_x > 639) mouse_x = 639;
        if(mouse_y > 479) mouse_y = 479;

        if(mouse_data[0] & 0x01){
            uint32_t temp_pos = mouse_y * 5 + (mouse_x / 8);

            if(temp_pos >= SAFE_POSITION){
                cursor_pos = temp_pos;
                update_cursor(cursor_pos);        
            }
        }
    }
}