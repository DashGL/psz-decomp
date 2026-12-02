// FUN_020c29a4 - readable. matched: src/arm9/FUN_020c29a4.c
/* Zero the primary and trailing header words of a SpriteResHeader and return it. */
#include <psz_engine_ext.h>

SpriteResHeader *SpriteRes_ZeroHeader(SpriteResHeader *res)
{
    res->vram_buf = 0;
    res->state_a = 0;
    res->state_b = 0;
    res->state_c = 0;
    res->state_d = 0;
    res->state_e = 0;
    res->extra_a = 0;
    res->extra_b = 0;
    res->extra_c = 0;
    return res;
}
