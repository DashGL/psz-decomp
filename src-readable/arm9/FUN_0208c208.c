// FUN_0208c208 - readable. matched: src/arm9/FUN_0208c208.c
/* Activate a stage switch once, broadcast its network event packet, spawn effect 0x34 above it, and play SFX 0x16. */
#include "psz_game_v8.h"

void StageSwitch_Activate(G8StageSwitchObj *sw)
{
    G8StageNetId4 net_id;
    u8 pkt[12];
    VecFx32 fx_pos;
    if (sw->activated)
        return;
    {
        G8FullEffectDesc fx_desc;
        int sw_val = sw->switch_val;
        int idx;
        G8StageObj_GetNetId(&net_id, sw);
        pkt[0] = 1;
        pkt[1] = 0;
        pkt[2] = 0;
        pkt[3] = 0;
        pkt[4] = net_id.a;
        pkt[5] = net_id.b;
        pkt[6] = net_id.c;
        pkt[7] = net_id.d;
        pkt[8] = 0;
        pkt[9] = sw_val;
        pkt[10] = 0;
        pkt[11] = 0;
        pkt[2] = 5;
        pkt[3] = 4;
        pkt[0] = 3;
        G8NetPacket_Send(pkt);
        G8StageObj_GetPos(&fx_pos, sw);
        fx_pos.y += 0x0ccd;
        fx_desc.res_id_0 = G8_FX_ID_NONE;
        fx_desc.res_id_1 = G8_FX_ID_NONE;
        for (idx = 0; idx < 5; idx++)
            fx_desc.sub_ids[idx] = G8_FX_ID_NONE;
        fx_desc.param_10 = -1;
        fx_desc.param_14 = -1;
        fx_desc.play_rate = FX32_ONE;
        fx_desc.flags = 0;
        vec3_set(&fx_desc.pos, 0, 0, 0);
        vec3_set(&fx_desc.scale, FX32_ONE, FX32_ONE, FX32_ONE);
        fx_desc.rot_x = 0;
        fx_desc.rot_y = 0;
        fx_desc.rot_z = 0;
        fx_desc.rot_w = 0;
        fx_desc.field_40 = -1;
        fx_desc.field_44 = -1;
        fx_desc.field_48 = -1;
        fx_desc.field_4c = -1;
        fx_desc.field_50 = 0;
        fx_desc.flags |= G8_FX_FLAG_ENABLE;
        fx_desc.effect_kind = G8_FX_DEFAULT_KIND;
        fx_desc.owner_id = -1;
        fx_desc.field_5c = 0;
        fx_desc.field_60 = 0;
        fx_desc.effect_kind = 0x34;
        fx_desc.pos = fx_pos;
        G8Effect_SpawnFromInitBuf(&fx_desc, 0, 0);
        G8Sound_PlayPosSfx(1, 0x16, &fx_pos);
        sw->activated = 1;
    }
}
