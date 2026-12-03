// FUN_0201d5fc - readable. matched: src/arm9/FUN_0201d5fc.c
/* Look up a 16-byte resource name in an NNSG3dResDict via linear scan (<16 entries) or Patricia trie. */
#include "psz_sdk_arm_v4.h"

s32 NNS_G3dGetResDictIdxByName(const void *dict_ptr, const void *name_ptr)
{
    const NnsV4G3dDictHeader *dict = dict_ptr;
    const u32 *key_words = name_ptr;
    u32 entry_cnt, idx;
    const u32 *name_entry;

    if (!key_words)
        return -1;
    entry_cnt = dict->num_entry;
    if (entry_cnt < NNS_V4_G3D_DICT_LINEAR_LIMIT) {
        u32 w0 = key_words[0], w1 = key_words[1], w2 = key_words[2], w3 = key_words[3];
        for (idx = 0; idx < dict->num_entry; idx++) {
            name_entry = NNSi_V4G3dGetDictNameConst(dict, idx);
            if (name_entry[0] == w0 && name_entry[1] == w1 &&
                name_entry[2] == w2 && name_entry[3] == w3)
                return SDK_V4_S32(idx);
        }
    } else {
        const NnsV4G3dResDictTreeNode *root = SDK_V4_ADD_BYTES(dict, 8);
        idx = root->idx_left;
        if (idx) {
            const NnsV4G3dResDictTreeNode *prev_node = root;
            const NnsV4G3dResDictTreeNode *cur_node = &root[idx];
            while (prev_node->ref_bit > cur_node->ref_bit) {
                s32 bit_pos = cur_node->ref_bit;
                u32 branch = (key_words[bit_pos >> 5] >> (bit_pos & 31)) & 1;
                prev_node = cur_node;
                idx = SDK_V4_CU8_PTR(cur_node)[branch + 1];
                cur_node = &root[idx];
            }
            idx = cur_node->idx_entry;
            name_entry = NNSi_V4G3dGetDictNameConst(dict, idx);
            if (name_entry[0] == key_words[0] && name_entry[1] == key_words[1] &&
                name_entry[2] == key_words[2] && name_entry[3] == key_words[3])
                return SDK_V4_S32(idx);
        }
    }
    return -1;
}
