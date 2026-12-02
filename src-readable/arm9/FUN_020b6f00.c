// FUN_020b6f00 - readable. matched: src/arm9/FUN_020b6f00.c
/* Map a technique ID (19..28) to its technique group index (0..3), or -1 if unmapped. */
#include <psz_engine_v2.h>

s32 TechKind_GetGroupIndex(void *ctx, s32 tech_kind)
{
    switch (tech_kind) {
    case 21:
        return 0;
    case 19:
    case 22:
    case 23:
    case 27:
    case 28:
        return 1;
    case 20:
    case 24:
    case 25:
        return 2;
    case 26:
        return 3;
    default:
        return TECH_GROUP_NONE;
    }
}
