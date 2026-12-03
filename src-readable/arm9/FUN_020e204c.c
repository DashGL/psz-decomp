// FUN_020e204c - readable. matched: src/arm9/FUN_020e204c.c
/* Dispatch a DWC NAS authentication request with the default auth callback and mode. */
#include "psz_upper_v4.h"

s32 DwcLogin_StartAuthRequest(const void *request, const void *config)
{
    return Upper4_DwcLogin_SendAuthReq(request, config, Upper4_DwcLogin_AuthCallback, DWC_LOGIN_AUTH_MODE_DEFAULT);
}
