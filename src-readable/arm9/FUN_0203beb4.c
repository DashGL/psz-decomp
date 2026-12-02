// FUN_0203beb4 - readable. matched: src/arm9/FUN_0203beb4.c
/* Return 1 when the player's embedded status interface reports an equipped item in tier range 1..5. */
#include <psz_stage_v4.h>

#ifdef __cplusplus
extern "C" {
#endif

int PlayerActor_HasValidEquipTier(PlayerActorStatusHostV4 *host)
{
    u32 equip_buf[4];
    if (host->status_iface.CopyEquipSlot(equip_buf) == 1) {
        s32 tier = PlayerEquip_GetTierV4(equip_buf);
        if (tier >= PLAYER_EQUIP_TIER_MIN && tier <= PLAYER_EQUIP_TIER_MAX)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
