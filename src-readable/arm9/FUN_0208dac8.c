// FUN_0208dac8 - readable. matched: src/arm9/FUN_0208dac8.c
/* Broadcast a player emote action packet and apply the emote mode locally to the target actor. */
#include <psz_ui_v7.h>

void NetAction_SendEmoteAction(void *sender_ctx, s32 actor_id, VecFx32 *pos_src, u16 facing_angle, u32 emote_mode, u32 emote_style)
{
    EmoteActionPacket pkt;
    VecFx32 target_pos;
    EmoteTargetActor *target_actor;

    EmotePacket_Init(&pkt);
    Vec3_CopyRaw(&pkt.x, pos_src);
    pkt.angle = facing_angle;
    pkt.mode = UIV7_TO_U8(emote_mode);
    pkt.style = UIV7_TO_U8(emote_style);
    pkt.actor_id = actor_id;
    NetTransport_Send(&pkt);
    target_actor = UIV7_AS_PTR(EmoteTargetActor, FieldActor_FindById(actor_id));
    if (target_actor) {
        UiV7_Vec3Set(&target_pos, pkt.x, pkt.y, pkt.z);
        switch (pkt.mode) {
        case EMOTE_MODE_START:
            if (!ActorEmote_Begin(target_actor, &target_pos, pkt.angle, pkt.style))
                target_actor->action_flags |= ACTOR_FLAG_EMOTE_FALLBACK;
            break;
        case EMOTE_MODE_UPDATE:
            ActorEmote_Update(target_actor, &target_pos, pkt.angle, pkt.style);
            break;
        case EMOTE_MODE_STOP:
            ActorEmote_End(target_actor);
            break;
        }
    }
}
