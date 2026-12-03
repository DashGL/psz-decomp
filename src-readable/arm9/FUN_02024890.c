// FUN_02024890 - readable. matched: src/arm9/FUN_02024890.c
/* Write data to the current thread's CPS socket, flushing any pending buffer first. */
#include "psz_nns_arm_v4.h"

s32 CPS_SocWrite(const void *src_buf, s32 byte_len)
{
    CpsSoc4 *cur_soc = g_OsThreadInfo4.current->cps_soc;

    if (cur_soc) {
        if (cur_soc->pending_len) {
            u32 written = CPSi_SocWriteTwoPart(cur_soc->pending_buf, cur_soc->pending_len, src_buf, byte_len);
            u32 prev_pending = cur_soc->pending_len;

            if (written < prev_pending) {
                MSL_MemMove4(cur_soc->pending_buf, cur_soc->pending_buf + written, prev_pending - written);
                cur_soc->pending_len -= written;
                return 0;
            } else {
                cur_soc->pending_len = 0;
                return written - prev_pending;
            }
        } else
            return CPSi_SocWriteTwoPart(src_buf, byte_len, 0, 0);
    }
    return 0;
}
