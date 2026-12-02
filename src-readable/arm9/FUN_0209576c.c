// FUN_0209576c - readable. matched: src/arm9/FUN_0209576c.c
/* Copy the player's equipped mag slot into out_mag when non-empty and return 1, else 0. */
#include <psz_msg_ui.h>

int UiPlayer_GetMagSlot(UiPlayerActor *actor, UiMagSlot *out_mag)
{
    int stat_total = 0;
    int stat_idx;
    UiMagKeyBytes mag_key;
    u32 packed_key;

    for (stat_idx = 0; stat_idx < 3; stat_idx++)
        stat_total += actor->mag_slot.stats[stat_idx];
    mag_key = actor->mag_slot.key;
    packed_key = UiMag_PackKeyBe32(mag_key);
    {
        int key_empty = MsgUi_BoolEnum(packed_key == UI_MAG_EMPTY_KEY);
        int slot_empty = MsgUi_BoolEnum(key_empty && stat_total == 0);

        if (!slot_empty) {
            PlayerEquipItem_Copy(out_mag, &actor->mag_slot);
            return 1;
        }
    }
    return 0;
}
