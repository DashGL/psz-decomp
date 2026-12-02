// FUN_020a41e4 - readable. matched: src/arm9/FUN_020a41e4.c
/* Activate an untriggered area switch animation on mode 0 and broadcast its switch-event network packet. */
#include <psz_ui_v5.h>

void StageAreaSwitchObj_SendEvent(StageAreaSwitchObj *sw, s32 trigger_mode)
{
    if (!trigger_mode && !StageAnim_IsComplete(sw->anim_slot)) {
        StageAreaSwitchPkt pkt;
        s32 obj_id;

        StageAnim_SetState(sw->anim_slot, 1, 0);
        obj_id = StageObj_GetObjId(sw);
        StageObj_ReadNetTag(&pkt, sw);
        pkt.sbytes[4] = 1;
        pkt.sbytes[5] = 0;
        pkt.sbytes[6] = 0;
        pkt.sbytes[7] = 0;
        pkt.sbytes[8] = pkt.sbytes[0];
        pkt.sbytes[9] = pkt.sbytes[1];
        pkt.sbytes[10] = pkt.sbytes[2];
        pkt.sbytes[11] = pkt.ubytes[3];
        pkt.words[3] = obj_id;
        pkt.sbytes[16] = 0;
        pkt.sbytes[17] = 0;
        pkt.sbytes[18] = 0;
        pkt.sbytes[19] = 0;
        pkt.sbytes[6] = STAGE_AREA_SW_PKT_CMD_A;
        pkt.sbytes[7] = STAGE_AREA_SW_PKT_CMD_B;
        pkt.sbytes[4] = STAGE_AREA_SW_PKT_TYPE;
        NetSync_SendStageEvent(&pkt.words[1]);
    }
}
