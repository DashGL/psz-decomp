// FUN_0208e1d4 - readable. matched: src/arm9/FUN_0208e1d4.c
/* Return whether a directional link slot in [0..3] holds a non-negative link index. */
#include <psz_net.h>

s32 NetAreaMesh_HasLink(NetAreaLinkTable *table, s32 dir_idx)
{
    s32 link_val;

    if (dir_idx >= 0 && dir_idx < NET_PARTY_MAX_SLOTS)
        link_val = table->links[dir_idx];
    else
        link_val = NET_SENTINEL_NONE;
    return link_val >= 0;
}
