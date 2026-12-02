// FUN_020800b8 - readable. matched: src/arm9/FUN_020800b8.c
/* Copy position and optional rotation matrix from the linked party actor's model node. */
#include <psz_gameplay_v2.h>

void StatusAttach_CopyFromParty(StatusAttachObj *attach)
{
    PartyActorView *actor_view = Gp2_PartyGetMemberActor(attach->party_slot_idx);
    ActorModelRef *model_ref;
    ActorModelHolder *holder;
    ActorModelNode *model_node;
    if (actor_view && (model_ref = actor_view->model_ref) &&
        (holder = model_ref->holder) && (model_node = holder->node)) {
        u32 copy_rot;
        VecFx32 *src_pos = &model_node->pos;
        VecFx32 *dst_pos = &attach->pos;
        dst_pos->x = src_pos->x;
        dst_pos->y = src_pos->y;
        dst_pos->z = src_pos->z;
        copy_rot = GP2_BOOL(attach->attach_flags & STATUS_ATTACH_COPY_MTX_BIT);
        if (copy_rot)
            attach->rot_mtx = model_node->rot_mtx;
    }
}
