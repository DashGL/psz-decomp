// FUN_020cba44 - readable. matched: src/arm9/FUN_020cba44.c
/* Drain GameSpy GP callback queue nodes matching target_op (or priority 1), or flush every node if target_op is 0. */
#include "psz_game_v10.h"

int GpCallback_FlushQueue(G10GpConn *conn, int target_op)
{
    G10GpConnInner *inner = conn->inner;

    if (target_op) {
        G10GpCbNode *prev = 0;
        G10GpCbNode *head = inner->cb_head;
        G10GpCbNode *tail = inner->cb_tail;
        G10GpCbNode *cur;
        inner->cb_head = 0;
        inner->cb_tail = 0;
        cur = head;
        while (cur) {
            G10GpCbNode *next = cur->next;
            if (cur->op_handle == target_op || cur->type == 1) {
                if (prev)
                    prev->next = next;
                else
                    head = next;
                if (tail == cur)
                    tail = prev;
                G10_GpInvokeCallbackNode(conn, cur);
            } else
                prev = cur;
            cur = next;
        }
        if (inner->cb_head) {
            inner->cb_tail->next = head;
            inner->cb_tail = tail;
        } else {
            inner->cb_head = head;
            inner->cb_tail = tail;
        }
        return 0;
    }
    while (inner->cb_head) {
        G10GpCbNode *cur = inner->cb_head;
        inner->cb_head = 0;
        inner->cb_tail = 0;
        while (cur) {
            G10GpCbNode *next = cur->next;
            G10_GpInvokeCallbackNode(conn, cur);
            cur = next;
        }
    }
    return 0;
}
