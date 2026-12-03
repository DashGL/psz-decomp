// FUN_020cb68c - readable. matched: src/arm9/FUN_020cb68c.c
/* Parse a framed \m\...\len\...\msg\ peer message from the peer input buffer. */
#include "psz_upper_v7.h"

s32 Gpi_ReadMessageFromPeer(s32 unused_conn, GpiBuffer *in_buf, char **out_msg, s32 *out_type, s32 *out_len)
{
    char val_buf[0x10];
    *out_msg = 0;
    if (in_buf->length >= 5) {
        char *newline_ptr = Upper7_StrChr(in_buf->data, '\n');
        if (newline_ptr) {
            s32 payload_len;
            if (crt_memcmp(newline_ptr - 5, g_GpiPeerTagMsg, 5))
                return GP_ERR_NETWORK;
            *newline_ptr = 0;
            if (!Gpi_GetKeyValue(in_buf->data, g_GpiPeerTagM, val_buf, sizeof(val_buf)))
                return GP_ERR_NETWORK;
            *out_type = Upper7_Atoi(val_buf);
            if (!Gpi_GetKeyValue(in_buf->data, g_GpiPeerTagLen, val_buf, sizeof(val_buf)))
                return GP_ERR_NETWORK;
            payload_len = Upper7_Atoi(val_buf);
            if (in_buf->length > (payload_len + 1) + (newline_ptr - in_buf->data)) {
                if (newline_ptr[payload_len + 1])
                    return GP_ERR_NETWORK;
                *out_msg = newline_ptr + 1;
                *out_len = payload_len;
                in_buf->consumed = (payload_len + 1) + (newline_ptr - in_buf->data) + 1;
            } else
                *newline_ptr = '\n';
        }
        return GP_ERR_OK;
    }
    return GP_ERR_OK;
}
