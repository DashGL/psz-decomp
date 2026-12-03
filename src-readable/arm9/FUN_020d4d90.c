// FUN_020d4d90 - readable. matched: src/arm9/FUN_020d4d90.c
/* Store the user-data word at offset +0x20 of a GT2 socket structure. */
#include "psz_upper_v1.h"

void Gti2_SetSocketUserData(Gt2Socket *sock, s32 user_data)
{
    sock->user_data = user_data;
}
