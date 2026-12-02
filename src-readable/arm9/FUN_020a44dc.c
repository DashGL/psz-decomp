// FUN_020a44dc - readable. matched: src/arm9/FUN_020a44dc.c
/* Release all four touch-menu slot widgets and run the group and base UI teardown helpers. */
#include <psz_ui_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

TouchMenuSlotGroup *TouchMenuSlotGroup_Dtor(TouchMenuSlotGroup *group)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < TOUCH_MENU_SLOT_COUNT; slot_idx++) {
        UiV6_TouchMenuReleaseSlot(group, slot_idx);
        if (group->slots[slot_idx]) {
            delete group->slots[slot_idx];
            group->slots[slot_idx] = 0;
        }
    }
    UiV6_TouchMenuClearGroup(group);
    UiV6_TouchMenuBaseDtor(group);
    return group;
}

#ifdef __cplusplus
}
#endif
