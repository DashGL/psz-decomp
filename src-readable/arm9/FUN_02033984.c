// FUN_02033984 - readable. matched: src/arm9/FUN_02033984.c
/* Bind a G3D model and texture set by dictionary index and cache the maximum M/J/V node count. */
#include "psz_game_v9.h"

s32 ModelHolder_BindResource(G9ModelHolder *holder, void *resource, u32 mdl_idx)
{
    G9G3dMdlSet *mdl_set;
    void *mdl_ptr;
    u32 max_nodes, tag_nodes;
    u8 query_tag;
    if (resource && mdl_idx < G9_MDL_INDEX_MAX) {
        holder->state_flags &= ~G9_MDL_FLAG_READY;
        holder->resource = resource;
        holder->model_index = G9_AS_S8(mdl_idx);
        mdl_set = G9_AS_MDLSET(G9G3dRes_GetMdlSet(resource));
        do {
            if (mdl_set) {
                G9G3dDict *dict = &mdl_set->dict;
                void *entry;
                if (dict && mdl_idx < mdl_set->dict.num_entry) {
                    G9G3dDictEntry *entry_tbl = G9_DICT_ENTRY_PTR(dict, mdl_set->dict.ofs_entry);
                    entry = &entry_tbl->data[0] + entry_tbl->size_unit * mdl_idx;
                } else
                    entry = 0;
                if (entry) {
                    mdl_ptr = G9_MDL_OFFSET_PTR(mdl_set, entry);
                    break;
                }
            }
            mdl_ptr = 0;
        } while (0);
        holder->model_data = mdl_ptr;
        holder->tex_data = G9G3dRes_GetTexData(resource);
        query_tag = 'M';
        max_nodes = G9G3dMdl_CountByTag(&query_tag, holder->model_data);
        query_tag = 'J';
        tag_nodes = G9G3dMdl_CountByTag(&query_tag, holder->model_data);
        if (tag_nodes > max_nodes)
            max_nodes = tag_nodes;
        query_tag = 'V';
        tag_nodes = G9G3dMdl_CountByTag(&query_tag, holder->model_data);
        if (tag_nodes > max_nodes)
            max_nodes = tag_nodes;
        holder->max_node_count = G9_AS_U16(max_nodes);
        return 1;
    }
    return 0;
}
