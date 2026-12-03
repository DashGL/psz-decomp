// FUN_020cfc44 - readable. matched: src/arm9/FUN_020cfc44.c
/* Validate search filters, populate a GameSpy GP profile search request, and submit it for execution. */
#include "psz_game_v10.h"

int GpSearch_FindProfiles(void *conn, const char *nick, const char *uniquenick, const char *email,
                          const char *firstname, const char *lastname, int icquin, int skip,
                          void *blocking, void *cb_fn, int cb_arg)
{
    G10GpSearchReq *req;
    int status;

    if ((!nick || !*nick) &&
        (!email || !*email) &&
        (!firstname || !*firstname) &&
        (!lastname || !*lastname) &&
        !icquin &&
        (!uniquenick || !*uniquenick)) {
        G10_GpSetErrorString(conn, G10_GpErrNoSearchArgs);
        return G10_GP_ERR_BAD_PARAM;
    }
    status = G10_GpSearchAllocReq(conn, &req, 1);
    if (status)
        return status;
    if (!nick)
        req->nick[0] = 0;
    else
        G10_GpCopyStrSafe(req->nick, nick, G10_GP_SEARCH_NICK_MAX);
    if (!uniquenick)
        req->uniquenick[0] = 0;
    else
        G10_GpCopyStrSafe(req->uniquenick, uniquenick, G10_GP_SEARCH_UNIQ_MAX);
    if (!email)
        req->email[0] = 0;
    else
        G10_GpCopyStrSafe(req->email, email, G10_GP_SEARCH_EMAIL_MAX);
    G10_GsStrToLower(req->email);
    if (!firstname)
        req->firstname[0] = 0;
    else
        G10_GpCopyStrSafe(req->firstname, firstname, G10_GP_SEARCH_NICK_MAX);
    if (!lastname)
        req->lastname[0] = 0;
    else
        G10_GpCopyStrSafe(req->lastname, lastname, G10_GP_SEARCH_NICK_MAX);
    req->icquin = icquin;
    if (skip < 0)
        skip = 0;
    req->skip = skip;
    status = G10_GpSearchSubmit(conn, req, blocking, cb_fn, cb_arg);
    if (status)
        return status;
    return G10_GP_RESULT_OK;
}
