// FUN_020c2174 - readable. matched: src/arm9/FUN_020c2174.c
/* Load a 32-byte aligned resource file and parse it with handler A, freeing on failure. */
#include "psz_upper_v2.h"

void *UpperRes_LoadAndParseA(void *mgr, void *target, const char *path)
{
    void *loaded_buf;
    u32 loaded_size = 0;
    loaded_buf = Upper2_LoadFileAligned(path, &loaded_size, UPPER_FILE_ALIGN_NEG);
    if (loaded_buf) {
        if (Upper2_ParseResourceA(loaded_buf, target))
            return loaded_buf;
        if (loaded_buf)
            psz_delete_array(loaded_buf);
    }
    return 0;
}
