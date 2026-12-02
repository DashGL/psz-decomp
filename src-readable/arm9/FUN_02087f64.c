// FUN_02087f64 - readable. matched: src/arm9/FUN_02087f64.c
/* Compute a SaveActorObj's current display value and push it to its attached UI panel if present. */
#include <psz_gameplay_v4.h>

void SaveActorObj_RefreshDisplay(SaveActorObj *actor)
{
    if (actor && actor->display) {
        u32 display_val = Gp4_SaveActorCalcDisplayVal(actor, actor->slot_index);
        void *panel = actor->display->panel;
        if (panel)
            Gp4_PanelRefreshValue(panel, display_val);
    }
}
