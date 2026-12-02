// FUN_0207a050 - readable. matched: src/arm9/FUN_0207a050.c
/* Look up the active stage slot object using the global context's current slot index. */
#include <psz_menu_sys.h>

void *TechStage_LookupActiveSlot(void)
{
    TechGlobalContext *global_ctx = g_TechGlobalCtx;
    return TechStage_QuerySlot(g_TechStageSlotMgr, global_ctx->active_slot, 0);
}
