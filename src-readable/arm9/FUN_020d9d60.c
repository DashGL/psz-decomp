// FUN_020d9d60 - readable. matched: src/arm9/FUN_020d9d60.c
/* Drive the staged GameSpy ServerList TCP stream parser (crypt init, header, field list, popular values, and server entries). */
#include "psz_arm9_final_d.h"

int FdSb_ServerListProcessStream(FdSbServerList *list)
{
    u8 *data = list->in_buf;
    int left = list->in_buf_len;
    int hdr_start, elem_len, total_hdr;
    FdSbFieldDesc field_rec;

    switch (list->parse_stage) {
    case 0:
        if (left < 1)
            break;
        hdr_start = (data[0] ^ 0xec) + 2;
        if (left < hdr_start)
            break;
        elem_len = data[hdr_start - 1] ^ 0xea;
        total_hdr = hdr_start + elem_len;
        if (left < total_hdr)
            break;
        FdSb_ServerListInitCrypt(list, data + hdr_start, elem_len);
        list->parse_stage = 1;
        FD_WRITE_UNALIGNED_U16(&list->backend_options, data + 1);
        {
            int opts = list->backend_options;
            list->backend_options = FD_NTOHS(opts);
        }
        data += total_hdr;
        left -= total_hdr;
        FdSb_CryptDecrypt(list->crypt_state, data, left);
    case 1:
        if (left < 6)
            break;
        FD_WRITE_UNALIGNED_U32(&list->my_public_ip, data);
        list->list_cb(list, 6, FD_AS_VOID_PTR(FdSb_NullEventArgDat), list->cb_instance);
        FD_WRITE_UNALIGNED_U16(&list->default_port, data + 4);
        if (list->default_port == 65535) {
            if (FdSb_NextNullStrLen(FD_AS_CCHAR_PTR(data + 6), left - 6) == -1)
                break;
            FdSb_ServerListSetError(list, data + 6);
            list->list_cb(list, 5, FD_AS_VOID_PTR(FdSb_NullEventArgDat), list->cb_instance);
            if (!list->in_buf)
                break;
        }
        data += 6;
        left -= 6;
        if ((list->req_flags & 2) || list->default_port == 65535) {
            list->parse_stage = 5;
            list->state = 2;
            break;
        }
        list->parse_stage = 2;
        list->expected_elements = -1;
    case 2:
        if (list->expected_elements == -1) {
            if (left < 1)
                break;
            list->expected_elements = data[0];
            list->key_list = FdGs_DArrayNew(8, list->expected_elements, 0);
            if (!list->key_list)
                return 5;
            ++data;
            --left;
        }
        while (list->expected_elements > FdGs_DArrayLength(list->key_list)) {
            if (left < 2)
                break;
            elem_len = FdSb_NextNullStrLen(FD_AS_CCHAR_PTR(data + 1), left - 1);
            if (elem_len == -1)
                break;
            field_rec.kind = data[0];
            field_rec.name = FdSb_RefTableAdd(list, data + 1);
            FdGs_DArrayAppend(list->key_list, &field_rec);
            data += elem_len + 1;
            left -= elem_len + 1;
        }
        if (list->expected_elements > FdGs_DArrayLength(list->key_list))
            break;
        list->parse_stage = 3;
        list->expected_elements = -1;
    case 3:
        if (list->expected_elements == -1) {
            if (left < 1)
                break;
            list->expected_elements = *data++;
            --left;
            list->num_popular_values = 0;
        }
        while (list->expected_elements > list->num_popular_values) {
            const char *val_str;
            elem_len = FdSb_NextNullStrLen(FD_AS_CCHAR_PTR(data), left);
            if (elem_len == -1)
                break;
            val_str = FdSb_RefTableAdd(list, data);
            list->popular_values[list->num_popular_values++] = val_str;
            data += elem_len;
            left -= elem_len;
        }
        if (list->expected_elements > list->num_popular_values)
            break;
        list->parse_stage = 4;
    case 4:
        if (left < 5)
            break;
        do {
            elem_len = FdSb_ServerListParseEntry(list, data, left);
            if (elem_len == -2)
                return 5;
            if (elem_len == -1) {
                list->parse_stage = 5;
                list->state = 2;
                left -= 5;
                data += 5;
                list->list_cb(list, 3, FD_AS_VOID_PTR(FdSb_NullEventArgDat), list->cb_instance);
                break;
            }
            data += elem_len;
            left -= elem_len;
            if (!list->in_buf)
                elem_len = 0;
        } while (elem_len);
    }
    if (left < 0)
        FdCrt_AssertFail(FdSb_AssertStreamLeftDat, FdSb_AssertMsgUnkDat, FdSb_AssertFileStreamDat, 0x51f);
    if (!list->in_buf)
        return 0;
    if (left)
        FdCrt_MemMove(list->in_buf, data, left);
    list->in_buf_len = left;
    return 0;
}
