// FUN_0204f3c8 - readable. matched: src/arm9/FUN_0204f3c8.c
/* Deleting destructor for a zone event node, freeing the object and returning its pointer. */
#include <psz_stage_ext.h>

void *ZoneEventNode_Delete(void *zone_node)
{
    psz_delete(zone_node);
    return zone_node;
}
