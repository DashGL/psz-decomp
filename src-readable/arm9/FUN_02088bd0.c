// FUN_02088bd0 - readable. matched: src/arm9/FUN_02088bd0.c
/* Initialize a room panel's slot handles, open its UI archive entry, and run initial panel setup. */
#include <psz_ui_v6.h>

UiRoomPanel *UiRoomPanel_Ctor(UiRoomPanel *panel)
{
    s32 slot_idx;

    panel->archive_handle = UI_ROOM_PANEL_SLOT_EMPTY;
    panel->state_a = 0;
    panel->state_b = 0;
    panel->active_slot = UI_ROOM_PANEL_SLOT_EMPTY;
    panel->sub_a = 0;
    panel->sub_b = 0;
    panel->sub_c = 0;
    UiV6_MemZero(panel->primary_slots, UI_ROOM_PANEL_SLOT_BYTES);
    UiV6_MemZero(panel->secondary_slots, UI_ROOM_PANEL_SLOT_BYTES);
    panel->footer_flag = 0;
    for (slot_idx = 0; slot_idx < UI_ROOM_PANEL_SLOT_COUNT; slot_idx++) {
        panel->primary_slots[slot_idx] = UI_ROOM_PANEL_SLOT_EMPTY;
        panel->secondary_slots[slot_idx] = UI_ROOM_PANEL_SLOT_EMPTY;
    }
    panel->archive_handle = UiV6_OpenArchiveEntry(
        UiV6_GetArchiveMgr(), g_UiRoomArchivePath, g_UiRoomArchiveKey, UI_ROOM_PANEL_ARCHIVE_MODE);
    UiV6_RoomPanelSetup(panel);
    return panel;
}
