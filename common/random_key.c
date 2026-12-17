#include <sys/random.h>
#include <errno.h>
#include <stdio.h>

int generate_aes_key(unsigned char *key, size_t key_size) {
    ssize_t ret;
    size_t total_got = 0;

    while (total_got < key_size) {
        // 使用默认的 urandom 源，flags 设为 0。
        // 对于密钥生成，阻塞等待熵池初始化是完全可以接受的。
        ret = getrandom(key + total_got, key_size - total_got, 0);

        if (ret == -1) {
            // 处理可恢复的中断
            if (errno == EINTR) {
                continue;
            }
            // 其他错误，如 EINVAL, ENOSYS 等，直接失败
            perror("getrandom failed");
            return -1;
        }

        // 理论上对于 <=256 字节的请求，ret 应等于请求的字节数。
        // 但为谨慎起见，仍累加并循环，以防万一。
        total_got += (size_t)ret;
    }

    // 可选：验证返回值是否与请求完全一致（在上面的循环逻辑下应总是成立）
    if (total_got != key_size) {
        fprintf(stderr, "Warning: Expected %zu bytes, got %zu\n", key_size, total_got);
        return -1;
    }

    return 0; // 成功
}
