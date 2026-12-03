// FUN_020cd4b0 - readable. matched: src/arm9/FUN_020cd4b0.c
/* Emit pending \updatepro\ and \updateui\ profile modification buffers to the GP output stream. */
#include "psz_upper_v7.h"

s32 Gpi_FlushProfileUpdates(GpiConnection **conn_ptr, GpiBuffer *out_buf)
{
    GpiConnection *conn = *conn_ptr;
    if (conn->update_pro_buf.length > 0) {
        Gpi_AppendString(conn_ptr, out_buf, g_GpiCmdUpdatePro);
        Gpi_AppendInt(conn_ptr, out_buf, conn->sess_key);
        Gpi_AppendString(conn_ptr, out_buf, conn->update_pro_buf.data);
        Gpi_AppendString(conn_ptr, out_buf, g_GpiKeyPartnerId);
        Gpi_AppendInt(conn_ptr, out_buf, conn->partner_id);
        Gpi_AppendString(conn_ptr, out_buf, g_GpiKeyFinalInfo);
        conn->update_pro_buf.length = 0;
    }
    if (conn->update_ui_buf.length > 0) {
        Gpi_AppendString(conn_ptr, out_buf, g_GpiCmdUpdateUi);
        Gpi_AppendInt(conn_ptr, out_buf, conn->sess_key);
        Gpi_AppendString(conn_ptr, out_buf, conn->update_ui_buf.data);
        Gpi_AppendString(conn_ptr, out_buf, g_GpiKeyFinalInfo);
        conn->update_ui_buf.length = 0;
    }
    return GP_ERR_OK;
}
