# s1-c7 / AES-128 调试向量

来源：`Cryptopals/[07]_AES_in_ECB_mode/src/aes_128_known_vectors.h`（NIST FIPS 197 官方测试向量）。
用法：每写一个函数，就把它的输出和下面对应向量 `memcmp`，先过单步、最后过端到端。

## 状态排布（写代码前提）

- 用**一维 `unsigned char state[16]`**，列优先：`state[col*4 + row]`。
- 即 `state[0..3]` 是第 0 列、`state[4..7]` 是第 1 列……`state[12..15]` 是第 3 列。
- 明文/密文块直接 `memcpy` 进 state，结果 `memcpy` 出来，零搬运。

## 端到端（最终自检"总闸"）

key = `00 01 02 03 04 05 06 07 08 09 0a 0b 0c 0d 0e 0f`

plaintext = `00 11 22 33 44 55 66 77 88 99 aa bb cc dd ee ff`

ciphertext = `69 c4 e0 d8 6a 7b 04 30 d8 cd b7 80 70 b4 c5 5a`

- 加密：明文 + key → 应得密文
- 解密：密文 + key → 应得明文（两个方向都要过）

## key_expansion

输入 key = `00 01 02 ... 0f`，扩展出 11 组子密钥（共 176 字节 = 44 个 32 位字）。
下方是**正向** r0..r10（r0 为原 key）。注意：参考的 `aes_128_key_schedule_test` 数组是**逆序** `[r10, r9, …, r1, r0]`，不要照抄那个顺序。

```
r0  = 00 01 02 03 04 05 06 07 08 09 0a 0b 0c 0d 0e 0f
r1  = d6 aa 74 fd d2 af 72 fa da a6 78 f1 d6 ab 76 fe
r2  = b6 92 cf 0b 64 3d bd f1 be 9b c5 00 68 30 b3 fe
r3  = b6 ff 74 4e d2 c2 c9 bf 6c 59 0c bf 04 69 bf 41
r4  = 47 f7 f7 bc 95 35 3e 03 f9 6c 32 bc fd 05 8d fd
r5  = 3c aa a3 e8 a9 9f 9d eb 50 f3 af 57 ad f6 22 aa
r6  = 5e 39 0f 7d f7 a6 92 96 a7 55 3d c1 0a a3 1f 6b
r7  = 14 f9 70 1a e3 5f e2 8c 44 0a df 4d 4e a9 c0 26
r8  = 47 43 87 35 a4 1c 65 b9 e0 16 ba f4 ae bf 7a d2
r9  = 54 99 32 d1 f0 85 57 68 10 93 ed 9c be 2c 97 4e
r10 = 13 11 1d 7f e3 94 4a 17 f3 07 a7 8b 4d 2b 30 c5
```

来源：参考 `aes_128_encrypt_test_states` 里各轮 `round[r].k_sch`（r0..r10）。

## add_round_key

state（输入）`XOR` round_key = 输出：
- state = `7a d5 fd a7 89 ef 4e 27 2b ca 10 0b 3d 9f f5 9f`
- key   = `13 11 1d 7f e3 94 4a 17 f3 07 a7 8b 4d 2b 30 c5`
- out   = `69 c4 e0 d8 6a 7b 04 30 d8 cd b7 80 70 b4 c5 5a`（正好是上面的密文）

## sub_bytes（1 组即可，全 10 组见参考）

输入 `00 10 20 30 40 50 60 70 80 90 a0 b0 c0 d0 e0 f0`
输出 `63 ca b7 04 09 53 d0 51 cd 60 e0 e7 ba 70 e1 8c`

## inv_sub_bytes（1 组）

输入 `7a 9f 10 27 89 d5 f5 0b 2b ef fd 9f 3d ca 4e a7`

输出 `bd 6e 7c 3d f2 b5 77 9e 0b 61 21 6e 8b 10 b6 89`

## shift_rows（1 组）

输入 `63 ca b7 04 | 09 53 d0 51 | cd 60 e0 e7 | ba 70 e1 8c`

输出 `63 53 e0 8c | 09 60 e1 04 | cd 70 b7 51 | ba ca d0 e7`

## inv_shift_rows（1 组）

输入 `7a d5 fd a7 | 89 ef 4e 27 | 2b ca 10 0b | 3d 9f f5 9f`

输出 `7a 9f 10 27 | 89 d5 f5 0b | 2b ef fd 9f | 3d ca 4e a7`

## mix_columns（1 组）

输入 `63 53 e0 8c | 09 60 e1 04 | cd 70 b7 51 | ba ca d0 e7`

输出 `5f 72 64 15 | 57 f5 bc 92 | f7 be 3b 29 | 1d b9 f9 1a`

## inv_mix_columns（1 组）

输入 `bd 6e 7c 3d | f2 b5 77 9e | 0b 61 21 6e | 8b 10 b6 89`

输出 `47 73 b9 1f | f7 2f 35 43 | 61 cb 01 8e | a1 e6 cf 2c`
