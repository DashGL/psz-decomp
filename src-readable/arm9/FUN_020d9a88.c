// FUN_020d9a88 - readable. matched: src/arm9/FUN_020d9a88.c
/* Decode one packed server entry (flags, private/ICMP addresses, fixed fields, and key-value pairs) from a ServerList stream. */
#include "psz_arm9_final_d.h"

int FdSb_ServerListParseServer(FdSbServerList *list, void *server, const u8 *packet, int remaining, int use_popular_idx)
{
    u32 ip;
    u16 sval, port;
    u8 flags = packet[0];
    int idx, field_count, orig_remaining = remaining;
    const u8 *cur = packet;

    FdSb_ServerSetFlags2(server, flags);
    cur += 5;
    remaining -= 5;
    if (flags & 0x10) {
        cur += 2;
        remaining -= 2;
    }
    if (flags & 2) {
        FD_READ_UNALIGNED_U32(ip, cur);
        cur += 4;
        remaining -= 4;
    } else
        ip = 0;
    if (flags & 0x20) {
        FD_READ_UNALIGNED_U16(port, cur);
        cur += 2;
        remaining -= 2;
    } else
        port = list->default_port;
    FdSb_ServerSetPrivateAddr(server, ip, port);
    if (flags & 8) {
        FD_READ_UNALIGNED_U32(ip, cur);
        cur += 4;
        remaining -= 4;
        FdSb_ServerSetIcmpIp(server, ip);
    }
    if (flags & 0x40) {
        field_count = FdGs_DArrayLength(list->key_list);
        for (idx = 0; idx < field_count; idx++) {
            FdSbFieldDesc *field = FdGs_DArrayNth(list->key_list, idx);
            switch (field->kind) {
            case 1:
                FdSb_ServerAddIntKey(server, field->name, *cur);
                cur++;
                remaining--;
                break;
            case 2:
                FD_READ_UNALIGNED_U16(sval, cur);
                FdSb_ServerAddIntKey(server, field->name, FD_NTOHS(FD_AS_INT(sval)));
                cur += 2;
                remaining -= 2;
                break;
            case 0: {
                u8 pop_idx;
                if (use_popular_idx) {
                    pop_idx = *cur++;
                    remaining--;
                } else
                    pop_idx = 255;
                if (pop_idx == 255) {
                    int str_len;
                    FdSb_ServerAddKeyVal(server, field->name, FD_AS_CCHAR_PTR(cur));
                    str_len = FdCrt_StrLen(FD_AS_CCHAR_PTR(cur)) + 1;
                    cur += str_len;
                    remaining -= str_len;
                } else
                    FdSb_ServerAddKeyVal(server, field->name, list->popular_values[pop_idx]);
                break;
            }
            }
        }
        FdSb_ServerSetFlags(server, FD_AS_U8(FdSb_ServerGetFlags(server) | 1));
    }
    if (flags & 0x80) {
        while (FD_READ_S8(cur) && remaining > 0) {
            const char *key = FD_AS_CCHAR_PTR(cur);
            int str_len = FdCrt_StrLen(FD_AS_CCHAR_PTR(cur)) + 1;
            cur += str_len;
            remaining -= str_len;
            FdSb_ServerAddKeyVal(server, key, FD_AS_CCHAR_PTR(cur));
            str_len = FdCrt_StrLen(FD_AS_CCHAR_PTR(cur)) + 1;
            cur += str_len;
            remaining -= str_len;
        }
        remaining--;
        FdSb_ServerSetFlags(server, FD_AS_U8(FdSb_ServerGetFlags(server) | 2));
    }
    {
        u8 cur_flags = FdSb_ServerGetFlags(server);
        if (!(flags & 0xc0) && (cur_flags & 3))
            FdSb_ServerSetFlags(server, FD_AS_U8(cur_flags & 0xfc));
    }
    return orig_remaining - remaining;
}
