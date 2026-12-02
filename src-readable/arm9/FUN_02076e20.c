// FUN_02076e20 - readable. matched: src/arm9/FUN_02076e20.c
/* Non-deleting destructor for a stage marker object. */
#include <psz_action_ui.h>

StageMarkerObj *StageMarkerObj_Dtor(StageMarkerObj *marker)
{
    StageObjBase_Dtor(marker);
    return marker;
}
