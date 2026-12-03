// FUN_0205a934 - readable. matched: src/arm9/FUN_0205a934.c
/* Unlink and run all global C++ static destructors belonging to an unloading overlay's RAM address range. */
#include "psz_arm_tail_v1.h"

void FSi_EndOverlay(u32 *ov_info)
{
    for (;;) {
        At1FsDtorNode *batch_head = 0;
        At1FsDtorNode *batch_tail = 0;
        u32 range_start = ov_info[1];
        u32 range_end = range_start + (ov_info[2] + ov_info[3]);
        int irq_state = AT1_OS_DisableInterrupts();
        At1FsDtorNode *prev_node = 0;
        At1FsDtorNode *list_head = g_FsGlobalDtorList;
        At1FsDtorNode *cur_node = list_head;

        while (cur_node) {
            At1FsDtorNode *next_node;
            u32 obj_addr;
            At1FsDtorFn dtor_fn;

            obj_addr = cur_node->dtor_arg;
            next_node = cur_node->next;
            dtor_fn = cur_node->dtor_fn;
            if ((!obj_addr && AT1_U32(dtor_fn) >= range_start && AT1_U32(dtor_fn) < range_end) ||
                (obj_addr >= range_start && obj_addr < range_end)) {
                if (batch_tail)
                    batch_tail->next = cur_node;
                else
                    batch_head = cur_node;
                if (list_head == cur_node) {
                    g_FsGlobalDtorList = next_node;
                    list_head = next_node;
                }
                cur_node->next = 0;
                batch_tail = cur_node;
                if (prev_node)
                    prev_node->next = next_node;
            } else
                prev_node = cur_node;
            cur_node = next_node;
        }
        AT1_OS_RestoreInterrupts(irq_state);
        if (!batch_head)
            return;
        do {
            At1FsDtorFn dtor_fn = batch_head->dtor_fn;
            batch_tail = batch_head->next;
            if (dtor_fn)
                dtor_fn(batch_head->dtor_arg);
            batch_head = batch_tail;
        } while (batch_tail);
    }
}
