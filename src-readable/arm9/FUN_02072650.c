// FUN_02072650 - readable. matched: src/arm9/FUN_02072650.c
/* Allocate the first free effect pool slot, copy its descriptor payload and bone ID, and mark active. */
#include <psz_game_v6.h>

s32 EffectPool_AllocSlot(G6EffectPoolMgr *mgr, s32 desc_index, s32 play_mode, s32 extra_flag)
{
    G6EffectPoolRes *res = mgr->resource;
    G6EffectPoolSlot *slot;
    G6EffectPoolDesc *desc;
    void *payload;
    s32 slot_idx = 0;
    s32 total_slots = mgr->slot_count;

    for (; slot_idx < total_slots; slot_idx++) {
        slot = &mgr->slots[slot_idx];
        if (slot->state_bits & 1)
            continue;
        slot->desc_index = G6_AS_U8(desc_index);
        desc = &res->descs[desc_index];
        switch (desc->kind) {
        case 0:
            payload = desc->payload;
            slot->payload_kind = 0;
            slot->param_a = G6_AS_EFFECT_POOL_PAYLOAD0(payload)->value_a;
            break;
        case 1:
            payload = desc->payload;
            slot->payload_kind = 1;
            slot->param_a = G6_AS_EFFECT_POOL_PAYLOAD1(payload)->value_a;
            slot->param_b = G6_AS_EFFECT_POOL_PAYLOAD1(payload)->value_b;
            slot->param_h = G6_AS_S16(G6_AS_EFFECT_POOL_PAYLOAD1(payload)->param_h);
            break;
        }
        slot->bone_id = EffectPool_FindBone(mgr, desc->bone_idx)->bone_id;
        if (play_mode == 0)
            play_mode = EffectPool_QueryStateMode(mgr->state_sub) == 3 ? 2 : 1;
        if (play_mode == 1)
            slot->mode_flags |= 1;
        else if (play_mode == 2)
            slot->mode_flags |= 3;
        if (extra_flag)
            slot->state_bits |= 4;
        slot->state_bits |= 3;
        return slot_idx;
    }
    return -1;
}
