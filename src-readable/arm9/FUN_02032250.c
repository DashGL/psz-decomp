// FUN_02032250 - readable. matched: src/arm9/FUN_02032250.c
/* Fetch a section-0 area title text entry from the active multi or solo message bank. */
#include <psz_scene.h>

extern u8 g_GameConfig[];

int QuestManager_GetAreaText(QuestManager *mgr, int entry_idx)
{
    int bank_slot;
    int section_id;

    if (GameConfig_IsMultiplayer(g_GameConfig)) {
        bank_slot = 0;
        section_id = 0;
    } else {
        bank_slot = 1;
        section_id = 0;
    }
    return QuestManager_ReadMsgEntry(mgr, bank_slot, section_id, entry_idx, 0);
}
