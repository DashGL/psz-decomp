// FUN_0206a324 - readable. matched: src/arm9/FUN_0206a324.c
/* Attach a wave archive to a sound bank slot, unlinking any previous owner and flushing data cache. */
#include "psz_arm_tail_v1.h"

void SND_AssignWaveArc(At1SndBankOrWaveArc *bank, int slot_idx, At1SndBankOrWaveArc *wave_arc)
{
    At1SndBankOrWaveArc *prev_arc;
    At1SndWaveArcLink *slot_link;
    At1SndWaveArcLink *prev_head;

    SND_LockMutex();
    prev_arc = AT1_PTR(bank->links[slot_idx].owner);
    if (prev_arc) {
        if (wave_arc == prev_arc) {
            SND_UnlockMutex();
            return;
        }
        {
            At1SndWaveArcLink *target_link = &bank->links[slot_idx];
            At1SndWaveArcLink *cursor = AT1_PTR(prev_arc->links[0].owner);
            if (target_link == cursor) {
                prev_arc->links[0].owner = bank->links[slot_idx].next;
                DC_StoreRange(bank->links[slot_idx].owner, SND_BANK_CACHE_FLUSH_SIZE);
            } else {
                while (cursor) {
                    if (target_link == cursor->next)
                        break;
                    cursor = cursor->next;
                }
                cursor->next = bank->links[slot_idx].next;
                DC_StoreRange(cursor, sizeof(At1SndWaveArcLink));
            }
        }
    }
    slot_link = &bank->links[slot_idx];
    prev_head = AT1_PTR(wave_arc->links[0].owner);
    wave_arc->links[0].owner = slot_link;
    bank->links[slot_idx].next = prev_head;
    bank->links[slot_idx].owner = wave_arc;
    SND_UnlockMutex();
    DC_StoreRange(bank, SND_BANK_CACHE_FLUSH_SIZE);
    DC_StoreRange(wave_arc, SND_BANK_CACHE_FLUSH_SIZE);
}
