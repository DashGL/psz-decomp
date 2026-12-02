// FUN_02072910 - readable. matched: src/arm9/FUN_02072910.c
/* Reset a network record's IDs to invalid and zero its metadata and 64-byte payload. */
#include <psz_gameplay_v3.h>

void NetRecord_Reset(NetRecordTable *owner, NetRecord *rec)
{
    rec->primary_id = NET_RECORD_ID_NONE;
    rec->secondary_id = NET_RECORD_ID_NONE;
    rec->meta_a = 0;
    rec->meta_b = 0;
    Gp3_MemSetZero(rec->payload, 0, NET_RECORD_PAYLOAD_BYTES);
}
