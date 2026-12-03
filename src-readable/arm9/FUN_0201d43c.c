// FUN_0201d43c - readable. matched: src/arm9/FUN_0201d43c.c
/* Look up an entry by 16-byte name in an NNS_G3d resource dictionary via linear scan or Patricia trie. */
#include "psz_arm_tail_v1.h"

void *NNS_G3dGetResDataByName(const At1G3dResDict *dict, const u32 *key)
{
    u32 count, idx, name_addr;

    if (!key)
        return 0;
    count = dict->num_entry;
    if (count < 16) {
        u32 k0 = key[0], k1 = key[1], k2 = key[2], k3 = key[3];
        for (idx = 0; idx < dict->num_entry; idx++) {
            name_addr = At1_G3dGetDictNameAddr(dict, idx);
            if (*AT1_U32_PTR(name_addr) == k0 && *AT1_U32_PTR(name_addr + 4) == k1 &&
                *AT1_U32_PTR(name_addr + 8) == k2 && *AT1_U32_PTR(name_addr + 12) == k3)
                return At1_G3dGetDictDataPtr(dict, idx);
        }
    } else {
        const At1G3dDictTreeNode *root = AT1_G3D_DICT_TREE_ROOT(dict);
        idx = root->idx_left;
        if (idx) {
            const At1G3dDictTreeNode *prev_node = root;
            const At1G3dDictTreeNode *cur_node = &root[idx];
            while (prev_node->ref_bit > cur_node->ref_bit) {
                int bit = cur_node->ref_bit;
                u32 dir = (key[bit >> 5] >> (bit & 31)) & 1;
                prev_node = cur_node;
                idx = AT1_CU8_PTR(cur_node)[dir + 1];
                cur_node = &root[idx];
            }
            idx = cur_node->idx_entry;
            name_addr = At1_G3dGetDictNameAddr(dict, idx);
            if (*AT1_U32_PTR(name_addr) == key[0] && *AT1_U32_PTR(name_addr + 4) == key[1] &&
                *AT1_U32_PTR(name_addr + 8) == key[2] && *AT1_U32_PTR(name_addr + 12) == key[3])
                return At1_G3dGetDictDataPtr(dict, idx);
        }
    }
    return 0;
}
