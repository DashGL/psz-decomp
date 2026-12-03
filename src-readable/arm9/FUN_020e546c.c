// FUN_020e546c - readable. matched: src/arm9/FUN_020e546c.c
/* Initialize a matchmaking session, install callbacks, and register QR2 key names. */
#include "psz_upper_v6.h"

void DwcMatch_InitSession(s32 match_type, s32 target_clients, s32 match_cb, s32 match_param)
{
    Upper6_DwcMatch_ResetPeerList(0);
    Upper6_DwcMatch_GetCtrl()->match_type = UPPER6_TO_U8(match_type);
    Upper6_DwcMatch_GetCtrl()->target_clients = UPPER6_TO_U8(target_clients);
    Upper6_DwcMatch_GetCtrl()->match_cb = UPPER6_TO_VOIDPTR(match_cb);
    Upper6_DwcMatch_GetCtrl()->match_cb_param = match_param;
    Upper6_DwcMatch_GetCtrl()->qr2_retry_count = 0;
    Upper6_DwcMatch_GetCtrl()->peer_aids[0] = 0;
    Upper6_Qr2_RegisterKeyName(DWC_QR2_KEY_PID, g_DwcKeyPid);
    Upper6_Qr2_RegisterKeyName(DWC_QR2_KEY_MATCH_TYPE, g_DwcKeyMatchType);
    Upper6_Qr2_RegisterKeyName(DWC_QR2_KEY_RESERVED, g_DwcKeyReserved);
    Upper6_Qr2_RegisterKeyName(DWC_QR2_KEY_MATCH_VER, g_DwcKeyProtoVer);
    Upper6_Qr2_RegisterKeyName(DWC_QR2_KEY_EVAL, g_DwcKeyEval);
}
