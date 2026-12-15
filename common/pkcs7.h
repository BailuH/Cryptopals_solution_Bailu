#ifndef PKCS7_H
#define PKCS7_H
#include <stddef.h>

size_t pkcs7_pad(unsigned char *message, size_t len_message, size_t len_block);
size_t pkcs7_unpad(const unsigned char *message, unsigned int input_len, size_t len_block);

#endif