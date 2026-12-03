// FUN_02018ad8 - readable. matched: src/arm9/FUN_02018ad8.c
/* Insert an animation object chain into a singly linked list ordered by ascending priority. */
#include "psz_sdk_arm_v4.h"

void NNSi_G3dAnmObjInsertSorted(NnsV4G3dAnmObj **list_head, NnsV4G3dAnmObj *anm_chain)
{
    NnsV4G3dAnmObj *cur = *list_head;
    NnsV4G3dAnmObj *next_node;
    NnsV4G3dAnmObj *chain_tail;

    if (!cur) {
        *list_head = anm_chain;
        return;
    }
    next_node = cur->next;
    if (!next_node) {
        if (cur->priority > anm_chain->priority) {
            chain_tail = anm_chain;
            while (chain_tail->next)
                chain_tail = chain_tail->next;
            chain_tail->next = cur;
            *list_head = anm_chain;
        } else
            cur->next = anm_chain;
        return;
    }
    while (next_node) {
        if (next_node->priority >= anm_chain->priority) {
            chain_tail = anm_chain;
            while (chain_tail->next)
                chain_tail = chain_tail->next;
            cur->next = anm_chain;
            chain_tail->next = next_node;
            return;
        }
        cur = next_node;
        next_node = next_node->next;
    }
    cur->next = anm_chain;
}
