// FUN_02078e00 - readable. matched: src/arm9/FUN_02078e00.c
/* Construct a field participant actor, clear its slot IDs, sync position, and initialize its index. */
#include <psz_game_v6.h>

G6ParticipantObj *FieldParticipant_Ctor(G6ParticipantObj *obj, void *source_desc, s32 part_index, s32 init_mode)
{
    s32 slot_idx;
    G6ModelHandle *model_ptr;

    Participant_BaseCtor(obj, source_desc, part_index, part_index, 0, 0, init_mode);
    obj->vtable_main = g_ParticipantVtblMain;
    obj->vtable_sub = g_ParticipantVtblSub;
    obj->active_flag = 1;
    obj->state_a = 0;
    obj->state_b = 0;
    crt_clear(G6_AS_U8_PTR(obj->slot_ids), 4);
    for (slot_idx = 0; slot_idx < 2; slot_idx++)
        obj->slot_ids[slot_idx] = 0xffffu;
    Participant_SetScaleZero(obj, 0, 0, 0);
    VecFx32_CopyTo(&obj->prev_pos, &obj->cur_pos);
    Participant_SetState(obj, 0);
    model_ptr = obj->model;
    if (model_ptr)
        model_ptr->render_flags &= ~1u;
    Participant_InitIndex(obj, part_index);
    return obj;
}
