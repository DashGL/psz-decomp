// FUN_020828d0 - readable. matched: src/arm9/FUN_020828d0.c
/* Construct a lobby/mission list controller, resetting all 20 main slots and configuring the 4 default preset entries. */
#include "psz_game_v9.h"

G9LobbyListCtrl *LobbyListCtrl_Ctor(G9LobbyListCtrl *ctrl)
{
    G9LobbyListEntry *entry = ctrl->main_list;
    do {
        G9LobbyEntry_Reset(entry);
        G9LobbyEntry_Clear(entry);
        entry++;
    } while (entry < &ctrl->main_list[G9_LOBBY_MAIN_SLOTS]);
    ctrl->main_count = 0;
    ctrl->main_selected = -1;
    entry = ctrl->presets;
    do {
        G9LobbyEntry_Reset(entry);
        G9LobbyEntry_Clear(entry);
        entry++;
    } while (entry < G9_LOBBY_PRESETS_END(ctrl));
    ctrl->preset_count = 0;
    ctrl->preset_cursor = 0;
    ctrl->preset_scroll = 0;
    ctrl->preset_selected = -1;
    G9LobbyEntry_Clear(&ctrl->presets[0]);
    G9LobbyEntry_Configure(&ctrl->presets[0], 0, 1, 5, 0, 1);
    ctrl->presets[0].slot_kind = 1;
    ctrl->presets[0].state_val = 0;
    ctrl->presets[0].flag_2e = 0;
    ctrl->presets[0].priority_rank = 3;
    G9LobbyEntry_Clear(&ctrl->presets[1]);
    G9LobbyEntry_Configure(&ctrl->presets[1], 0, 1, 5, 0, 2);
    ctrl->presets[1].slot_kind = 2;
    ctrl->presets[1].sub_mode = 0;
    ctrl->presets[1].state_val = 0;
    ctrl->presets[1].flag_2e = 0;
    ctrl->presets[1].priority_rank = 2;
    G9LobbyEntry_Clear(&ctrl->presets[2]);
    G9LobbyEntry_Configure(&ctrl->presets[2], 0, 1, 5, 0, 3);
    ctrl->presets[2].sub_mode = 1;
    ctrl->presets[2].state_val = 0;
    ctrl->presets[2].flag_2e = 0;
    ctrl->presets[2].priority_rank = 1;
    G9LobbyEntry_Clear(&ctrl->presets[3]);
    G9LobbyEntry_Configure(&ctrl->presets[3], 0, 1, 5, 0, 4);
    ctrl->presets[3].state_val = 0;
    ctrl->presets[3].flag_2e = 0;
    ctrl->presets[3].priority_rank = 0;
    ctrl->preset_count = G9_LOBBY_PRESET_SLOTS;
    return ctrl;
}
