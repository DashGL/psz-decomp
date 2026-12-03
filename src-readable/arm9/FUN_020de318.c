// FUN_020de318 - readable. matched: src/arm9/FUN_020de318.c
/* Populate a 148-byte DWC NAS authentication profile packet from console identity, ROM header, MAC, owner info, RTC, and AP. */
#include "psz_arm9_final_d.h"

int FdDwcAuth_BuildProfilePacket(u8 *out, const FdDwcIdentity *identity)
{
    u8 mac[6], owner_info[84], *ap_ptr;
    int rtc_date[4], rtc_time[3], idx;
    OSIntrMode saved_intr;
    u32 ap_type;
    u16 ssid_len;

    MI_CpuFill8(out, 0, 148);
    if (identity->primary_id)
        OS_SNPrintf(FD_AS_CHAR_PTR(out), 14, FdDwcAuth_FmtId13Dat, identity->primary_id);
    else
        OS_SNPrintf(FD_AS_CHAR_PTR(out), 14, FdDwcAuth_FmtId13Dat, identity->backup_id);
    OS_SNPrintf(FD_AS_CHAR_PTR(out + 14), 7, FdDwcAuth_FmtSubIdDat, identity->sub_id);
    if (!FdRom_GameCodeDat[0])
        FdOs_InitTickOrRom();
    MI_CpuCopy8(FdRom_GameCodeDat, out + 21, 4);
    if (!FdRom_MakerCodeDat[0])
        FdOs_InitTickOrRom();
    MI_CpuCopy8(FdRom_MakerCodeDat, out + 26, 2);
    out[29] = '0';
    FdOs_GetMacAddress(mac);
    {
        u8 *src, *dst;
        for (idx = 0, src = mac, dst = out + 31; idx < 6; idx++) {
            FdCrt_Sprintf(FD_AS_CHAR_PTR(dst), FdDwcAuth_FmtHex2Dat, *src);
            src++;
            dst += 2;
        }
    }
    FdOs_GetOwnerInfo(owner_info);
    if (owner_info[0] >= 8)
        owner_info[0] = 1;
    OS_SNPrintf(FD_AS_CHAR_PTR(out + 44), 3, FdDwcAuth_FmtHex2Dat, owner_info[0]);
    MI_CpuCopy8(owner_info + 4, out + 126, 20);
    OS_SNPrintf(FD_AS_CHAR_PTR(out + 47), 5, FdDwcAuth_FmtBirthDat, owner_info[2], owner_info[3]);
    if (FdRtc_GetDateTime(rtc_date, rtc_time))
        return 0;
    OS_SNPrintf(FD_AS_CHAR_PTR(out + 52), 13, FdDwcAuth_FmtRtcDat,
                rtc_date[0], rtc_date[1], rtc_date[2], rtc_time[0], rtc_time[1], rtc_time[2]);
    saved_intr = OS_DisableInterrupts();
    ap_ptr = FdWcm_GetApMac();
    FdDc_InvalidateRange(ap_ptr, 6);
    if (!ap_ptr) {
        OS_RestoreInterrupts(saved_intr);
        return 0;
    }
    {
        u8 *dst;
        for (idx = 0, dst = out + 65; idx < 6; idx++, dst += 2)
            FdCrt_Sprintf(FD_AS_CHAR_PTR(dst), FdDwcAuth_FmtHex2Dat, ap_ptr[idx]);
    }
    ap_type = FdDwcAc_GetApType();
    if (ap_type == 255 || ap_type > 99)
        ap_type = 99;
    OS_SNPrintf(FD_AS_CHAR_PTR(out + 111), 14, FdDwcAuth_FmtApTypeDat, ap_type);
    ap_ptr = FdWcm_GetApSsid(&ssid_len);
    FdDc_InvalidateRange(ap_ptr, 32);
    if (!ap_ptr) {
        OS_RestoreInterrupts(saved_intr);
        return 0;
    }
    MI_CpuCopy8(ap_ptr, out + 78, 32);
    FdDwcAc_GetApMacString(out + 114);
    OS_RestoreInterrupts(saved_intr);
    return 1;
}
