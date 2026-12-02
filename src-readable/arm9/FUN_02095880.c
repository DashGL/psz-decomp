// FUN_02095880 - readable. matched: src/arm9/FUN_02095880.c
/* Copy two equipment pair IDs, mark equipment dirty flags, and refresh the player model. */
#include <psz_msg_ui.h>

void UiPlayer_SetEquipPair(UiPlayerActor *actor, const s8 *pair_ids)
{
    actor->equip_pair[0] = pair_ids[0];
    actor->equip_pair[1] = pair_ids[1];
    actor->equip_dirty_b = 1;
    actor->equip_dirty_a = 1;
    UiPlayer_RefreshEquipModel(actor);
}
