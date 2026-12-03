// FUN_020d70d4 - readable. matched: src/arm9/FUN_020d70d4.c
/* Allocate a QR2 client-key slot for a querying sender, enforce per-address limits, and write the key to out_buf. */
#include "psz_upper_v9.h"

s32 Qr2_RegisterClientKey(Qr2Record *qrec, void *out_buf, const NatNegSockAddr *sender)
{
    s32 slot_idx = 0;
    u32 timestamp = Gs_CurrentTime();
    s32 empty_slot = -1;
    s32 dupe_count = 0;

    if ((qrec->query_flags & QR2_FLAG_USE_CLIENT_KEY) == 0) {
        Qr2_BufferAddInt(out_buf, 0);
        return 1;
    }
    for (; slot_idx < QR2_CLIENT_KEY_SLOTS; slot_idx++) {
        if (empty_slot == -1 && !qrec->key_slots[slot_idx].addr.ip)
            empty_slot = slot_idx;
        if (qrec->key_slots[slot_idx].addr.ip == sender->ip &&
            qrec->key_slots[slot_idx].addr.port == sender->port)
            dupe_count++;
    }
    if (dupe_count > QR2_CLIENT_KEY_MAX_DUPES)
        return 0;
    if (empty_slot == -1)
        return 0;
    qrec->key_slots[empty_slot].addr = *sender;
    qrec->key_slots[empty_slot].key = UPPER9_BSWAP32_BYTE(UPPER9_RAND32());
    qrec->key_slots[empty_slot].timestamp = timestamp;
    Qr2_BufferAddInt(out_buf, qrec->key_slots[empty_slot].key);
    return 1;
}
