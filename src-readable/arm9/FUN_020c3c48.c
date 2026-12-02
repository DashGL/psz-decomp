// FUN_020c3c48 - readable. matched: src/arm9/FUN_020c3c48.c
/* Unlink a categorized doubly-linked list node from heads[node->category] and reset it. */
#include <psz_core.h>

typedef struct ListNode {
    u32 _payload[4];
    struct ListNode *next;
    struct ListNode *prev;
    u32 active;
    u32 category;
} ListNode;

extern int FUN_020c3c90(ListNode **heads, u32 category);
extern void FUN_020c3a84(ListNode *node);

void FUN_020c3c48(ListNode **heads, ListNode *node)
{
    if (node) {
        if (!FUN_020c3c90(heads, node->category)) {
            if (!node->prev) {
                heads[node->category] = node;
                FUN_020c3a84(node);
                return;
            }
            node->prev->next = node->next;
            if (!node->next)
                heads[node->category] = node->prev;
            else
                node->next->prev = node->prev;
            FUN_020c3a84(node);
        }
    }
}
