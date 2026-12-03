// FUN_020d6a94 - readable. matched: src/arm9/FUN_020d6a94.c
/* Parse a hex IP/port string from master, updating the QR2 public address and firing callback on change. */
#include "psz_upper_v8.h"

void Qr2_HandlePublicAddress(Qr2Rec *rec, const char *addr_hex)
{
    u32 parsed_ip;
    u32 parsed_port;
    Upper8_Sscanf2(addr_hex, g_Qr2PublicAddrFmt, &parsed_ip, &parsed_port);
    u32 raw_ip = parsed_ip;
    u16 pub_port = UPPER8_TO_U16(parsed_port);
    u32 swapped_ip = UPPER8_BSWAP32_U32(raw_ip);
    parsed_ip = swapped_ip;
    if (swapped_ip && pub_port) {
        if (rec->public_ip != swapped_ip || rec->public_port != pub_port) {
            rec->public_ip = swapped_ip;
            rec->public_port = pub_port;
            rec->public_addr_cb(parsed_ip, pub_port, rec->user_data);
        }
    }
}
