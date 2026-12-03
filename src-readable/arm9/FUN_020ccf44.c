// FUN_020ccf44 - readable. matched: src/arm9/FUN_020ccf44.c
/* Parse a GameSpy GP profile-info response into an info cache, update peer signatures/cache, and enqueue the GetInfo callback. */
#include "psz_arm9_final_d.h"

#define FD_GP_INFO_NUM(key, member, fallback) do { \
    if (!FdGp_ValueForKey(message, (key), field_buf, 64)) \
        info.member = (fallback); \
    else \
        info.member = FdCrt_Atoi(field_buf); \
} while (0)

int FdGp_ProcessGetInfo(FdGpConn **conn, FdGpOperation *op, char *message)
{
    char field_buf[64], nick[31], uniquenick[21], email[51], firstname[31], lastname[31], aimname[51];
    FdGpProfile *profile;
    FdGpCallback cb;
    FdGpConn *state = *conn;
    FdGpPeer *peer;
    FdGpGetInfoRespArg *resp;
    int profile_id, status, should_cache;

    if (FdGp_CheckError(conn, message, 1))
        return FD_GP_ERR_SERVER;
    if (crt_memcmp(message, FdGp_TagPiDat, 4))
        FD_GP_FATAL(conn, 1, FdGp_ErrParseInfoDat);
    if (!FdGp_ValueForKey(message, FdGp_KeyInfoPidDat, field_buf, 64))
        FD_GP_FATAL(conn, 1, FdGp_ErrParseInfoDat);
    profile_id = FdCrt_Atoi(field_buf);
    if (profile_id <= 0)
        FdCrt_AssertFail(FdGp_AssertPidPosDat, FdGp_AssertMsgInfoDat, FdGp_AssertFileInfoDat, 346);
    FdGp_FindProfileById(conn, profile_id, &profile);

    {
        FdGpInfoCache info = {0};
        char homepage[76];
        info.nick = nick;
        info.uniquenick = uniquenick;
        info.email = email;
        info.firstname = firstname;
        info.lastname = lastname;
        info.homepage = homepage;
        info.aimname = aimname;

        if (!FdGp_ValueForKey(message, FdGp_KeyNickDat, info.nick, 31))
            info.nick[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyUniqueNickDat, info.uniquenick, 21))
            info.uniquenick[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyEmailDat, info.email, 51))
            info.email[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyFirstNameDat, info.firstname, 31))
            info.firstname[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyLastNameDat, info.lastname, 31))
            info.lastname[0] = 0;
        FD_GP_INFO_NUM(FdGp_KeyIcqUinDat, icquin, -1);
        if (!FdGp_ValueForKey(message, FdGp_KeyHomepageDat, info.homepage, 76))
            info.homepage[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyZipcodeDat, info.zipcode, 11))
            info.zipcode[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyCountryDat, info.countrycode, 3))
            info.countrycode[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyLonDat, field_buf, 64))
            info.longitude = 0;
        else
            info.longitude = FdCrt_DoubleToFloatBits(FdCrt_Atof(field_buf));
        if (!FdGp_ValueForKey(message, FdGp_KeyLatDat, field_buf, 64))
            info.latitude = 0;
        else
            info.latitude = FdCrt_DoubleToFloatBits(FdCrt_Atof(field_buf));
        if (!FdGp_ValueForKey(message, FdGp_KeyPlaceDat, info.place, 128))
            info.place[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyBirthdayDat, field_buf, 64)) {
            info.birthday = 0;
            info.birthmonth = 0;
            info.birthyear = 0;
        } else {
            status = FdGp_ParseBirthday(conn, FdCrt_Atoi(field_buf), &info.birthday, &info.birthmonth, &info.birthyear);
            if (status)
                return status;
        }
        if (!FdGp_ValueForKey(message, FdGp_KeySexDat, field_buf, 64))
            info.sex = 1282;
        else if (field_buf[0] == '0')
            info.sex = 1280;
        else if (field_buf[0] == '1')
            info.sex = 1281;
        else
            info.sex = 1282;
        FD_GP_INFO_NUM(FdGp_KeyPublicMaskDat, publicmask, -1);
        if (!FdGp_ValueForKey(message, FdGp_KeyAimNameDat, info.aimname, 51))
            info.aimname[0] = 0;
        FD_GP_INFO_NUM(FdGp_KeyPicDat, pic, 0);
        FD_GP_INFO_NUM(FdGp_KeyOocDat, ooc, 0);
        FD_GP_INFO_NUM(FdGp_KeyIndDat, ind, 0);
        FD_GP_INFO_NUM(FdGp_KeyIncDat, inc, 0);
        FD_GP_INFO_NUM(FdGp_KeyMarDat, mar, 0);
        FD_GP_INFO_NUM(FdGp_KeyChDat, ch, 0);
        FD_GP_INFO_NUM(FdGp_KeyI1Dat, i1, 0);
        FD_GP_INFO_NUM(FdGp_KeyO1Dat, o1, 0);
        FD_GP_INFO_NUM(FdGp_KeyConDat, con, 0);

        if (!FdGp_ValueForKey(message, FdGp_KeySigDat, field_buf, 64))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseInfoDat);

        should_cache = state->info_caching;
        for (peer = state->peer_list; peer; peer = peer->next) {
            if (peer->profile_id == profile_id && peer->state == 101) {
                if (!profile)
                    profile = FdGp_AddProfile(conn, profile_id);
                peer->state = 102;
                should_cache = 1;
            }
        }
        if (!profile && state->info_caching)
            profile = FdGp_AddProfile(conn, profile_id);
        if (should_cache) {
            FdGs_Free(profile->peer_sig);
            profile->peer_sig = 0;
            profile->peer_sig = FdGs_StrDup(field_buf);
        }
        if (state->info_caching)
            FdGp_CacheInfo(conn, profile, &info);
        cb = op->callback;
        if (cb.func) {
            resp = FdGs_Malloc(sizeof(FdGpGetInfoRespArg));
            if (!resp)
                FD_GP_OOM(conn, FdGp_ErrOomInfoDat);
            FdGp_CopyInfoToResp(&info, resp);
            resp->result = 0;
            resp->profile_id = profile_id;
            status = FdGp_AddCallback(conn, cb, resp, op, 0);
            if (status)
                return status;
        }
        FdGp_RemoveOperation(conn, op);
    }
    return FD_GP_OK;
}
