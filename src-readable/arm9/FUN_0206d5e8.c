// FUN_0206d5e8 - readable. matched: src/arm9/FUN_0206d5e8.c
/* Return 1 when an AreaKey matches lobby demo preset 0 or 4. */
#include <psz_field_ai.h>

int AreaKey_IsLobbyDemo(const AreaKey *key)
{
    s32 preset_id = AREA_FIELD_INVALID;

    if (AreaKey_GetDemoCutscene(key, &preset_id)) {
        if (preset_id == AREA_DEMO_LOBBY_A || preset_id == AREA_DEMO_LOBBY_B)
            return 1;
    }
    return 0;
}
