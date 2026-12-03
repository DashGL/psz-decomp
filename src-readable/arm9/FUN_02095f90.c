// FUN_02095f90 - readable. matched: src/arm9/FUN_02095f90.c
//
// Formats and factory-resets all save data blocks (shared storage, character
// slots, friend cards, and visual-chat buffers), stamping the current RTC
// date/time and queuing asynchronous save write tasks for slots 2..11.

#include "psz_arm9_final_c.h"

#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

void SaveData_FactoryReset(void)
{
    FC_SaveCancelPending();
    {
        int idx;
        FcSaveBlock1 *blk1 = FC_AS_SAVE_BLOCK1(psz_new(2936));
        void *task;
        if (blk1) {
            blk1->header_flag = 0;
            FC_SaveInitBlock1Sub(blk1->sub_data);
            blk1->footer_flag = 0;
        }
        FC_CPU_FILL_FAST_ZERO(blk1, 2936);
        for (idx = 0; idx < 100; idx++)
            FC_ItemClearEmpty(blk1->item_slots + 16 * idx);
        blk1->header_flag = 0;
        blk1->footer_flag = 0;
        FC_SaveTaskFlags[8] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 2, blk1, FC_SaveCbBlock2, FC_SaveTaskCtx, 0);
        FC_SaveTaskFlags[7] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 3, blk1, FC_SaveCbBlock3, FC_SaveTaskCtx, 0);
        psz_delete(blk1);
    }
    {
        int idx;
        FcSaveBlock2 *blk2 = FC_AS_SAVE_BLOCK2(psz_new(3444));
        void *task;
        u32 date[4], time[3];
        FC_PLACEMENT_NEW_BLOCK2(blk2);
        FC_CPU_FILL_FAST_ZERO(blk2, 3444);
        blk2->s64.flag_a = 0;
        FC_SaveInitBlock2Sub(blk2->sub_body);
        for (idx = 0; idx < 100; idx++)
            FC_ItemClearEmpty(blk2->items + 16 * idx);
        blk2->scf4.header = 0;
        FC_SaveInitTail(&blk2->tail);
        blk2->extra_a = 0;
        blk2->extra_b = 0;
        for (idx = 0; idx < 12; idx++)
            blk2->extra_bytes[idx] = 0;
        for (idx = 0; idx < 8; idx++)
            blk2->extra_words[idx] = 0;
        blk2->extra_half = 0;
        blk2->tail_b0 = 0;
        blk2->tail_b1 = 0;
        blk2->tail_b2 = 0;
        blk2->tail_b3 = 0;
        blk2->tail_b4 = 0;
        blk2->tail_b5 = 0;
        blk2->s64.pct_val = 100;
        blk2->s64.word_val = 0;
        if (FC_RtcGetDateTime(date, time) == 0) {
            blk2->timestamp = (blk2->timestamp & ~127U) | (date[0] & 127);
            blk2->timestamp = (blk2->timestamp & 0xfffff87fU) | ((date[1] & 15) << 7);
            blk2->timestamp = (blk2->timestamp & 0xffff07ffU) | ((date[2] & 31) << 11);
            blk2->timestamp = (blk2->timestamp & 0xff00ffffU) | ((time[0] & 255) << 16);
            blk2->timestamp = (blk2->timestamp & 0x00ffffffU) | (time[1] << 24);
        }
        FC_SaveTaskFlags[6] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 4, blk2, FC_SaveCbBlock4, FC_SaveTaskCtx, 0);
        FC_SaveTaskFlags[5] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 5, blk2, FC_SaveCbBlock5, FC_SaveTaskCtx, 0);
        FC_SaveTaskFlags[9] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 6, blk2, FC_SaveCbBlock6, FC_SaveTaskCtx, 0);
        FC_SaveTaskFlags[3] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 7, blk2, FC_SaveCbBlock7, FC_SaveTaskCtx, 0);
        FC_SaveTaskFlags[2] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 8, blk2, FC_SaveCbBlock8, FC_SaveTaskCtx, 0);
        FC_SaveTaskFlags[4] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 9, blk2, FC_SaveCbBlock9, FC_SaveTaskCtx, 0);
        psz_delete(blk2);
    }
    {
        u8 *cur;
        u8 *cards = FC_AS_U8_PTR(psz_new(15440));
        void *task;
        if (cards) {
            u8 *end;
            cur = cards;
            end = cards + 15440;
            do {
                FC_SaveInitCardEntry(cur);
                cur += 772;
            } while (cur < end);
        }
        FC_SaveInitFriendCards(cards);
        FC_SaveTaskFlags[0] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 10, cards, FC_SaveCbBlock10, FC_SaveTaskCtx, 0);
        psz_delete(cards);
    }
    {
        u8 *cur;
        u8 *chat = FC_AS_U8_PTR(psz_new(5404));
        void *task;
        if (chat) {
            u8 *end;
            cur = chat;
            end = chat + 5404;
            do {
                FC_SaveInitCardEntry(cur);
                cur += 772;
            } while (cur < end);
        }
        FC_SaveInitVisualChat(chat);
        FC_SaveTaskFlags[1] = 1;
        task = FC_SaveAllocTask(56);
        if (task)
            FC_SaveQueueWriteTask(task, 11, chat, FC_SaveCbBlock11, FC_SaveTaskCtx, 1);
        psz_delete(chat);
    }
}

#ifdef __cplusplus
}
#endif
