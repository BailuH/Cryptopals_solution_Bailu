#include "hex.h"
#include <stdio.h>
#include <string.h>

# define POEM "Burning 'em, if you ain't quick and nimble\nI go crazy when I hear a cymbal"
# define KEY "ICE"
int main(){
    unsigned char poem[100],cipher[100];
    memcpy(poem,POEM,strlen(POEM)+1);
    unsigned char key[] = KEY;
    int i = 0;
    unsigned char *p = poem, *c = cipher;
    while(*(p) != '\0'){
        *(c) = *p ^ key[i];
        i = (i + 1) % 3;
        p++;
        c++;
    }
    *c = '\0';

    char cipher_hex[200];
    size_t len_hex = bytes2hex(cipher, strlen(POEM), cipher_hex); 
    cipher_hex[len_hex] = '\0';
    printf("%s",cipher_hex);
    return 0;
}