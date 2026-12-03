// FUN_0206dba8 - readable. matched: src/arm9/FUN_0206dba8.c
//
// Polls stage trigger entries for the active room on the host, checking
// player horizontal proximity against each trigger radius and broadcasting
// activation events when triggered.

#define FC_USE_CPP_VEC_RET
#include "psz_arm9_final_c.h"

#pragma block_assign on
#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

void StageTrigger_PollActivation(FcTrigMgr *mgr)
{
    if (!FC_FieldIsHost(FC_FieldSessionState))
        return;
    FcTrigRecord *record = &mgr->records[mgr->cur_record];
    int count = record->count;
    if (count <= 0)
        return;
    for (int entry_idx = 0; entry_idx < count; entry_idx++) {
        int abs_idx = record->base_idx + entry_idx;
        FcTrigItem *item = &mgr->items[abs_idx];
        if (FC_ENUM_BOOL(item->flags & 1))
            continue;
        if (item->type == 1) {
            FcAreaMgrState *area_mgr = FC_STAGE_AREA_STATE;
            if (!FC_StageAreaRoomReady(area_mgr, area_mgr->cur_room_idx))
                continue;
        }
        FcTrigObj *trig_obj = FC_StageObjFindById(FC_StageObjMgr, item->obj_id);
        if (!trig_obj)
            continue;
        int activated = 0;
        if (FC_ENUM_BOOL(trig_obj->flags & 1) && !FC_ENUM_BOOL(record->flags & 8)) {
            for (int slot = 0; slot < 4; slot++) {
                FcPlayerPosView *player = FC_PlayerGetBySlot(slot);
                if (player) {
                    FcCppVec3 pos;
                    vec3_copy(FC_AS_VEC3_PTR(&pos), &player->pos);
                    pos.y = 0;
                    FcCppVec3 center(trig_obj->x, 0, trig_obj->z);
                    if (FC_CppVec3Sub(pos, center).len_sq() <=
                        fc_fx_mul_cpp(trig_obj->radius, trig_obj->radius)) {
                        activated = 1;
                        break;
                    }
                }
            }
        } else
            activated = 1;
        if (activated) {
            FcTrigEvent ev;
            FC_NetEventInit(&ev);
            FC_NetEventSetHeader(&ev, 4, 6, 8);
            ev.idx = -1;
            ev.b6 = 0;
            ev.b7 = 0;
            ev.idx = FC_AS_S16(abs_idx);
            FC_NetEventSend(&ev);
            *mgr->flag_ptr = 1;
        }
    }
}

#ifdef __cplusplus
}
#endif
