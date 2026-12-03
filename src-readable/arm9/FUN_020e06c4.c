// FUN_020e06c4 - readable. matched: src/arm9/FUN_020e06c4.c
/* Initialize the DWC Internet control singleton with default parameters. */
#include "psz_upper_v4.h"

void DwcInet_InitDefault(void *work_buf)
{
    Upper4_DwcInet_InitInternal(work_buf, DWC_INET_INIT_KIND_DEFAULT,
                                DWC_INET_INIT_FLAG_DEFAULT, DWC_INET_SSL_PRIORITY_DEFAULT);
}
