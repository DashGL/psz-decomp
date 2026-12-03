// FUN_0206a3f0 - readable. matched: src/arm9/FUN_0206a3f0.c
/* Unlink all four wave-archive slots from an SNDBankData and flush modified link pointers. */
#include "psz_nitro_arm_v5.h"

u32 SND_DestroyBank(SNDBankData *bank)
{
    SNDWaveArcLink *link_slot;
    s32 slot_idx;
    SND_BeginSleep();
    link_slot = bank->wave_arc_link;
    for (slot_idx = 0; slot_idx < SND_BANK_WAVEARC_SLOTS; slot_idx++, link_slot++) {
        SNDWaveArc *wave_arc = bank->wave_arc_link[slot_idx].wave_arc;
        if (wave_arc) {
            SNDWaveArcLink *prev_link = wave_arc->top_link;
            if (link_slot == prev_link) {
                wave_arc->top_link = bank->wave_arc_link[slot_idx].next;
                DC_StoreRange(wave_arc, SND_WAVEARC_CACHE_BYTES);
            } else {
                if (prev_link) {
                    for (;;) {
                        SNDWaveArcLink *next_link = prev_link->next;
                        if (link_slot == next_link)
                            break;
                        prev_link = next_link;
                        if (!next_link)
                            break;
                    }
                }
                prev_link->next = bank->wave_arc_link[slot_idx].next;
                DC_StoreRange(prev_link, SND_WAVEARC_LINK_CACHE_BYTES);
            }
        }
    }
    return SND_EndSleep();
}
