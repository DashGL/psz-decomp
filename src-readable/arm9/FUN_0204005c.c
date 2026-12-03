// FUN_0204005c - readable. matched: src/arm9/FUN_0204005c.c
/* Allocate and load per-stage localized text IDs plus the two common localized text tables into the manager. */
#define G9_USE_ARM_CRT_CLEAR
#define G9_USE_ARM_SNPRINTF
#include "psz_game_v9.h"

void TextTableMgr_LoadLocalized(G9TextMgrHost *host)
{
    s32 stage_rec[5];
    char stage_key[12];
    char stage_path[G9_TEXT_PATH_BUF_SIZE], common_path[G9_TEXT_PATH_BUF_SIZE];
    G9TextTableSet *tbl = G9_AS_TEXT_TABLE_SET(G9Heap_AllocAligned(sizeof(G9TextTableSet), G9_TEXT_HEAP_ALIGN_NEG));
    char locale_buf[4];
    s32 file_size_a;
    const char *locale_names[G9_TEXT_COMMON_SLOTS];
    host->tables = tbl;
    {
        char common_locale[4];
        s32 file_size_b;
        s32 stage_count, slot_idx;
        tbl->stage_count = 0;
        tbl->stage_ids = 0;
        for (slot_idx = 0; slot_idx < 2u; slot_idx++) {
            tbl->common[slot_idx].raw_buf = 0;
            tbl->common[slot_idx].resolved_tbl = 0;
        }
        stage_count = G9GameFlow_GetStageCount(g_G9GameFlowCtx);
        host->tables->stage_count = stage_count;
        tbl = host->tables;
        tbl->stage_ids = G9_AS_U32_PTR(G9Heap_AllocAligned(G9_AS_U32(stage_count) * 4, G9_TEXT_HEAP_ALIGN_NEG));
        for (slot_idx = 0; slot_idx < stage_count; slot_idx++) {
            void *file_buf;
            tbl->stage_ids[slot_idx] = 0;
            G9GameFlow_GetStageRecord(stage_rec, g_G9GameFlowCtx, G9_AS_S8(slot_idx));
            G9StageRec_FormatKey(stage_rec, stage_key);
            G9Locale_GetCode(locale_buf);
            crt_snprintf(stage_path, G9_TEXT_PATH_BUF_SIZE, g_G9FmtStagePath,
                         g_G9StrStageDirA, g_G9StrStageDirB, locale_buf, stage_key, g_G9StrStageExt);
            file_buf = G9File_LoadAligned(stage_path, &file_size_a, G9_TEXT_HEAP_ALIGN_POS);
            if (file_buf) {
                tbl->stage_ids[slot_idx] = G9_AS_U32_PTR(G9Rel_ResolveBuffer(file_buf))[1];
                psz_delete_array(file_buf);
            }
        }
        crt_clear(G9_AS_U8_PTR(locale_names), 8);
        G9Locale_GetCode(common_locale);
        locale_names[0] = common_locale;
        locale_names[1] = g_G9StrCommonLocale;
        for (slot_idx = 0; slot_idx < G9_TEXT_COMMON_SLOTS; slot_idx++) {
            G9CommonTextSlot *common_slots;
            s32 byte_off = slot_idx << 3;
            tbl = host->tables;
            common_slots = tbl->common;
            crt_snprintf(common_path, G9_TEXT_PATH_BUF_SIZE, g_G9FmtCommonPath,
                         g_G9StrCommonDirA, g_G9StrCommonDirB, locale_names[slot_idx], g_G9StrCommonExt);
            G9_COMMON_SLOT_RAW_REF(common_slots, byte_off) = G9File_LoadAligned(common_path, &file_size_b, G9_TEXT_HEAP_ALIGN_NEG);
            G9_COMMON_SLOT_RES_REF(tbl, byte_off) = G9Rel_ResolveBuffer(G9_COMMON_SLOT_RAW_REF(common_slots, byte_off));
        }
    }
}
