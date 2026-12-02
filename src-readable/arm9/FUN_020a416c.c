// FUN_020a416c - readable. matched: src/arm9/FUN_020a416c.c
/* Play the gate switch stage sound effect at the switch's current world position. */
#include <psz_ui_v2.h>

void StageGateSwitch_PlaySfx(StageGateSwitch *gate_sw)
{
    StageVec3U32 sfx_pos = gate_sw->position;

    StageSfx_PlayAtPos(STAGE_GATE_SFX_GROUP, STAGE_GATE_SFX_ID, &sfx_pos);
}
