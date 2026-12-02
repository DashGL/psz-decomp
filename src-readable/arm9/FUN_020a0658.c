// FUN_020a0658 - readable. matched: src/arm9/FUN_020a0658.c
/* Destroy the switch panel child slots and stage base, then release the allocation. */
#include <psz_ui_v2.h>

StageSwitchPanel *StageSwitchPanel_Delete(StageSwitchPanel *panel)
{
    StageObjChild_Dtor(&panel->slot_c);
    StageObjChild_Dtor(&panel->slot_b);
    StageObjChild_Dtor(&panel->slot_a);
    StageObjBase_Dtor(panel);
    psz_delete(panel);
    return panel;
}
