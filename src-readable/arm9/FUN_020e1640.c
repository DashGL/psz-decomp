// FUN_020e1640 - readable. matched: src/arm9/FUN_020e1640.c
/* Zero both the DWC connection pointer table and connection info table. */
#include "psz_upper_v4.h"

void DwcConn_ClearTables(void)
{
    UPPER4_CPU_CLEAR32(0, g_DwcConnTable, DWC_CONN_TABLE_BYTES);
    UPPER4_CPU_CLEAR32(0, g_DwcConnInfoTable, DWC_CONN_INFO_TABLE_BYTES);
}
