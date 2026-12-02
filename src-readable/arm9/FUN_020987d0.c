// FUN_020987d0 - readable. matched: src/arm9/FUN_020987d0.c
/* Compute yaw angle from the X and Z components of a direction vector and apply it to the actor ref. */
#include <psz_net_ext.h>

void NpcActorRef_ApplyYawFromVec(NpcActorRef *actor_ref, const VecFx32 *dir_vec)
{
    NpcActorRef_SetYaw(actor_ref, FX_Atan2Idx(dir_vec->x, dir_vec->z));
}
