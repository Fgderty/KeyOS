#ifndef MOUSE_H
#define MOUSE_H

#define MOUSE_CMD_ENABLE        0xF4
#define MOUSE_ACK               0xFA
#define MOUSE_SYNC_BIT          (1 << 3)
#define MOUSE_BTN_LEFT          (1 << 0)
#define MOUSE_SCREEN_WIDTH      640
#define MOUSE_SCREEN_HEIGHT     480
#define MOUSE_CHAR_WIDTH        8

void init_mouse(void);
void mouse_handler(void);

#endif