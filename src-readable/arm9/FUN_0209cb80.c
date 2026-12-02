// FUN_0209cb80 - readable. matched: src/arm9/FUN_0209cb80.c
/* Format an integer in [1..99] into a NUL-terminated ASCII decimal string. */
#include <psz_world_fx.h>

void HudNumber_FormatTwoDigit(char *out_buf, s32 num_val)
{
    s32 write_pos = 0;

    if (num_val > 0 && num_val <= HUD_DECIMAL_MAX) {
        if (num_val >= HUD_DECIMAL_TEN) {
            out_buf[write_pos] = HUD_ASCII_ZERO + num_val / HUD_DECIMAL_TEN;
            write_pos++;
        }
        out_buf[write_pos] = HUD_ASCII_ZERO + num_val % HUD_DECIMAL_TEN;
        write_pos++;
    }
    out_buf[write_pos] = 0;
}
