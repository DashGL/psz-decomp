// FUN_020d34b0 - readable. matched: src/arm9/FUN_020d34b0.c
/* Create a GT2 socket with default flags using the caller's address and buffer sizes. */
#include "psz_upper_v3.h"

u32 Gt2_CreateSocket(void *out_sock, const char *local_addr, u32 recv_size, u32 send_size, u32 user_data)
{
    return Gti2_CreateSocketInternal(out_sock, local_addr, recv_size, send_size, user_data, 0);
}
