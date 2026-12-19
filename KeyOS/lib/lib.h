#ifndef LIB_H
#define LIB_H

#include <stdint.h>

void bankai_itoa(uint32_t val, char *buf);
uint32_t rasengan_atoi(const char *str);
uint32_t strcmp_d4c(const char *str1, const char *str2);
void gojo_memset(void *dst, uint8_t val, uint32_t count);

#endif