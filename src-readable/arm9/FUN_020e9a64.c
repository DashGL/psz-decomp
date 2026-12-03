// FUN_020e9a64 - readable. matched: src/arm9/FUN_020e9a64.c
/* Process transport receive timeouts and pump pending reliable send chunks for all peers. */
#include "psz_arm9_final_d.h"

void FdDwcTrans_Process(void)
{
    u8 *aid_list;
    FdDwcTransPeerRec *record;
    int count, i, amount;
    u32 aid, total;
    u64 now;
    FdDwcTransTimeoutCb notify;
    FdDwcTransDoneCb complete;

    if (!FdDwcTrans_CntDat)
        return;
    count = FdDwcMain_GetAidList(&aid_list);
    for (i = 0; i < count; i++) {
        aid = aid_list[i];
        FdDwcTrans_Think();
        if (FdDwcMain_IsValidAid(aid)) {
            record = FdDwcTrans_GetPeerRec(aid);
            if (FdDwcTrans_CntDat->recv_timeout_cb && record->recv_timeout_ms) {
                now = FdOs_GetTick();
                if (FD_TICKS_TO_MS_U32(now, record->last_recv_tick) > record->recv_timeout_ms) {
                    notify = FdDwcTrans_CntDat->recv_timeout_cb;
                    notify(aid);
                    record->last_recv_tick = now;
                }
            }
        }
        if (aid != FdDwcMain_GetMyAid() && FdDwcTrans_GetSendState(aid) == 1) {
            record = FdDwcTrans_GetPeerRec(aid);
            amount = record->send_size - record->send_offset;
            amount = amount > FdDwcTrans_CntDat->send_chunk_max ? FdDwcTrans_CntDat->send_chunk_max : amount;
            if (FD_AS_S32(FdDwcTrans_GetSendBufFree(aid)) >= amount) {
                FdDwcTrans_SendChunk(aid, record->send_buf + record->send_offset, amount, 1);
                record->send_offset += amount;
                total = record->send_size;
                if (record->send_offset == total) {
                    record->send_state = 0;
                    record->send_buf = 0;
                    record->send_offset = 0;
                    record->send_size = 0;
                    complete = FdDwcTrans_CntDat->send_done_cb;
                    if (complete)
                        complete(total, aid);
                }
            }
        }
    }
}
