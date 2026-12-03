// FUN_020492fc - readable. matched: src/arm9/FUN_020492fc.c
/* Trigger weapon photon release burst: clear active element auras, scale down primary/offhand hosts, and spawn burst 0x37. */
#include "psz_game_v9.h"

void WeaponAura_TriggerBurst(G9WeaponBurstHost *host)
{
    G9EffectSpawnDesc primary_desc, offhand_desc;
    VecFx32 end_scale_a, end_scale_b;
    G9WeaponBurstHost *paired;
    host->active_flag = 0;
    host->closing_flag = 1;
    paired = host->paired_offhand;
    if (paired) {
        paired->active_flag = 0;
        paired->closing_flag = 1;
    }
    if (host->offhand_aura)
        G9_SAFE_DELETE_FX(host->offhand_aura);
    if (host->primary_aura)
        G9_SAFE_DELETE_FX(host->primary_aura);
    if (host->burst_done)
        return;
    end_scale_a.x = G9_BURST_END_SCALE;
    end_scale_a.y = G9_BURST_END_SCALE;
    end_scale_a.z = G9_BURST_END_SCALE;
    host->scale = end_scale_a;
    G9WeaponAura_SetFadeSpeed(host, G9_BURST_FADE_SPEED);
    host->flags |= G9_BURST_FLAG_DONE;
    G9Effect_SetState(host, G9_BURST_STATE_END);
    paired = host->paired_offhand;
    if (paired) {
        end_scale_b.x = G9_BURST_END_SCALE;
        end_scale_b.y = G9_BURST_END_SCALE;
        end_scale_b.z = G9_BURST_END_SCALE;
        paired->scale = end_scale_b;
        G9WeaponAura_SetFadeSpeed(host->paired_offhand, G9_BURST_FADE_SPEED);
        paired = host->paired_offhand;
        paired->flags |= G9_BURST_FLAG_DONE;
        G9Effect_SetState(host->paired_offhand, G9_BURST_STATE_END);
    }
    G9EffectParam_Init(&primary_desc);
    primary_desc.effect_kind = G9_BURST_FX_KIND;
    primary_desc.sub_id = G9_AURA_BONE_PRIMARY;
    G9EffectDesc_LoadPreset(&primary_desc, G9_BURST_FX_KIND);
    G9ResDesc_LoadByIndex(G9_AS_U16_PTR(&primary_desc), G9_AS_S32(primary_desc.effect_kind));
    primary_desc.owner_id = host->owner_id;
    primary_desc.param_a = 1;
    primary_desc.param_b = G9_BURST_SFX_ID;
    primary_desc.param_c = ~0u;
    G9Effect_SpawnDirect(&primary_desc, 0);
    {
        G9AuraOwnerActor *owner = G9_AS_AURA_OWNER(G9Actor_GetEntityById(host->owner_id));
        if (owner && host->paired_offhand && owner->weapon_obj && G9WeaponObj_HasOffhand(owner->weapon_obj)) {
            G9EffectDesc_Copy(&offhand_desc, &primary_desc);
            offhand_desc.sub_id = G9_AURA_BONE_OFFHAND;
            offhand_desc.param_a = 0;
            offhand_desc.param_b = ~0u;
            offhand_desc.param_c = ~0u;
            G9Effect_SpawnDirect(&offhand_desc, 0);
        }
    }
    host->burst_done = 1;
}
