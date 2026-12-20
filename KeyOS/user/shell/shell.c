#include "shell.h"
#include "../../drivers/video/vga.h"
#include "../../lib/lib.h"
#include "../../drivers/input/keyboard.h"
#include "../../arch/x86/io.h"
#include "../../arch/x86/pic.h"

#include <stdint.h>

static char buffer[256] __attribute__((aligned (32)));
static char key_shell[9] = "KeyShell";
static uint8_t res_cmp;

static volatile uint32_t shell_active = 0;
static uint32_t count_in_shell = 0;

volatile uint8_t panic_mode = 0;

const struct input_ops shell_ops = {
    .on_char = shell_on_char,
    .on_enter = shell_on_enter,
    .on_backspace = shell_on_backspace,
    .on_extended = shell_on_extended
};

void init_shell(void){

    if(!shell_active) {
        volatile uint8_t *vga = (volatile uint8_t *)(VGA_MEMORY + SAFE_POSITION * 2);
        gojo_memset((void*)vga, 0, (SCREEN_SIZE - SAFE_POSITION) * 2);

        cursor_pos = SAFE_POSITION;
    }

    vga_print_at("KeyShell> ", (cursor_pos / 80), (cursor_pos % 80), default_attr);

    cursor_pos = (cursor_pos / 80) * 80 + 10;
    update_cursor(cursor_pos);
}

static void shell_excute(void){
    if(panic_mode){
        if(!strcmp_d4c(buffer, "reboot")){
            geass_outb(KBD_CMD_PORT, KBD_CMD_RESET);
        }
        
        return;
    }
    if(!strcmp_d4c(buffer, "clear")){
        gojo_memset((void*)(VGA_MEMORY + SAFE_POSITION * 2), 0, (SCREEN_SIZE - SAFE_POSITION) * 2);
        cursor_pos = SAFE_POSITION;
        update_cursor(cursor_pos);
        return;
    }

    if(!strcmp_d4c(buffer, "exit")){
        gojo_memset((void*)(VGA_MEMORY + SAFE_POSITION * 2), 0, (SCREEN_SIZE - SAFE_POSITION) * 2);
        cursor_pos = SAFE_POSITION;
        update_cursor(cursor_pos);
        shell_active = 0;
        return;
    }

    if(!strcmp_d4c(buffer, "reboot")){
        geass_outb(KBD_CMD_PORT, KBD_CMD_RESET);
        return;
    }

    if(!strcmp_d4c(buffer, "panic")){
        gojo_memset(buffer, 0, 256);
        count_in_shell = 0;

        sharingan_inb(KBD_CMD_PORT);   
        geass_outb(PIC_MASTER_COMMAND, PIC_EOI);

        volatile uint32_t zero = 0;
        volatile uint32_t one = 1; 
        one = one / zero;

        (void)one;
        return;
    }
}
void shell_on_char(uint8_t c){
    if(!shell_active){
        if(c == 'K') {
            count_in_shell = 0;
            gojo_memset(buffer, 0, 256);

            if(count_in_shell < 255){
                buffer[count_in_shell] = 'K';
                ++count_in_shell;
        }
        return;
    }

        if(count_in_shell < 255){
            buffer[count_in_shell] = c;
            ++count_in_shell;
        }
    
        if(count_in_shell == 8){
            buffer[8] = '\0';
            res_cmp = strcmp_d4c(buffer, key_shell);

            if(!res_cmp) {
                init_shell();
                shell_active = 1;
                gojo_memset(buffer, 0, 255);
            }
            count_in_shell = 0;
        }
    }

    else if(count_in_shell < 255){
        buffer[count_in_shell] = c;
        ++count_in_shell;
    }
}

void shell_on_enter(void){
    if(!shell_active) return;

    if(count_in_shell > 0){
        buffer[count_in_shell] = '\0';
        shell_excute();
        gojo_memset(buffer, 0, 256);
        count_in_shell = 0;
    }

    if(shell_active){
        init_shell();
    }
}

uint8_t shell_on_backspace(void){
    if(!shell_active) return 1;

    if(count_in_shell > 0){
        --count_in_shell;
        buffer[count_in_shell] = 0;
        return 1;
    }

    return 0;
}

uint8_t shell_on_extended(uint8_t scancode){
    (void) scancode;
    return !shell_active;
}