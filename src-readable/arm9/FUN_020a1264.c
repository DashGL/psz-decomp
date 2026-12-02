// FUN_020a1264 - readable. matched: src/arm9/FUN_020a1264.c
/* Zero-initialize a 0x530-byte play-record buffer and return its address. */
#include <psz_hud_sys.h>

void *PlayRecord_Clear(void *record_buf)
{
    Hud_ZeroMemoryFast(record_buf, PLAY_RECORD_STRUCT_SIZE);
    return record_buf;
}
