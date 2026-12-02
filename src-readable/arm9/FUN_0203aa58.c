// FUN_0203aa58 - readable. matched: src/arm9/FUN_0203aa58.c
/* Play a 3D spatialized voice clip for a player actor based on action kind and voice record type. */
#include <psz_stage_v5.h>

void PlayerActor_PlayVoiceSfxV5(PlayerActorV5 *actor, s32 voice_kind, PlayerVoiceRecV5 *voice_rec)
{
    s32 voice_type = voice_rec->voice_type;

    if (voice_type >= 0 && voice_type < PLAYER_V5_VOICE_TYPE_COUNT
        && voice_kind >= 0 && voice_kind < PLAYER_V5_VOICE_KIND_COUNT) {
        VecFx32 world_pos;
        s16 pan_vol[2];
        s32 sfx_id;

        vec3_copy(&world_pos, &actor->pos);
        Audio3D_CalcPanVolV5(pan_vol, Audio3D_GetInstanceV5(), &world_pos, 0);
        voice_type = voice_rec->voice_type;
        sfx_id = g_PlayerVoiceIdTableV5[voice_kind][voice_type];
        if (sfx_id >= 0) {
            if (voice_type == 2 && voice_rec->sub_a == 0 && voice_rec->sub_b == 1)
                Audio3D_PlayVoiceV5(1, PLAYER_V5_VOICE_SPECIAL_ID, pan_vol[0], pan_vol[1], STAGE_V5_HANDLE_NONE);
            else
                Audio3D_PlayVoiceV5(1, sfx_id, pan_vol[0], pan_vol[1], STAGE_V5_HANDLE_NONE);
        }
    }
}
