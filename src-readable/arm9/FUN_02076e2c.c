// FUN_02076e2c - readable. matched: src/arm9/FUN_02076e2c.c
/* Deleting destructor for a stage marker object. */
#include <psz_action_ui.h>

StageMarkerObj *StageMarkerObj_Delete(StageMarkerObj *marker)
{
    StageObjBase_Dtor(marker);
    psz_delete(marker);
    return marker;
}
