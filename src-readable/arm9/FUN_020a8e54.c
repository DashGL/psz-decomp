// FUN_020a8e54 - readable. matched: src/arm9/FUN_020a8e54.c
/* Resolve the local player's active Mag slot and apply a HUD update value to its entry. */
#include <psz_ui_v3.h>

void PlayerMagHud_UpdateActiveSlot(s32 update_val)
{
    void *player = g_QuestLocalPlayer;

    if (player) {
        s32 mag_slot;
        PlayerMagEntry *mag_table;

        SaveMgr_GetActiveSave(EquipBag_GetInstance());
        mag_slot = EquipBag_GetActiveMagSlot(player);
        mag_table = EquipBag_GetInstance()->mag_slots;
        if (mag_table)
            PlayerMagHud_ApplyValue(&mag_table[mag_slot], update_val);
    }
}
