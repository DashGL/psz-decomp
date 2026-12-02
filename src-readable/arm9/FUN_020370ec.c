// FUN_020370ec - readable. matched: src/arm9/FUN_020370ec.c
/* Compute a party actor's unit forward vector from its current yaw angle. */
#include <psz_stage_v4.h>

s32 PartyActor_GetForwardVector(void *unused_ctx, u32 actor_id, VecFx32 *out_dir)
{
    u16 yaw_pair[2];
    VecFx32 fwd;
    if (!PartyMgr_GetMemberYawV4(actor_id, yaw_pair))
        return 0;
    fwd.x = 0;
    fwd.y = 0;
    fwd.z = FX32_ONE;
    Math_RotateVecYV4(&fwd, yaw_pair[0]);
    *out_dir = fwd;
    return 1;
}
