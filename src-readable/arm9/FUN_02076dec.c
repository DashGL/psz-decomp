// FUN_02076dec - readable. matched: src/arm9/FUN_02076dec.c
/* Construct a stage marker object with kind 2, bind its vtable and ID, and place it at default Y. */
#include <psz_action_ui.h>

StageMarkerObj *StageMarkerObj_Ctor(StageMarkerObj *marker, void *init_arg)
{
    StagePosTuple spawn_pos;

    StageObjBase_Ctor(marker, init_arg, STAGE_MARKER_KIND_DEFAULT);
    marker->vtable = g_StageMarkerVtable;
    marker->marker_id = *marker->init_data;
    spawn_pos.x = 0;
    spawn_pos.y = STAGE_MARKER_DEFAULT_Y;
    spawn_pos.z = 0;
    StageObjBase_SetPos(marker, &spawn_pos);
    return marker;
}
