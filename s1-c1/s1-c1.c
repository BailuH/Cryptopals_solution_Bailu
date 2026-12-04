#include<stdio.h>
#include<stdint.h>

static const char b64_table[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
//  |_______0–25:A~Z_______|  |_______26–51:a~z________||52–61:0~9||6263

/*还有从文件/网络读取的特殊情况，分块读取，
具体的方法此处埋下伏笔，以后有空钻研*/

// 代码复用
void hex2b64(uint8_t* data, size_t len, char* out){
    size_t i = 0, o = 0;

    /* 用一个32位的无符号整数来存储每次读取的三个字节数据
    （每次只读24位，但是没有24位的存储类型，所以用32位，高位补0）*/
    while(i+3 <= len){
        uint32_t v = ((uint32_t)data[i] << 16) |
                     ((uint32_t)data[i+1] << 8) |
                     ((uint32_t)data[i+2]);

        out[o++] = b64_table[v >> 18 & 0x3f]; // 利用0x3f掩码取v移位结果的后六位，后文同理
        out[o++] = b64_table[v >> 12 & 0x3f];
        out[o++] = b64_table[v >> 6 & 0x3f];
        out[o++] = b64_table[v & 0x3f];
        
        i = i + 3;
    }
    // 跳出循环意味着剩余字节数小于等于3，只需要处理1和2的情形即可

    size_t remains = len - i;

    if(remains == 2){
        // 存储18位数据（16位原始数据加两位填充0），再填充一位 =
        uint32_t v = ((uint32_t)data[i] << 10) |
                     ((uint32_t)data[i+1] << 2) |
                     ((uint32_t) 0x00);
        out[o++] = b64_table[v >> 12 & 0x3f];
        out[o++] = b64_table[v >> 6 & 0x3f];
        out[o++] = b64_table[v & 0x3f];
        out[o++] = '=';   
    }
    else if(remains == 1){
        // 存储12位数据（8位原始数据加四位填充0），再填充两个 =
        uint32_t v = ((uint32_t)data[i] << 4) |
                     ((uint32_t) 0x00);
        out[o++] = b64_table[v >> 6 & 0x3f];
        out[o++] = b64_table[v & 0x3f];
        out[o++] = '='; 
        out[o++] = '='; 
    }
}

int main(){
    uint8_t data[] = { 0x49, 0x27, 0x6d, 0x20, 0x6b, 0x69,0x6c,0x6c,0x69,0x6e,0x67,0x20,0x79,0x6f,0x75,0x72,0x20,0x62,0x72,0x61,0x69,0x6e,0x20,0x6c,0x69,0x6b,0x65,0x20,0x61,0x20,0x70,0x6f,0x69,0x73,0x6f,0x6e,0x6f,0x75,0x73,0x20,0x6d,0x75,0x73,0x68,0x72,0x6f,0x6f,0x6d };
    size_t len = sizeof(data) / sizeof(data[0]);  // 在 main 里 sizeof 才有效
    printf("原始数据的字节长为：%zu\n",len);
    char out[256];
    hex2b64(data, len, out);
    printf("%s\n",out);
    return 0;
}