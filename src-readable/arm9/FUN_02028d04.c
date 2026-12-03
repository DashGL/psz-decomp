// FUN_02028d04 - readable. matched: src/arm9/FUN_02028d04.c
/* Recursively parse an ASN.1 DER X.509 certificate element to extract public key, DN, validity, and signature. */
#include "psz_arm9_final_a.h"

int FaX509_ParseAsn1Element(FaX509CertCtx *cert, const u8 **cursor, u32 depth, u32 ordinal, u32 mode)
{
    const u8 *pos = *cursor;
    const u8 *end_pos;
    u32 tag = *pos++;
    int elem_len = FaX509_ReadDerLength(&pos);
    int child_idx;
    u32 parsed_date;

    if (elem_len < 0 || elem_len > 2000)
        return 1;

    switch (tag & 31) {
    case 2:
        if (cert->reading_pubkey) {
            if (!ordinal) {
                while (!*pos) {
                    pos++;
                    elem_len--;
                }
                switch (mode) {
                case 0:
                    if (elem_len <= 256) {
                        MI_CpuCopy8(pos, cert->pub_mod_buf, FA_U32(elem_len));
                        cert->pub_mod_len = elem_len;
                    }
                    break;
                case 2:
                    cert->ca_mod_len = elem_len;
                    cert->ca_mod_ptr = FA_U32(pos);
                    break;
                }
            } else if (ordinal == 1) {
                while (!*pos) {
                    pos++;
                    elem_len--;
                }
                switch (mode) {
                case 0:
                    if (elem_len <= 8) {
                        MI_CpuCopy8(pos, cert->pub_exp_buf, FA_U32(elem_len));
                        cert->pub_exp_len = elem_len;
                    }
                    break;
                case 2:
                    cert->ca_exp_len = elem_len;
                    cert->ca_exp_ptr = FA_U32(pos);
                    break;
                }
            }
        }
        pos += elem_len;
        break;
    case 3:
        if (depth == 1 && mode != 2) {
            cert->sig_ptr = FA_U32(pos + 1);
            cert->sig_len = elem_len - 1;
        }
        if (cert->reading_pubkey) {
            pos++;
            if (FaX509_ParseAsn1Element(cert, &pos, depth, 0, mode))
                return 1;
            cert->reading_pubkey = 0;
        } else
            pos += elem_len;
        break;
    case 6: {
        const u8 *oid_bytes = pos;
        for (child_idx = 0; child_idx < 6; child_idx++) {
            const char *known_oid = g_FaX509OidTable[child_idx];
            if (!FaMsl_Memcmp(oid_bytes, known_oid, FaMsl_Strlen(known_oid))) {
                switch (child_idx) {
                case 1:
                case 2:
                    if (!mode)
                        cert->key_alg_oid_idx = child_idx;
                    cert->reading_pubkey = child_idx;
                    break;
                case 3:
                case 4:
                    if (mode != 2)
                        cert->sig_alg_oid_idx = child_idx;
                    break;
                case 5:
                    if (mode != 2)
                        cert->attr_oid_idx = child_idx;
                    break;
                }
                break;
            }
        }
        pos += elem_len;
        break;
    }
    case 12:
    case 19:
    case 20:
    case 22:
        if (mode != 2) {
            if (cert->in_subject_phase) {
                FaX509_AppendDnComponent(cert->subject_name, pos, elem_len);
                if (cert->attr_oid_idx == 5 && elem_len <= 79) {
                    MI_CpuCopy8(pos, cert->common_name, elem_len);
                    cert->common_name[elem_len] = 0;
                }
            } else
                FaX509_AppendDnComponent(cert->issuer_name, pos, elem_len);
        }
        cert->attr_oid_idx = 0;
        pos += elem_len;
        break;
    case 23:
    case 24:
        if (mode != 2) {
            parsed_date = FaX509_ParseAsn1Time(pos, tag & 31);
            if (!ordinal) {
                if (cert->current_date >= parsed_date)
                    cert->validity_ok = 1;
            } else {
                if (cert->current_date > parsed_date)
                    cert->validity_ok = 0;
            }
        }
        pos += elem_len;
        cert->in_subject_phase = 1;
        break;
    case 16:
        if (!depth && !ordinal && mode != 2)
            cert->tbs_start = FA_U32(pos);
        end_pos = pos + elem_len;
        child_idx = 0;
        while (pos < end_pos) {
            if (FaX509_ParseAsn1Element(cert, &pos, depth + 1, child_idx++, mode))
                return 1;
        }
        if (depth == 1 && !ordinal && mode != 2)
            cert->tbs_end = FA_U32(pos);
        break;
    case 17:
        end_pos = pos + elem_len;
        while (pos < end_pos) {
            if (FaX509_ParseAsn1Element(cert, &pos, depth + 1, 0, mode))
                return 1;
        }
        break;
    default:
        if (tag == 0xa0) {
            end_pos = pos + elem_len;
            while (pos < end_pos) {
                if (FaX509_ParseAsn1Element(cert, &pos, depth + 1, 0, mode))
                    return 1;
            }
        } else
            pos += elem_len;
        break;
    }

    *cursor = pos;
    return 0;
}
