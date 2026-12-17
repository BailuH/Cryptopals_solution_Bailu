#ifndef BASE64_H
#define BASE64_H

#include <stddef.h>
#include <stdint.h>

size_t bytes2b64(uint8_t *data, size_t len, char *out);
size_t b642bytes(char *in, uint8_t *out);

#endif
