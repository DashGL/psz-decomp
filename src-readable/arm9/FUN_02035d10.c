// FUN_02035d10 - readable. matched: src/arm9/FUN_02035d10.c
/* Dispatch an enemy damage payload locally or over the network as a compact, full, or status-trigger packet. */
#define FB_SELF_02035D10
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void Enemy_DispatchDamageEvent(FbDamageActor *actor, FbDamagePayload *damage_in, FbDamageContext *ctx_in)
{
    FbDamagePayload payload;
    FbDamageContext ctx;

    FB_COPY_DAMAGE(&payload, damage_in);
    ctx = *ctx_in;

    if (FB_IENUM_BOOL(payload.values[4] & 0x100)) {
        FbDamageSmallReq req;

        FbNetReq_InitSmall(&req);
        req.req_kind = 1;
        req.target_id = actor->entity_id;
        req.ctx_tag = FB_CTX_S8_AT(ctx, 9);
        FbNet_SendPacket(&req);
    } else if (FB_IENUM_BOOL(payload.values[4] & 4)) {
        FbDamageSmallReq req;

        FbNetReq_InitSmall(&req);
        req.req_kind = 0;
        req.target_id = actor->entity_id;
        req.ctx_tag = FB_CTX_S8_AT(ctx, 9);
        FbNet_SendPacket(&req);
    } else {
        int flag_a, flag_b, is_lethal;

        if (FB_IENUM_BOOL(payload.values[4] & 32)) {
            int remaining = FB_INT(actor->cur_hp - 1);

            if (remaining < 0)
                remaining = 0;
            payload.values[0] = FB_S16(-remaining);
        }
        actor->ApplyDamage(&payload, &ctx);
        flag_a = FB_IENUM_BOOL(payload.values[4] & 1);
        flag_b = FB_IENUM_BOOL(payload.values[4] & 2);
        if (!FB_IENUM_BOOL(payload.values[4] & 16) && FB_INT(actor->cur_hp + FB_INT(payload.values[0])) <= 0)
            is_lethal = 1;
        else
            is_lethal = 0;

        if (flag_a || flag_b || is_lethal) {
            int amount, elem_kind, elem_sub;
            int local_id;
            FbDamagePackedMsg msg;

            amount = FbMath_AbsInt(payload.values[0]);
            local_id = FB_STAGE_LOCAL_ID();
            elem_kind = payload.elem_meta[0];
            elem_sub = payload.elem_meta[1];

            FbNetMsg_InitHeader(&msg);
            FbNetMsg_SetKind(&msg, 4, 1, 24);
            msg.target_id = ~0u;
            msg.packed_bits &= 0xffffc000u;
            msg.packed_bits &= 0xffc03fffu;
            msg.packed_bits &= 0xfc3fffffu;
            msg.packed_bits &= 0xc3ffffffu;
            msg.packed_bits &= 0xbfffffffu;
            msg.packed_bits &= 0x7fffffffu;
            FbNetCtx_Init(msg.ctx_words);
            msg.target_id = actor->entity_id;
            FbNetCtx_Copy(msg.ctx_words, &ctx);
            msg.packed_bits = (msg.packed_bits & 0xffffc000u) | (FB_U32(amount) & 0x3fffu);
            msg.packed_bits = (msg.packed_bits & 0xffc03fffu) | ((FB_U32(local_id) & 255u) << 14);
            msg.packed_bits = (msg.packed_bits & 0xfc3fffffu) | ((FB_U32(elem_kind) & 15u) << 22);
            msg.packed_bits = (msg.packed_bits & 0xc3ffffffu) | ((FB_U32(elem_sub) & 15u) << 26);
            if (flag_b)
                msg.packed_bits = (msg.packed_bits & 0x7fffffffu) | 0x80000000u;
            else if (flag_a)
                msg.packed_bits |= 0x40000000u;
            FbNet_SendPacket(&msg);
            if (FbEntity_IsLocalPlayer(ctx.words[0]))
                FbEnemy_RecordDamageHit(actor, ctx.words[0], FB_INT(actor->cur_hp), actor->max_hp, payload.hit_meta[1]);
            return;
        } else {
            FbDamageFullMsg msg;

            FbNetMsg_InitHeader(&msg);
            FbNetDmg_Init(&msg.payload);
            FbNetMsg_SetKind(&msg, 4, 2, 44);
            msg.target_id = ~0u;
            FbNetDmg_Init(&msg.payload);
            FbNetCtx_Init(msg.ctx_words);
            msg.target_id = actor->entity_id;
            FB_COPY_DAMAGE(&msg.payload, &payload);
            FbNetCtx_Copy(msg.ctx_words, &ctx);
            if (FB_IENUM_BOOL(FB_CTX_S8_AT(ctx, 10) == 1) && !FbEntity_IsRemoteControlled(ctx.words[0]))
                FbNet_SendPacket(&msg);
            else
                FbEnemy_ApplyLocalDmgMsg(actor, &msg);
            if (FbEntity_IsLocalPlayer(ctx.words[0])) {
                int amount = FbMath_AbsInt(payload.values[0]);

                FbEnemy_RecordDamageHit(actor, ctx.words[0], amount, actor->max_hp, payload.hit_meta[1]);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
