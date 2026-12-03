// FUN_02076890 - readable. matched: src/arm9/FUN_02076890.c
/* Dispatch breakable container events 0..3: play break SFX/FX, register collision shape, mark broken, or spawn drop. */
#include "psz_game_v8.h"

void ContainerObj_HandleEvent(G8ContainerObj *container, int event_id)
{
    VecFx32 obj_pos;
    int col_query[9];
    int rolled_item[4];
    switch (event_id) {
    case 0:
        if (!G8Stage_IsSilentBreak()) {
            G8StageObj_GetPos(&obj_pos, container);
            G8Sound_PlayPosSfx(4, 0, &obj_pos);
            G8Container_SpawnBreakFx(container, &obj_pos);
        }
        G8Container_MarkBroken(container);
        break;
    case 1:
        if (container->meta->box_type == 1) {
            G8StageColComp *col_comp = G8StageObj_GetColComp(container);
            if (col_comp) {
                VecFx32 col_pos;
                G8StageObj_GetPos(&col_pos, container);
                if (G8Col_BuildQuery(col_query, col_comp->shape_data, &col_pos, container->yaw)) {
                    void *col_mgr = G8ColMgr_GetInstance();
                    if (col_mgr)
                        container->col_id = G8ColMgr_Register(col_mgr, col_query);
                }
            }
        }
        break;
    case 2:
        G8Container_MarkBroken(container);
        break;
    case 3:
        if (!G8_ENUM_BOOL(*container->flag_ptr & 2) &&
            G8DropTable_RollItem(G8StageObj_GetGroupId(container), rolled_item)) {
            if (G8_AS_U32(G8Rand_NextMod(100)) < G8_AS_U32(container->drop_meta->drop_chance)) {
                int stage_key;
                void *obj_reg;
                VecFx32 drop_pos;
                G8StageKey_FromSession(&stage_key, g_G8ActiveSessionPtr->key_seed);
                obj_reg = G8StageObjReg_GetInstance();
                G8StageObj_GetPos(&drop_pos, container);
                G8StageObjReg_SpawnDrop(obj_reg, rolled_item, &drop_pos, &stage_key, container->drop_slot_id);
            }
            *container->flag_ptr |= 2;
        }
        break;
    }
}
