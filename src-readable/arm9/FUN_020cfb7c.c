// FUN_020cfb7c - readable. matched: src/arm9/FUN_020cfb7c.c
/* Allocate and initialize a GpiSearchData context along with its 4096-byte input buffer. */
#include "psz_upper_v7.h"

s32 Gpi_InitSearchData(GpiConnection **conn_ptr, GpiSearchData **out_search, s32 search_type)
{
    GpiSearchData *search_data = GsMem_Alloc(GP_SEARCH_STRUCT_SIZE);
    if (!search_data) {
        Gpi_SetErrorString(conn_ptr, g_GpiSearchErrOom);
        return GP_ERR_MEMORY;
    }
    Upper7_MemSet(search_data, 0, GP_SEARCH_STRUCT_SIZE);
    search_data->type = search_type;
    search_data->sock_fd = -1;
    search_data->input_buf_alt = 0;
    search_data->state_b = 0;
    search_data->state_c = 0;
    search_data->state_a = 0;
    search_data->buf_len = 0;
    search_data->buf_pos = 0;
    search_data->buf_size = GP_SEARCH_BUF_SIZE;
    search_data->buffer = GsMem_Alloc(GP_SEARCH_BUF_ALLOC);
    if (!search_data->buffer) {
        Gpi_SetErrorString(conn_ptr, g_GpiSearchErrOom);
        return GP_ERR_MEMORY;
    }
    search_data->extra_a = 0;
    search_data->extra_b = 0;
    *out_search = search_data;
    return GP_ERR_OK;
}
