#include "shell.h"
#include "../../drivers/video/vga.h"
#include "../../lib/lib.h"

#include <stdint.h>

static char buffer[256];
static char key_shell[7] = "kshell";
static uint8_t res_cmp;

uint32_t shell_active = 0;
uint32_t count_in_shell = 0;

void init_shell(void){

    if(!shell_active) {
        for(uint32_t count_scroll = 0; count_scroll < 18; ++count_scroll) vga_scroll();

        cursor_pos = SAFE_POSITION;

        vga_print_at("KeyShell> ", (cursor_pos / 80), (cursor_pos % 80), default_attr);
        cursor_pos = SAFE_POSITION + 10;
        update_cursor(cursor_pos);
    }

    if(shell_active) {
        vga_print_at("KeyShell> ", (cursor_pos / 80), (cursor_pos % 80), default_attr);

        cursor_pos = (cursor_pos / 80) * 80 + 10;
        update_cursor(cursor_pos);
    }
}

void shell_disp(uint8_t c){
    if(!shell_active){
        if(c == 'k') {
            count_in_shell = 0;
            gojo_memset(buffer, 0, 256);

            if(count_in_shell < 255){
                buffer[count_in_shell] = 'k';
                ++count_in_shell;
        }
        return;
    }

        if(count_in_shell < 255){
            buffer[count_in_shell] = c;
            ++count_in_shell;
        }
    
        if(count_in_shell == 6){
            buffer[6] = '\0';
            res_cmp = strcmp_d4c(buffer, key_shell);

            if(!res_cmp) {
                init_shell();
                shell_active = 1;
            }
            else count_in_shell = 0;
        }
    }

}