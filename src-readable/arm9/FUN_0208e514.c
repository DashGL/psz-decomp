// FUN_0208e514 - readable. matched: src/arm9/FUN_0208e514.c
/* Populate a room portal table entry with normalized endpoint offset, facing yaw, kind, and 4 metadata bytes. */
#include "psz_game_v8.h"

void PortalTable_ConfigureEntry(G8PortalTable *tbl, int entry_idx, int portal_type, int flags,
                                int byte_1, int byte_0, int byte_3, int dir_slot, int byte_2,
                                G8PortalPointTable *points)
{
    G8PortalEntry *entry;
    char *meta;
    G8Point2D *pt_a;
    if (entry_idx < 0 || tbl->capacity <= G8_AS_U32(entry_idx))
        return;
    entry = &tbl->entries[entry_idx];
    meta = tbl->meta_pool + 4 * entry_idx;
    pt_a = points->a[dir_slot];
    {
        G8Point2D *pt_b = points->b[dir_slot];
        if (pt_a && pt_b) {
            VecFx32 delta;
            int scale_val;
            int dz = pt_a->y - pt_b->y;
            delta.x = pt_a->x - pt_b->x;
            delta.y = 0;
            delta.z = dz;
            if (delta.x || delta.y || delta.z)
                VEC_Normalize(&delta, &delta);
            scale_val = g_G8PortalDistTable[portal_type];
            delta.x = G8_FX32_MUL_ROUND(delta.x, scale_val);
            delta.y = G8_FX32_MUL_ROUND(delta.y, scale_val);
            delta.z = G8_FX32_MUL_ROUND(delta.z, scale_val);
            entry->pos_x = pt_b->x + delta.x;
            entry->pos_y = 0;
            entry->pos_z = pt_b->y + delta.z;
            entry->yaw = G8Math_Atan2(delta.x, delta.z);
        } else {
            entry->pos_x = 0;
            entry->pos_y = 0;
            entry->pos_z = 0;
            entry->yaw = 0;
        }
    }
    entry->pad_12 = 0;
    entry->pad_13 = 0;
    entry->portal_kind = G8_AS_S8(g_G8PortalKindTable[portal_type]);
    entry->portal_state = 4;
    entry->portal_flags = G8_AS_S8(flags);
    entry->meta_bytes = meta;
    meta[0] = G8_AS_S8(byte_0);
    meta[1] = G8_AS_S8(byte_1);
    meta[2] = G8_AS_S8(byte_2);
    meta[3] = G8_AS_S8(byte_3);
}
