#ifndef HEX_H
#define HEX_H

#include <stddef.h>
#include <stdint.h>

size_t hex2bytes(const char *input, uint8_t *output);
size_t bytes2hex(const uint8_t *input, size_t len_input, char *output);

#endif
