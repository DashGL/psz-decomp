// FUN_0209fa44 - readable. matched: src/arm9/FUN_0209fa44.c
/* Map the active quest time-of-day slot to a 16-bit dial angle, advancing a full turn to stay monotonic. */
#include <psz_ui_v5.h>

u32 StageTimeDialObj_CalcTargetAngle(StageTimeDialObj *dial)
{
    u32 dial_angle = 0;
    QuestTimeState *time_state = QuestMgr_GetTimeState(QuestMgr_GetInstance());

    if (time_state) {
        switch (time_state->hour_slot) {
        case 0:
            dial_angle = 0;
            break;
        case 1:
            dial_angle = STAGE_TIME_DIAL_STEP_1;
            break;
        case 2:
            dial_angle = STAGE_TIME_DIAL_STEP_2;
            break;
        case 3:
            dial_angle = STAGE_TIME_DIAL_STEP_3;
            break;
        case 4:
            dial_angle = STAGE_TIME_DIAL_STEP_4;
            break;
        case 5:
            dial_angle = STAGE_TIME_DIAL_STEP_5;
            break;
        case 6:
            dial_angle = STAGE_TIME_DIAL_STEP_6;
            break;
        case 7:
            dial_angle = STAGE_TIME_DIAL_STEP_7;
            break;
        case 8:
            break;
        }
    }
    if (dial->target_angle > dial_angle)
        dial_angle += STAGE_TIME_DIAL_FULL_TURN;
    return dial_angle;
}
