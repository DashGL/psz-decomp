// FUN_02076e40 - readable. matched: src/arm9/FUN_02076e40.c
/* Query the field signal manager for a marker's descriptor flag when selector 0 is requested. */
#include <psz_gameplay_v4.h>

void *FieldMarkerObj_QueryFlag(FieldMarkerObj *marker, s32 selector)
{
    if (selector == 0) {
        s8 *flag_desc = marker->flag_desc;
        return Gp4_QueryFieldSignal(g_FieldSignalMgr, FIELD_MARKER_QUERY_KIND, flag_desc[0]);
    }
    return 0;
}
