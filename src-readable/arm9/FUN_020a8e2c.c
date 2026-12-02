// FUN_020a8e2c - readable. matched: src/arm9/FUN_020a8e2c.c
/* Trigger the weapon FX holder update for the indexed party member and return 1 on success. */
#include <psz_ui_v2.h>

s32 PlayerHud_TriggerActorByIndex(s32 member_idx)
{
    s32 triggered = 0;
    PartyMemberSlot *member = PartyMgr_GetMemberActor(member_idx);

    if (member) {
        PartyWeaponLink *weapon_link = member->weapon_link;

        if (weapon_link) {
            void *fx_holder = weapon_link->fx_holder;

            if (fx_holder) {
                WeaponActor_UpdateFxHolder(fx_holder);
                triggered = 1;
            }
        }
    }
    return triggered;
}
