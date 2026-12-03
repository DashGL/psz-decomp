// FUN_020cd8cc - readable. matched: src/arm9/FUN_020cd8cc.c
/* Validate and update a local GameSpy GP profile or user metadata string field by field identifier. */
#include "psz_arm9_final_d.h"

static inline int fd_ascii_toupper(int ch)
{
    return (ch < 0 || ch >= 128) ? ch : FdGp_UpperTableDat[ch];
}

int FdGp_SetInfoString(FdGpConn **conn, u32 field_id, const char *val)
{
    char buf[256], encoded_pw[45];
    FdGpConn *state = *conn;
    char sex_ch;

    if (!val)
        FD_GP_PARAM_ERR(conn, FdGp_ErrEmptyInfoValDat);

    switch (field_id) {
    case 0x700:
        if (val[0] == '\0')
            FD_GP_PARAM_ERR(conn, FdGp_ErrEmptyInfoValDat);
        FdGp_StrCopyTrunc(buf, val, 31);
        FdGp_StrCopyTrunc(state->nick, buf, 31);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyNickDat, buf));
        break;
    case 0x701:
        if (val[0] == '\0')
            FD_GP_PARAM_ERR(conn, FdGp_ErrEmptyInfoValDat);
        FdGp_StrCopyTrunc(buf, val, 21);
        FdGp_StrCopyTrunc(state->uniquenick, buf, 21);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyUniqueNickDat, buf));
        break;
    case 0x702:
        if (val[0] == '\0')
            FD_GP_PARAM_ERR(conn, FdGp_ErrEmptyInfoValDat);
        FdGp_StrCopyTrunc(buf, val, 51);
        FdGs_StrToLower(buf);
        FdGp_StrCopyTrunc(state->email, buf, 51);
        FD_GP_CHECK(FdGp_SetUserInfoStr(conn, FdGp_KeyEmailDat, buf));
        break;
    case 0x703:
        if (val[0] == '\0')
            FD_GP_PARAM_ERR(conn, FdGp_ErrEmptyInfoValDat);
        FdGp_StrCopyTrunc(buf, val, 31);
        FdGp_StrCopyTrunc(state->password, buf, 31);
        FdGp_EncodePassword(state->password, encoded_pw);
        FD_GP_CHECK(FdGp_SetUserInfoStr(conn, FdGp_KeyPasswordEncDat, encoded_pw));
        break;
    case 0x704:
        FdGp_StrCopyTrunc(buf, val, 31);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyFirstNameDat, buf));
        break;
    case 0x705:
        FdGp_StrCopyTrunc(buf, val, 31);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyLastNameDat, buf));
        break;
    case 0x707:
        FdGp_StrCopyTrunc(buf, val, 76);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyHomepageDat, buf));
        break;
    case 0x708:
        FdGp_StrCopyTrunc(buf, val, 11);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyZipcodeDat, buf));
        break;
    case 0x709:
        if (FdCrt_StrLen(val) != 2)
            FD_GP_PARAM_ERR(conn, FdGp_ErrBadCountryLenDat);
        FdGp_StrCopyTrunc(buf, val, 3);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyCountryDat, buf));
        break;
    case 0x70b:
        sex_ch = FD_AS_CHAR(fd_ascii_toupper(FD_AS_INT(FD_AS_S8(val[0]))));
        if (sex_ch == 'M')
            __memcpy(buf, FdGp_SexMaleStrDat, 2);
        else if (sex_ch == 'F')
            __memcpy(buf, FdGp_SexFemaleStrDat, 2);
        else
            __memcpy(buf, FdGp_SexPatStrDat, 2);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeySexDat, buf));
        break;
    case 0x706:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyIcqUinDat, buf));
        break;
    case 0x70d:
        FD_GP_CHECK(FdGp_SetInfoInt(conn, 0x70d, FdCrt_Atoi(val)));
        break;
    case 0x70e:
        FD_GP_CHECK(FdGp_SetInfoInt(conn, 0x70e, FdCrt_Atoi(val)));
        break;
    case 0x70f:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyBirthMonthDat, buf));
        break;
    case 0x710:
        FD_GP_CHECK(FdGp_SetInfoInt(conn, 0x710, FdCrt_Atoi(val)));
        break;
    case 0x711:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyBirthYearDat, buf));
        break;
    case 0x712:
        FD_GP_CHECK(FdGp_SetInfoInt(conn, 0x712, FdCrt_Atoi(val)));
        break;
    case 0x714:
        FD_GP_CHECK(FdGp_SetInfoInt(conn, 0x714, FdCrt_Atoi(val)));
        break;
    case 0x715:
        FD_GP_CHECK(FdGp_SetInfoInt(conn, 0x715, FdCrt_Atoi(val)));
        break;
    case 0x716:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyLatLonStrDat, buf));
        break;
    case 0x717:
        FdGp_StrCopyTrunc(buf, val, 51);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyAimNameDat, buf));
        break;
    case 0x718:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyPicDat, buf));
        break;
    case 0x719:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyOocDat, buf));
        break;
    case 0x71a:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyIndDat, buf));
        break;
    case 0x71b:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyIncDat, buf));
        break;
    case 0x71c:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyMarDat, buf));
        break;
    case 0x71d:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyChDat, buf));
        break;
    case 0x71e:
        FdGp_StrCopyTrunc(buf, val, 256);
        FD_GP_CHECK(FdGp_SetProfileInfoStr(conn, FdGp_KeyI1Dat, buf));
        break;
    default:
        FD_GP_PARAM_ERR(conn, FdGp_ErrBadInfoFieldDat);
    }

    return FD_GP_OK;
}
