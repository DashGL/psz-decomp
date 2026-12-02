// FUN_0209e180 - readable. matched: src/arm9/FUN_0209e180.c
/* Resolve a type-3 TextTablePacket through the global TextTableMgr singleton. */
#include <psz_world_fx.h>

void *TextTableMgr_ResolvePacket(TextTablePacket *pkt)
{
    TextTableMgr *mgr = g_TextTableMgr;

    if (mgr && pkt->kind == TEXT_TABLE_PACKET_KIND) {
        s32 grp_id = pkt->group_id;
        s32 ent_idx = pkt->entry_idx;

        if (mgr->table)
            return TextTable_LookupEntry(mgr->table, grp_id, ent_idx);
    }
    return 0;
}
