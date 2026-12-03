// FUN_020cd5c4 - readable. matched: src/arm9/FUN_020cd5c4.c
//
// Updates an integer-valued GameSpy GP user profile info field (such as
// zip code, sex enum, ICQ UIN, hardware telemetry, or profile metadata) by
// validating, scaling where needed, formatting to decimal, and dispatching
// to the string or bit-field setter.

#include "psz_game_v10.h"

int GpProfile_SetInfoFieldInt(void *conn, u32 field, int value)
{
    char number[16];

    switch (field) {
    case 0x708:
        if (value < 0) {
            G10_GpSetErrorString(conn, G10_GpErrInvalidZipCode);
            return 2;
        }
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyZipCode, number));
        break;
    case 0x70b:
        switch (value) {
        case 0x500:
            G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeySex, G10_GpValSexMale));
            break;
        case 0x501:
            G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeySex, G10_GpValSexFemale));
            break;
        case 0x502:
            G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeySex, G10_GpValSexPat));
            break;
        default:
            G10_GpSetErrorString(conn, G10_GpErrInvalidSex);
            return 2;
        }
        break;
    case 0x706:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyIcqUin, number));
        break;
    case 0x70c:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoBitField(conn, G10_GpKeyCpuBrandId, number));
        break;
    case 0x70d:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoBitField(conn, G10_GpKeyCpuSpeed, number));
        break;
    case 0x70e:
        G10_Sprintf(number, G10_GpFmtDecimal, value / 16);
        G10_GP_CHECK_RET(G10_GpSetInfoBitField(conn, G10_GpKeyMemory, number));
        break;
    case 0x710:
        G10_Sprintf(number, G10_GpFmtDecimal, value / 4);
        G10_GP_CHECK_RET(G10_GpSetInfoBitField(conn, G10_GpKeyVideoCard1Ram, number));
        break;
    case 0x712:
        G10_Sprintf(number, G10_GpFmtDecimal, value / 4);
        G10_GP_CHECK_RET(G10_GpSetInfoBitField(conn, G10_GpKeyVideoCard2Ram, number));
        break;
    case 0x713:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoBitField(conn, G10_GpKeyConnectionId, number));
        break;
    case 0x714:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoBitField(conn, G10_GpKeyConnectionSpeed, number));
        break;
    case 0x715:
        if (value)
            value = 1;
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoBitField(conn, G10_GpKeyHasNetwork, number));
        break;
    case 0x718:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyPic, number));
        break;
    case 0x719:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyOcc, number));
        break;
    case 0x71a:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyInd, number));
        break;
    case 0x71b:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyInc, number));
        break;
    case 0x71c:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyMar, number));
        break;
    case 0x71d:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyChc, number));
        break;
    case 0x71e:
        G10_Sprintf(number, G10_GpFmtDecimal, value);
        G10_GP_CHECK_RET(G10_GpSetInfoStrField(conn, G10_GpKeyI1, number));
        break;
    default:
        G10_GpSetErrorString(conn, G10_GpErrInvalidInfo);
        return 2;
    }
    return 0;
}
