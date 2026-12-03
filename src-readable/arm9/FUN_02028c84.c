// FUN_02028c84 - readable. matched: src/arm9/FUN_02028c84.c
/* Parse an ASN.1 UTCTime or GeneralizedTime prefix into packed (year<<16)|(month<<8)|day. */
#include "psz_nns_arm_v3.h"

u32 CPSi_Asn1ParseTimeYmd(const u8 *time_str, s32 asn1_tag)
{
    u32 year = NNS3_ASN1_TWO_DIGITS(time_str[0], time_str[1]);

    time_str += 2;
    if (asn1_tag == CPS_ASN1_TAG_UTCTIME)
        year = (year < 50) ? (year + 2000) : (year + 1900);
    else {
        year = year * 100 + NNS3_ASN1_TWO_DIGITS(time_str[0], time_str[1]);
        time_str += 2;
    }
    return (year << 16) +
           (NNS3_ASN1_TWO_DIGITS(time_str[0], time_str[1]) << 8) +
           NNS3_ASN1_TWO_DIGITS(time_str[2], time_str[3]);
}
