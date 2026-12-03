// FUN_02028b7c - readable. matched: src/arm9/FUN_02028b7c.c
/* Search the SSL connection's root CA certificate list for an entry whose name matches ca_name. */
#include "psz_nns_arm_v3.h"

s32 *CPSi_SslFindRootCa(CpsSslConnection *ssl, const char *ca_name)
{
    s32 idx = 0;
    s32 **ca_list;
    s32 ca_count = ssl->ca_count;

    if (ca_count > 0) {
        ca_list = ssl->ca_list;
        do {
            s32 *entry = ca_list[idx];
            if (!CRT_StrCmp(NNS3_SSL_CA_NAME(entry), ca_name))
                return entry;
            idx++;
        } while (idx < ca_count);
    }
    return 0;
}
