// FUN_0203b6c4 - readable. matched: src/arm9/FUN_0203b6c4.c
/* Query the active AreaManager descriptor and return whether the player is in a city. */
#include <psz_player.h>

extern void *g_AreaManager;

int PlayerActor_IsInCityArea(PlayerActor *actor)
{
    u32 area_desc[5];

    AreaState_GetCurrent(area_desc, g_AreaManager);
    return AreaState_IsCity(area_desc, 0);
}
