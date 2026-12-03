// FUN_020b47c8 - readable. matched: src/arm9/FUN_020b47c8.c
/* Replace the active pickup/warp beacon effect at pos, record owner/type/key globally, and reposition its marker. */
#include "psz_game_v8.h"

void PickupBeacon_Spawn(int owner_id, int beacon_type, VecFx32 *pos, void *stage_key)
{
    G8FullEffectDesc fx_desc;
    int local_key, session_mode;
    VecFx32 anchor_pos;
    if (g_G8PickupTableHeader.beacon_fx)
        G8BeaconFx_Release(g_G8PickupTableHeader.beacon_fx);
    G8EffectInitBuf_Reset(&fx_desc);
    fx_desc.owner_id = owner_id;
    fx_desc.effect_kind = 10;
    fx_desc.pos = *pos;
    anchor_pos = *pos;
    G8StageKey_FromSession(&local_key, g_G8ActiveSessionPtr->key_seed);
    session_mode = -1;
    {
        int session_desc[5];
        G8Session_InitDesc(session_desc, g_G8ActiveSessionPtr);
        if (G8Session_IsBlocked(session_desc, &session_mode)) {
            if (session_mode == 1) {
                VecFx32 zero_pos;
                zero_pos.x = 0;
                zero_pos.y = 0;
                zero_pos.z = 0;
                anchor_pos = zero_pos;
                fx_desc.pos = zero_pos;
                g_G8PickupTableHeader.beacon_fx = G8_AS_BEACON_FX(G8Effect_SpawnFromInitBuf(&fx_desc, 0, 0));
            }
        } else if (G8StageKey_Equals(stage_key, &local_key))
            g_G8PickupTableHeader.beacon_fx = G8_AS_BEACON_FX(G8Effect_SpawnFromInitBuf(&fx_desc, 0, 0));
    }
    if (g_G8PickupTableHeader.beacon_fx) {
        g_G8PickupTableHeader.beacon_fx->param_b0 = 10;
        g_G8PickupTableHeader.beacon_fx->param_b4 = 10;
    }
    g_G8BeaconPos = *pos;
    g_G8PickupTableHeader.beacon_owner = owner_id;
    g_G8PickupTableHeader.beacon_type = beacon_type;
    G8StageKey_Copy(g_G8BeaconStageKey, stage_key);
    if (g_G8PickupTableHeader.beacon_marker) {
        VecFx32 marker_pos;
        marker_pos.x = anchor_pos.x;
        marker_pos.y = FX32_ONE;
        marker_pos.z = anchor_pos.z;
        G8LockOnMarker_SetPos(g_G8PickupTableHeader.beacon_marker, &marker_pos);
    }
}
