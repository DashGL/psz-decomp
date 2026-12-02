// FUN_0209ef50 - readable. matched: src/arm9/FUN_0209ef50.c
/* Zero the 144-byte slot buffer owned by WorldFxSlotMgr if allocated. */
#include <psz_net_ext.h>

void WorldFxSlotMgr_ClearBuffer(WorldFxSlotMgrExt *slot_mgr)
{
    if (slot_mgr->slot_buf)
        MI_CpuFill16(0, slot_mgr->slot_buf, WORLD_FX_SLOT_BUF_BYTES);
}
