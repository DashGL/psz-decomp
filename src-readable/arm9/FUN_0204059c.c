// FUN_0204059c - readable. matched: src/arm9/FUN_0204059c.c
/* Zero a stage track node's Z, Y, and X coordinates in reverse field order. */
#include <psz_stage_ext.h>

void StageTrackNode_ZeroPos(StageTrackNode *node)
{
    node->z = 0;
    node->y = 0;
    node->x = 0;
}
