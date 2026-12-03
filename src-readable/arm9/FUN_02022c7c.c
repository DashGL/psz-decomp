// FUN_02022c7c - readable. matched: src/arm9/FUN_02022c7c.c
/* Parse TCP header options to extract peer MSS, defaulting to 536 bytes. */
#include "psz_nns_arm_v3.h"

void CPSi_ParseTcpOptions(const u8 *tcp_hdr, CpsSoc *soc)
{
    s32 opt_left;
    const u8 *cursor;

    soc->mss = CPS_TCP_DEFAULT_MSS;
    opt_left = (NNS3_S32(tcp_hdr[12] & 0xf0) / 4) - CPS_TCP_HDR_MIN_LEN;
    cursor = tcp_hdr + CPS_TCP_HDR_MIN_LEN;
    while (opt_left--) {
        u8 opt_kind = *cursor++;
        if (opt_kind == CPS_TCP_OPT_EOL)
            return;
        if (opt_kind == CPS_TCP_OPT_NOP)
            continue;
        if (opt_kind == CPS_TCP_OPT_MSS) {
            u16 mss = NNS3_U16((cursor[1] << 8) | cursor[2]);
            cursor += 3;
            opt_left -= 3;
            soc->mss = mss;
        } else {
            s32 skip_len = *cursor - 1;
            opt_left -= skip_len;
            cursor += skip_len;
        }
    }
}
