// FUN_02076b64 - readable. matched: src/arm9/FUN_02076b64.c
/* Sync a stage portal's associated entry visibility against its trigger state and close the base portal. */
#include <psz_action_ui.h>

void StagePortalObj_UpdateAndClose(StagePortalObj *portal)
{
    int desc_id;
    StagePortalMagEntry *mag_entry;

    if (ActionUi_TestBitEnum(*portal->flag_ptr, STAGE_PORTAL_FLAG_VISIBLE) != ACTION_UI_FALSE) {
        StageDesc_InitFromTable(&desc_id, g_StagePortalDescTable + STAGE_PORTAL_DESC_OFFSET);
        mag_entry = MagMgr_FindEntry(MagMgr_GetInstance(), &desc_id, portal->slot_index);
        if (mag_entry && mag_entry->model_ptr) {
            if (StageTrigger_IsActive(portal->trigger_state))
                mag_entry->hidden_flag = 0;
            else
                mag_entry->hidden_flag = 1;
        }
    }
    StagePortal_BaseClose(portal);
}
