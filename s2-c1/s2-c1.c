#include <stdio.h>
#include <pkcs7.h>
#include <string.h>

int main(){
    unsigned char message[30] = "YELLOW SUBMARINE";
    size_t len_message = strlen("YELLOW SUBMARINE");
    len_message = pkcs7_pad(message, len_message, 20); 
    size_t i;
    for(i = 0; i < len_message; i++){
        printf("%x ",message[i]);
    }
    return 0;
}