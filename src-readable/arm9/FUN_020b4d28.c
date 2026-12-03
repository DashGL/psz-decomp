// FUN_020b4d28 - readable. matched: src/arm9/FUN_020b4d28.c
// Spawns weapon swing trail or ranged attack VFX for an actor's equipped item
// and triggers the corresponding swing sound effect when applicable.
#define FC_ENABLE_FX_PRAGMAS
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FUN_020b4d28(void *unused_ctx, int owner_id, int action, int sound_param, int attachment, FcFxItemRecord *record, int *params) {
    int is_melee_fx = 0;

    if (fc_fx_test_item(record->item, 10)) {
        if (action != 3 && action != 8)
            is_melee_fx = 1;
    } else if (!fc_fx_in_range(record->item.bytes[1], 8, 13))
        is_melee_fx = 1;

    int fx_slots[2], variants[2], scales[2], extras[2];
    fc_fx_load_defaults(fx_slots, variants, scales);
    FC_MemZero(extras, 8);

    if (fc_fx_test_item(record->item, 10) && !is_melee_fx) {
        fx_slots[0] = 6;
        variants[0] = 8;
    } else if (fc_fx_in_range(record->item.bytes[1], 1, 7) || fc_fx_in_range(record->item.bytes[1], 8, 13) ||
               fc_fx_test_item(record->item, 14) || fc_fx_test_item(record->item, 15)) {
        FcFxOwnerActor *owner = FC_ActorFindFxOwner(owner_id);
        if (owner) {
            const FcFxActorMeta *meta_src = FC_CONST_VOL_META_PTR(owner);
            FcFxActorMeta meta(*meta_src);
            u32 category = record->item.bytes[1];
            int mode = action;
            if (action >= 5 && action <= 7)
                mode = action - 5;
            FcEffectPair primary = FC_SwingFxLookup(0, category, mode, 0);
            FcEffectPair secondary = FC_SwingFxLookup(0, category, mode, 1);
            if (meta.gender == 1) {
                FC_EffectPairAssign(&primary, FC_SwingFxLookup(1, category, mode, 0));
                FC_EffectPairAssign(&secondary, FC_SwingFxLookup(1, category, mode, 1));
            }
            fx_slots[0] = primary.slot;
            variants[0] = primary.variant;
            scales[0] = primary.scale;
            extras[0] = FC_AS_INT(primary.extra);
            fx_slots[1] = secondary.slot;
            variants[1] = secondary.variant;
            scales[1] = secondary.scale;
            extras[1] = FC_AS_INT(secondary.extra);
        }
    }

    if (is_melee_fx && action != 4) {
        for (int idx = 0; idx < 2; idx++) {
            if (fx_slots[idx] < 0)
                continue;
            FcAttackEffectDesc effect;
            effect.owner = owner_id;
            effect.scale = FcFxVec3(scales[idx], scales[idx], scales[idx]);
            if (fc_fx_test_item(record->item, 3) &&
                ((action == 0 && idx == 1) ||
                 (action == 2 && idx == 0) ||
                 (action == 5 && idx == 1) ||
                 (action == 7 && idx == 0)))
                effect.scale = FcFxVec3(-scales[idx], scales[idx], scales[idx]);
            int extra_arg = extras[idx];
            effect.kind = 149;
            if (fc_fx_test_item(record->item, 4) && (action == 0 || action == 1 || FC_AS_U32(action - 5) <= 1))
                effect.kind = 47;
            else if (fc_fx_test_item(record->item, 6) && (action == 2 || action == 7))
                effect.kind = 46;
            else if (fc_fx_in_range(record->item.bytes[1], 1, 7) || fc_fx_test_item(record->item, 10))
                effect.kind = 41;
            else if (fc_fx_in_range(record->item.bytes[1], 14, 16))
                effect.kind = 43;
            if (effect.kind >= 149)
                continue;
            {
                int slot_val = FC_VOL_INT_READ(fx_slots, idx);
                int var_val = FC_VOL_INT_READ(variants, idx);
                effect.set_slot_variant(slot_val, var_val);
            }
            effect.hit_flags = 8;
            effect.attachment = attachment;
            if (!fc_fx_in_range(record->item.bytes[1], 14, 16))
                effect.flags |= 0x80000;
            int sfx_ch = FC_FxGetSfxChannel(owner_id);
            int param_hi = FC_CVOL_INT_READ(params, 1);
            int param_lo = FC_CVOL_INT_READ(params, 0);
            effect.hit_param1 = param_hi;
            effect.sfx_channel = sfx_ch;
            effect.hit_param0 = param_lo;
            effect.flags |= 0x8000000;
            int spawned = FC_EffectSpawnInt(&effect, extra_arg, 0);
            FC_FieldDropMgrRegisterFx(FC_FieldDropMgrGet(), owner_id, spawned);
        }
    } else if (!is_melee_fx) {
        int param_a = params[0];
        int param_b = params[1];
        if (action == 4)
            param_b = params[2];
        FC_SpawnRangedAttackFx(FC_FieldDropMgrGet(), owner_id, record, action, attachment, 2, fx_slots, variants, param_a, param_b);
    }

    fc_fx_play_swing_sfx(record->get_item(), owner_id, action, sound_param);
}

#ifdef __cplusplus
}
#endif
