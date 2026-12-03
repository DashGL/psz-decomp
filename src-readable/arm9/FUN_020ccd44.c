// FUN_020ccd44 - readable. matched: src/arm9/FUN_020ccd44.c
/* Expand a compact cached GameSpy GP profile record into a flat 0x204-byte callback info structure. */
#include "psz_game_v10.h"

void GpProfile_ExpandCachedInfo(const void *src_raw, void *dst_raw)
{
    const G10GpCachedProfile *src = src_raw;
    G10GpExpandedInfo *dst = dst_raw;

    if (src->nick)
        G10_GpCopyStrSafe(dst->nick, src->nick, 31);
    else
        dst->nick[0] = 0;
    if (src->uniquenick)
        G10_GpCopyStrSafe(dst->uniquenick, src->uniquenick, 21);
    else
        dst->uniquenick[0] = 0;
    if (src->email)
        G10_GpCopyStrSafe(dst->email, src->email, 51);
    else
        dst->email[0] = 0;
    if (src->firstname)
        G10_GpCopyStrSafe(dst->firstname, src->firstname, 31);
    else
        dst->firstname[0] = 0;
    if (src->lastname)
        G10_GpCopyStrSafe(dst->lastname, src->lastname, 31);
    else
        dst->lastname[0] = 0;
    if (src->homepage)
        G10_GpCopyStrSafe(dst->homepage, src->homepage, 76);
    else
        dst->homepage[0] = 0;
    dst->icquin = src->icquin;
    G10_GpCopyStrSafe(dst->zipcode, src->zipcode, 11);
    G10_GpCopyStrSafe(dst->countrycode, src->countrycode, 3);
    dst->longitude = src->longitude;
    dst->latitude = src->latitude;
    if (src->place)
        G10_GpCopyStrSafe(dst->place, src->place, 128);
    else
        dst->place[0] = 0;
    dst->birthday = src->birthday;
    dst->birthmonth = src->birthmonth;
    dst->birthyear = src->birthyear;
    dst->sex = src->sex;
    dst->publicmask = src->publicmask;
    if (src->aimname)
        G10_GpCopyStrSafe(dst->aimname, src->aimname, 51);
    else
        dst->aimname[0] = 0;
    dst->icquin = src->icquin;
    dst->longitude = src->longitude;
    dst->latitude = src->latitude;
    dst->birthday = src->birthday;
    dst->birthmonth = src->birthmonth;
    dst->birthyear = src->birthyear;
    dst->sex = src->sex;
    dst->publicmask = src->publicmask;
    dst->pic = src->pic;
    dst->occupationid = src->occupationid;
    dst->industryid = src->industryid;
    dst->incomeid = src->incomeid;
    dst->marriedid = src->marriedid;
    dst->connectionid = src->connectionid;
    dst->zipcode_ext = src->zipcode_ext;
    dst->reserved_1fc = src->reserved_e8;
    dst->reserved_200 = src->reserved_ec;
}
