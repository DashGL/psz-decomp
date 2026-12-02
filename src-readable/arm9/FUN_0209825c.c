// FUN_0209825c - readable. matched: src/arm9/FUN_0209825c.c
/* Validate an NPC member slot and voice event ID, then enqueue the event into the party voice queue. */
#include <psz_ui_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcPartyAi_QueueVoiceEvent(NpcPartySlotBank *bank, s16 member_slot, s16 voice_id, s32 repeat_count)
{
    if (bank->voice_queue) {
        NpcVoiceEventPair event_pair;
        event_pair.slot_idx = member_slot;
        event_pair.event_id = voice_id;
        if (event_pair.isValid()) {
            if (repeat_count <= 0)
                UiV6_NpcVoiceQueuePush(bank->voice_queue, &event_pair);
            else
                UiV6_NpcVoiceQueuePushCount(bank->voice_queue, &event_pair, repeat_count);
        }
    }
}

#ifdef __cplusplus
}
#endif
