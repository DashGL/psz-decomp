// FUN_020dca3c - readable. matched: src/arm9/FUN_020dca3c.c
/* Process WM scan results for Nintendo Zone beacons: deduplicate TGIDs, RC4-decrypt payloads, verify CRC-16, and store. */
#include "psz_arm9_final_d.h"

void FdZone_OnScanComplete(FdWmScanEvent *event)
{
    u8 rc4_key[8];
    FdRc4WordCtx cipher;
    u32 idx, dup_idx, duplicate;
    FdZoneScanWork *work;
    FdZoneBeaconRecord *rec;
    u32 calc_crc, stored_crc, slot_idx, signal;

    FdDc_InvalidateRange(FdZone_ScanWorkDat->scan_buf, 1024);
    if (event->err_code == 0 && event->state == 5) {
        for (idx = 0; idx < event->bss_count; ++idx) {
            if (event->bss_desc[idx]->game_info_len != 1 || event->bss_desc[idx]->ggid != 0x857)
                continue;
            duplicate = 0;
            for (dup_idx = 0; dup_idx < FdZone_ScanWorkDat->count; ++dup_idx) {
                if (FdZone_ScanWorkDat->tgids[dup_idx] == event->bss_desc[idx]->tgid) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate == 1)
                continue;
            work = FdZone_ScanWorkDat;
            MI_CpuCopy8(event->bss_desc[idx]->beacon_payload, &work->records[work->write_idx], 0x70);
            MI_CpuCopy8(FdZone_Rc4KeyPrefixDat, rc4_key, 4);
            MI_CpuCopy8(event->bss_desc[idx]->bssid_lo, rc4_key + 4, 4);
            FdRc4Word_Init(&cipher, rc4_key, 8);
            work = FdZone_ScanWorkDat;
            rec = &work->records[work->write_idx];
            FdRc4Word_Crypt(&cipher, rec, 0x70, rec);
            work = FdZone_ScanWorkDat;
            rec = &work->records[work->write_idx];
            FdCrc_Update16(work->crc_table, &work->crc_state, rec, 0x6e);
            calc_crc = FdCrc_Calc16(FdZone_ScanWorkDat->crc_table, rec, 0x6e);
            work = FdZone_ScanWorkDat;
            slot_idx = work->write_idx;
            stored_crc = work->records[slot_idx].crc;
            if (calc_crc != stored_crc && stored_crc) {
                MI_CpuFill8(&work->records[slot_idx], 0, 0x70);
                continue;
            }
            signal = FdZone_RssiToSignal(FD_AS_U8(event->bss_desc[idx]->rssi));
            work->signals[work->write_idx] = signal;
            work = FdZone_ScanWorkDat;
            work->tgids[work->write_idx] = event->bss_desc[idx]->tgid;
            work = FdZone_ScanWorkDat;
            work->write_idx = FD_AS_INT(work->write_idx + 1) % 16;
            work = FdZone_ScanWorkDat;
            work->count += 1;
            work = FdZone_ScanWorkDat;
            if (FD_AS_INT(work->count) > 16)
                work->count = 16;
        }
    }
    FdZone_ScanWorkDat->status = 2;
    if (FdZone_ScanWorkDat->callback)
        FdZone_ScanWorkDat->callback(event);
}
