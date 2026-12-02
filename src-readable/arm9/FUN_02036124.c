// FUN_02036124 - readable. matched: src/arm9/FUN_02036124.c
/* Look up the active target entity for a stage sync packet and dispatch it. */
#include <psz_stage_v2.h>

void StageNetPkt_DispatchToEntity(StageNetSyncPkt *pkt)
{
    EntityEntryV2 *target = EntityTable_FilterActive(EntityTable_GetSlot(g_EntityTable, pkt->target_id));
    if (target)
        Entity_HandleNetPkt(target, pkt);
}
