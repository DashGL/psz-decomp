// FUN_020c8878 - readable. matched: src/arm9/FUN_020c8878.c
/* Initialize a GP connection when availability check passed and conn_out is non-NULL. */
#include "psz_upper_v2.h"

s32 Gp_Initialize(void *conn_out, s32 product_id, s32 namespace_id, s32 partner_id)
{
    if (g_GsAvailCheckState.status != 1)
        return GP_ERR_PARAM;
    return !conn_out ? GP_ERR_PARAM : Gpi_InitConnection(conn_out, product_id, namespace_id, partner_id);
}
