// FUN_020d34f4 - readable. matched: src/arm9/FUN_020d34f4.c
/* Attach an application user-data word to a GT2 socket. */
#include "psz_upper_v1.h"

void Gt2_SetSocketData(Gt2Socket *sock, s32 user_data)
{
    Gti2_SetSocketUserData(sock, user_data);
}
