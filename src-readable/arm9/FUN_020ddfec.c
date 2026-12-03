// FUN_020ddfec - readable. matched: src/arm9/FUN_020ddfec.c
/* Parse the NAS HTTP authentication response headers and body fields into the global DWC auth result. */
#include "psz_upper_v9.h"

s32 DwcAuth_ParseHttpResponse(void)
{
    char *parse_end = 0;
    DwcAuthWork *work;
    s32 return_cd;
    s32 http_status;
    parse_end = DwcHttp_GetHeaderValue(g_DwcAuthGlobal.work->http, g_DwcAuthHdrDate);
    if (parse_end)
        DwcAuth_ParseHttpDate(parse_end);
    g_DwcAuthErrno = 0;
    parse_end = 0;
    http_status = Upper9_Atoi(DwcHttp_GetHeaderValue(g_DwcAuthGlobal.work->http, g_DwcAuthHdrHttpResult));
    if (g_DwcAuthErrno == DWC_AUTH_ERRNO_ERANGE) {
        g_DwcAuthGlobal.work->result.return_code = DWC_AUTH_ERR_PARSE_CODE;
        return DWC_AUTH_ERR_HTTP_PARSE;
    }
    if (http_status != DWC_AUTH_HTTP_OK) {
        g_DwcAuthGlobal.work->result.return_code = UPPER9_TO_U32(http_status) + DWC_AUTH_HTTP_ERR_BASE;
        return DWC_AUTH_ERR_HTTP_STATUS;
    }
    work = g_DwcAuthGlobal.work;
    if (DwcHttp_GetBodyValue(work->http, g_DwcAuthHdrReturnCd, work->result.returncd_str, sizeof(work->result.returncd_str)) <= 0) {
        g_DwcAuthGlobal.work->result.return_code = DWC_AUTH_ERR_PARSE_CODE;
        return DWC_AUTH_ERR_NO_RETURNCD;
    }
    return_cd = Upper9_StrTol(g_DwcAuthGlobal.work->result.returncd_str, &parse_end, 10);
    work = g_DwcAuthGlobal.work;
    if (parse_end != work->result.returncd_str + Upper9_StrLen(work->result.returncd_str)) {
        work->result.return_code = DWC_AUTH_ERR_PARSE_CODE;
        return DWC_AUTH_ERR_HTTP_PARSE;
    }
    work->result.return_code = UPPER9_TO_U32(return_cd) + DWC_AUTH_ERR_BASE;
    if (return_cd < 100) {
        g_DwcAuthGlobal.work->result.token_str[0] = 0;
        g_DwcAuthGlobal.work->result.locator_str[0] = 0;
        g_DwcAuthGlobal.work->result.challenge_str[0] = 0;
        g_DwcAuthGlobal.work->result.datetime_str[0] = 0;
        g_DwcAuthGlobal.work->result.cookie_str[0] = 0;
        work = g_DwcAuthGlobal.work;
        DwcHttp_GetBodyValue(work->http, g_DwcAuthHdrToken, work->result.token_str, sizeof(work->result.token_str));
        work = g_DwcAuthGlobal.work;
        DwcHttp_GetBodyValue(work->http, g_DwcAuthHdrLocator, work->result.locator_str, sizeof(work->result.locator_str));
        work = g_DwcAuthGlobal.work;
        DwcHttp_GetBodyValue(work->http, g_DwcAuthHdrChallenge, work->result.challenge_str, sizeof(work->result.challenge_str));
        work = g_DwcAuthGlobal.work;
        DwcHttp_GetBodyValue(work->http, g_DwcAuthHdrDatetime, work->result.datetime_str, sizeof(work->result.datetime_str));
        work = g_DwcAuthGlobal.work;
        DwcHttp_GetCookieValue(work->http, g_DwcAuthHdrSetCookie, work->result.cookie_str, 0x41);
        g_DwcAuthGlobal.work->result.cookie_str[0x2b] = 0;
        if (return_cd != 40)
            g_DwcAuthGlobal.state = 1;
        else
            g_DwcAuthGlobal.state = 2;
    }
    return 0;
}
