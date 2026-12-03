// FUN_020e9984 - readable. matched: src/arm9/FUN_020e9984.c
/* Populate a DWC transport packet header with magic 'DT', header type, and payload size. */
#include "psz_upper_v4.h"

char *DwcTransport_InitPacketHeader(DwcTransportHeader *header, u16 header_type, u32 payload_size)
{
    char *magic_dst = crt_strncpy(header->magic, g_DwcTransportMagic, DWC_TRANSPORT_HDR_MAGIC_LEN);
    header->header_type = header_type;
    header->payload_size = payload_size;
    return magic_dst;
}
