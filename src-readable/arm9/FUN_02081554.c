// FUN_02081554 - readable. matched: src/arm9/FUN_02081554.c
//
// Updates a stage item box each frame: checks room-clear unlock, animates
// falling motion, steps bouncing drop-item scatter arcs, updates minimap
// icons, and invokes visual/base stage-object ticks.

#include "psz_arm9_final_c.h"

void ItemBox_Update(FcItemBoxFull *box)
{
    VecFx32 pos, spawn1, spawn2, bounce, map1, map2, pos_c, pos_b, pos_a, base;
    u8 area_key[4];
    FcDropEntitySlot *slot;
    int mode = box->mode;

    if (mode == 0) {
        int region = FC_STAGE_AREA_STATE->cur_room_idx;
        int kind = box->drop_cfg[9];
        if (kind == 0) {
            if (FC_StageRoomIsCleared(FC_StageClearMgr, region, 0))
                box->flags |= 4;
        } else if (kind == 1) {
            if (FC_StageAreaHasSpecial(FC_StageAreaMgr, region) &&
                FC_StageRoomIsCleared(FC_StageClearMgr, region, 1))
                box->flags |= 4;
        }
    } else if (mode == 1) {
        base = box->pos;
        pos_a = base;
        pos_b = base;
        pos_c = base;
        vec3_set(&pos, pos_c.x, box->vel_y + pos_b.y, pos_a.z);
        if (pos.y >= box->target_y) {
            box->flags |= 8;
            box->vel_y = 0;
            pos.y = box->target_y;
        }
        FC_StageObjSetPos(box, &pos);
    }

    if (FC_ENUM_BOOL(*box->state_bits & 8)) {
        if (FC_FieldInCutscene() || (box->flags & 2))
            FC_ItemBoxInstantScatter(box);
        else if (!FC_ENUM_BOOL(*box->state_bits & 4)) {
            int count, ticks, idx;
            FC_StageReadAreaKey(area_key, FC_STAGE_AREA_STATE->area_key);
            count = box->drop_count;
            ticks = box->ticks;
            if (FC_AS_U32(ticks) < FC_AS_U32(count * 10)) {
                if (ticks % 3 == 0 && ticks < count * 3) {
                    spawn1 = box->pos;
                    FC_StagePlaySfxAt(0, 9, &spawn1);
                }
                for (idx = 0; idx < box->drop_count; idx++) {
                    if (box->ticks == FC_AS_INT(box->particles[idx].delay) - 2) {
                        FcDropEntitySlot *drop_slot;
                        FC_StageObjGetDropPos(&spawn2, box);
                        drop_slot = FC_FieldDropFindSlot(FC_FieldDropMgrGet(), area_key, box->drop_slot_base - idx);
                        if (drop_slot && drop_slot->sub)
                            drop_slot->sub->pos = spawn2;
                    }
                }
                box->ticks++;
            }
            if (box->particles) {
                for (idx = 0; idx < box->drop_count; idx++) {
                    FcBoxParticle *pt = &box->particles[idx];
                    if (pt->delay >= FC_AS_U32(box->ticks) || pt->state == 5)
                        continue;
                    pt->y -= 0x1ec;
                    slot = FC_FieldDropFindSlot(FC_FieldDropMgrGet(), area_key, box->drop_slot_base - idx);
                    if (slot && slot->sub) {
                        if (box->particles[idx].state < 4) {
                            bounce = slot->sub->pos;
                            bounce.x += box->particles[idx].x;
                            bounce.y += box->particles[idx].y;
                            if (bounce.y < 0) {
                                box->particles[idx].x = FC_FX_MUL_ROUND(box->particles[idx].x, 0xccd);
                                box->particles[idx].y = -FC_FX_MUL_ROUND(box->particles[idx].y, 0xccd);
                                box->particles[idx].z = FC_FX_MUL_ROUND(box->particles[idx].z, 0xccd);
                                bounce.y = 0;
                                box->particles[idx].state++;
                            }
                            bounce.z += box->particles[idx].z;
                            slot->sub->pos = bounce;
                        } else {
                            box->done_count++;
                            box->particles[idx].state = 5;
                        }
                    } else {
                        box->done_count++;
                        box->particles[idx].state = 5;
                    }
                }
            }
            if (box->done_count == box->drop_count)
                *box->state_bits |= 4;
        }
    }

    {
        u16 marker = FC_StageGetMinimapFlags(FC_StageAreaMgr);
        int icon_closed = 0xc;
        int icon_open = 0xe;
        if (box->drop_cfg[9] == 1) {
            icon_closed = 0xd;
            icon_open = 0xf;
        }
        if (FC_AS_U32(mode - 1) <= 2) {
            FC_StageObjGetDropPos(&map1, box);
            FC_MinimapRemoveIcon(FC_MinimapGetInstance(), icon_open);
            FC_MinimapAddIcon(FC_MinimapGetInstance(), map1.x, map1.z, icon_closed, marker);
        } else if (FC_AS_U32(mode - 4) <= 1) {
            FC_StageObjGetDropPos(&map2, box);
            FC_MinimapRemoveIcon(FC_MinimapGetInstance(), icon_closed);
            FC_MinimapAddIcon(FC_MinimapGetInstance(), map2.x, map2.z, icon_open, marker);
        }
    }

    FC_ItemBoxUpdateVisual(box);
    FC_StageObjPostUpdate(box);
}
