// FUN_02040e5c - readable. matched: src/arm9/FUN_02040e5c.c
/* Advance an enemy animation sequence record, bind animation channels, and integrate root-motion deltas. */
#include "psz_arm9_final_b.h"

void EnemyAnim_StepSequence(FbAnimActor *actor, FbAnimSequence *sequence, FbAnimState *state)
{
    int channels[5];
    FbVec3S32 sampled, scaled, delta, next_pos;
    FbModelSlot *slot = &actor->slots[state->slot_index];
    FbModelObj *model = slot->model;
    int cur_frame = FbModel_GetAnimFrame(model, 0);
    int next_frame = cur_frame + state->step_speed;
    int should_advance;

    if (!state->loop_mode
        && (next_frame >= state->end_frame
            || (state->rec_index == state->prev_rec_index && cur_frame < state->prev_frame)))
        should_advance = 1;
    else
        should_advance = 0;

    if (state->rec_index == -1 || should_advance) {
        if (state->rec_index == -1) {
            state->last_rec_index = -1;
            state->last_frame = 0;
        } else {
            state->last_rec_index = state->rec_index;
            state->last_frame = cur_frame;
        }
        state->rec_index = state->rec_index + 1;

        if (state->rec_index < sequence->count) {
            void *manager = g_FbPlayerMgrPtr;
            FbAnimRecord *record = &sequence->records[state->rec_index];
            int speed, ch_idx;
            s64 speed_prod;

            channels[0] = record->channel_ids[0];
            channels[1] = record->channel_ids[1];
            channels[2] = record->channel_ids[2];
            channels[3] = record->channel_ids[3];
            channels[4] = record->channel_ids[4];

            {
                int rec_speed, base_speed;

                if (FB_BIT_TEST_BOOL(slot->slot_flags, 2)) {
                    rec_speed = record->speed;
                    base_speed = FbEnemy_GetAnimSpeedAlt(actor);
                    speed_prod = FB_FX_PROD_LL(base_speed, rec_speed);
                } else {
                    rec_speed = record->speed;
                    base_speed = FbEnemy_GetAnimSpeedBase(actor);
                    speed_prod = FB_FX_PROD_LL(base_speed, rec_speed);
                }
            }
            speed = FB_FX_ROUND_LL_SHIFT(speed_prod);
            speed = FB_FX_MUL_ROUND(speed, state->speed_scale);
            if (state->state_flags & 1)
                speed = 0x1000;
            state->step_speed = speed;
            FbModel_ResetBlend(model, 0);

            for (ch_idx = 0; ch_idx < 5; ch_idx++) {
                FbAnimChannelSlot *channel = &slot->channels[ch_idx];
                u32 anim_id;

                if (channels[ch_idx] < 0 || (anim_id = FbAnimBank_Lookup(g_FbAnimBankMgr, *actor->info->bank_id_ptr, ch_idx, channels[ch_idx])) == 0xffffu) {
                    if (FB_NEQ_FFFF_NEZ(channel->anim_id)) {
                        if (FB_FLAG_NZ_EQZ(channel->flags, 1)) {
                            FbResMgr_BindAnim(manager, model, channel->anim_id);
                            FbModel_SetScale(model, ch_idx, channel->speed);
                            channel->flags |= 1;
                        }
                    } else
                        FbModel_DetachAnimChannel(model, ch_idx);
                } else {
                    if (!ch_idx) {
                        if (FB_FLAG_NZ_NEZ(record->flags, 0x10)) {
                            model->vis_flags |= 4;
                            state->root_motion_active = 1;
                        } else {
                            model->vis_flags &= ~4u;
                            state->root_motion_active = 0;
                        }
                        state->root_pos = g_FbZeroVec3;
                        if (!state->rec_index && state->blend_frames > 0)
                            FbModel_StartBlend(model, state->blend_frames);
                        else
                            FbModel_ClearBlend(model);
                    }
                    FbResMgr_BindAnim(manager, model, anim_id);
                    state->loop_mode = FB_SELECT_BOOL(record->flags & 1);
                    channel->flags &= ~1;
                    if (FB_FLAG_NZ_NEZ(record->flags, 2))
                        FbModel_SetAnimFrame(model, ch_idx, record->start_frame);
                    FbModel_SetScale(model, ch_idx, speed);
                }
            }

            if (actor->is_paused)
                FbModel_PauseAnim(model, 0);
            cur_frame = FbModel_GetAnimLength(model, 0);
            if (FB_FLAG_NZ_NEZ(record->flags, 4) && record->max_frame < cur_frame)
                cur_frame = record->max_frame;
            state->end_frame = cur_frame;
        } else {
            FbAnimRecord *record = &sequence->records[state->rec_index - 1];

            if (FB_BIT_TEST_ZERO(record->flags, 1))
                FbModel_PauseAnim(model, 0);
            FbEnemyAnim_OnSequenceEnd(actor, state);
            FbEnemyAnim_ResetState(state);
        }
    } else {
        state->last_rec_index = state->rec_index;
        state->last_frame = cur_frame;
        if (state->root_motion_active) {
            int root_scale;
            FbVec3S32 *actor_pos;

            FbModel_GetRootOffset(model, &sampled);
            scaled.x = sampled.x;
            scaled.y = sampled.y;
            scaled.z = sampled.z;
            root_scale = state->root_scale;
            scaled.x = FB_FX_MUL_ROUND(scaled.x, root_scale);
            scaled.y = FB_FX_MUL_ROUND(scaled.y, root_scale);
            scaled.z = FB_FX_MUL_ROUND(scaled.z, root_scale);
            vec3_set(FB_PTR(&delta), scaled.x - state->root_pos.x, scaled.y - state->root_pos.y, scaled.z - state->root_pos.z);
            actor_pos = &actor->pos;
            vec3_set(FB_PTR(&next_pos), actor_pos->x + delta.x, actor_pos->y + delta.y, actor_pos->z + delta.z);
            FbEnemy_SetPosition(actor, &next_pos);
            state->root_pos = scaled;
        }
    }
}
