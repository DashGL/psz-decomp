// FUN_0200145c - readable. matched: src/arm9/FUN_0200145c.c
/* Convert a NUL-terminated 16-bit wide string to a bounded multibyte string (wcstombs). */
#include <psz_sdk_arm_v3.h>

u32 MSL_WideStrToMultiByte(u8 *dst, u16 *src, u32 max_len)
{
    u8 encoded[4];
    u32 written = 0;

    if (!dst || !src)
        return 0;
    do {
        u16 wc = *src;
        s32 enc_len;
        if (!wc) {
            dst[written] = 0;
            break;
        }
        src++;
        enc_len = MSL_WideCharToMultiByte(encoded, wc);
        if (written + enc_len > max_len)
            break;
        crt_strncpy(SDK_V3_CHAR_PTR(dst + written), SDK_V3_CCHAR_PTR(encoded), SDK_V3_U32(enc_len));
        written += enc_len;
    } while (written <= max_len);
    return written;
}
