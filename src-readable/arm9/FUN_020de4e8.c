// FUN_020de4e8 - readable. matched: src/arm9/FUN_020de4e8.c
/* Append all NAS device identity POST fields and HTTP User-Agent/GameCD headers to the auth request. */
#include "psz_upper_v9.h"

s32 DwcAuth_AppendDeviceFields(DwcHttpWork *http, const DwcAuthDeviceRecord *rec, s32 include_ssid)
{
    char ver_str[DWC_AUTH_VER_BUF_SIZE];
    Upper9_OsSNPrintf(ver_str, DWC_AUTH_VER_BUF_SIZE, g_DwcAuthSdkVerFmt, DWC_AUTH_SDK_VER_MAJOR, DWC_AUTH_SDK_VER_MINOR);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeySdkVer, ver_str);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyUserId, rec->userid);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyPasswd, rec->passwd);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyBssid, rec->bssid);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyApInfo, rec->apinfo);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyGameCd, rec->gamecd);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyMakerCd, rec->makercd);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyUnitCd, rec->unitcd);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyMacAdr, rec->macadr);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyLang, rec->lang);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyBirth, rec->birth);
    UPPER9_DWC_POST_FIELD(http, g_DwcAuthKeyDevTime, rec->devtime);
    if (DwcHttp_AddPostBase64Item(http, g_DwcAuthKeyDevName, rec->devname, Upper9_WcsLen(rec->devname) * 2))
        return 0;
    if (include_ssid == 1 && DwcHttp_AddPostBase64Item(http, g_DwcAuthKeySsid, rec->ssid, Upper9_StrLen(rec->ssid)))
        return 0;
    Upper9_OsSNPrintf(ver_str, DWC_AUTH_VER_BUF_SIZE, g_DwcAuthUserAgentFmt, DWC_AUTH_SDK_VER_MAJOR, DWC_AUTH_SDK_VER_MINOR);
    if (DwcHttp_AddHeaderItem(http, g_DwcAuthHdrUserAgent, ver_str))
        return 0;
    return DwcHttp_AddHeaderItem(http, g_DwcAuthHdrGameCd, rec->gamecd) == 0;
}
