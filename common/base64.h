#ifndef BASE64_H
#define BASE64_H

#include <stddef.h>
#include <stdint.h>

void hex2b64(uint8_t *data, size_t len, char *out);

#endif
