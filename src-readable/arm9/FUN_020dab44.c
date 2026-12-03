// FUN_020dab44 - readable. matched: src/arm9/FUN_020dab44.c
/* Copy a 240-byte DWC AP configuration into the 256-byte-strided AP table slot. */
#include "psz_upper_v3.h"

void DwcAc_CopyApConfigSlot(s32 slot_index, const void *src_buf)
{
    Upper_MiCpuCopy32(src_buf, UPPER_AC_SLOT_PTR(DwcAc_GetSubBuffer(DWC_AC_SUBBUF_AP_CONFIG), slot_index), DWC_AC_AP_SLOT_COPY_LEN);
}
