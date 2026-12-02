// FUN_02093dbc - readable. matched: src/arm9/FUN_02093dbc.c
/* Initialize a stage area coordinate for coord_mode and apply it to stage_obj. */
#include <psz_msg_ui.h>

void StageAction_SetState(void *stage_obj, int coord_mode, int option_arg)
{
    StageAreaCoord coord;

    AreaCoord_Init(&coord, 0, 0, coord_mode);
    StageAction_ApplyCoord(stage_obj, &coord, option_arg);
}
