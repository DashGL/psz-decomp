// FUN_02028bc8 - readable. matched: src/arm9/FUN_02028bc8.c
/* Decode an ASN.1 DER definite length from cursor and advance cursor; returns 0xffffffff on overflow. */
#include "psz_nns_arm_v3.h"

u32 CPSi_Asn1ReadLength(const u8 **cursor)
{
    const u8 *ptr = *cursor;
    u32 length = *ptr++;

    if (length & CPS_ASN1_LEN_LONG_BIT) {
        u32 octets = length & CPS_ASN1_LEN_COUNT_MASK;
        length = 0;
        while (octets--) {
            if (length & CPS_ASN1_LEN_OVERFLOW_MASK)
                return CPS_ASN1_LEN_INVALID;
            length = (length << 8) + *ptr++;
        }
    }
    *cursor = ptr;
    return length;
}
