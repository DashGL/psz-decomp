// FUN_0206d47c - readable. matched: src/arm9/FUN_0206d47c.c
/* Lazily initialize the special-room AreaKey (8, 11, 4, 0, 1) and test equality. */
#include <psz_field_ai.h>

extern AreaKey g_SpecialRoomKey;
extern u32 g_SpecialRoomKeyInit;

int AreaKey_IsSpecialRoom(const AreaKey *key)
{
    if (!(g_SpecialRoomKeyInit & AREA_KEY_INIT_BIT)) {
        AreaKey_Construct(&g_SpecialRoomKey, AREA_SPECIAL_STAGE, AREA_SPECIAL_BLOCK,
                          AREA_SPECIAL_VARIANT, AREA_SPECIAL_SUB, AREA_SPECIAL_ROOM);
        g_SpecialRoomKeyInit |= AREA_KEY_INIT_BIT;
    }
    return AreaKey_Equals(key, &g_SpecialRoomKey);
}
