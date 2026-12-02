// FUN_020a3888 - readable. matched: src/arm9/FUN_020a3888.c
/* Allocate and construct a stage relay switch object from its spawn descriptor. */
#include <psz_ui_v2.h>

void *StageRelaySwitch_Create(void *spawn_desc)
{
    void *relay_sw = psz_new(STAGE_RELAY_SWITCH_BYTES);

    if (relay_sw)
        relay_sw = StageRelaySwitch_Ctor(relay_sw, spawn_desc);
    return relay_sw;
}
