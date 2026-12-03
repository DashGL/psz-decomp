// FUN_020a65d8 - readable. matched: src/arm9/FUN_020a65d8.c
/* Populate the PictoChat preset or NPC-order list according to the active UI mode and load its archive. */
#include <psz_ui_v7.h>

void PictoPresetUi_InitList(PictoPresetUi *ui)
{
    void *preset_list;
    u8 *raw_buf;
    s32 entry_idx;

    ui->anchor_x = PICTO_PRESET_POS_X;
    ui->anchor_y = PICTO_PRESET_POS_Y;
    if (ui->is_shortcut_mode) {
        if (NpcFormation_GetCount(NpcFormation_GetMgr()) > 0) {
            ui->list_kind = 2;
            preset_list = psz_new(PICTO_PRESET_LIST_OBJ_SIZE);
            if (preset_list)
                preset_list = PictoList_Ctor(preset_list, PICTO_PRESET_NPC_COUNT);
            ui->list_obj = UIV7_AS_PTR(PictoPresetListObj, preset_list);
            raw_buf = UIV7_AS_PTR(u8, psz_new(PICTO_PRESET_DATA_BUF_SIZE));
            if (raw_buf)
                raw_buf = PictoPresetBuf_Init(raw_buf);
            if (raw_buf) {
                if (SaveData_ReadPresetBlock(11, raw_buf)) {
                    for (entry_idx = 0; entry_idx < PICTO_PRESET_NPC_COUNT; entry_idx++)
                        PictoList_SetEntry(ui->list_obj, entry_idx, raw_buf + entry_idx * PICTO_PRESET_ENTRY_STRIDE);
                } else
                    PictoPresetUi_FillNpcOrders(ui);
                psz_delete(raw_buf);
            }
        } else {
            ui->list_kind = 0;
            preset_list = psz_new(PICTO_PRESET_LIST_OBJ_SIZE);
            if (preset_list)
                preset_list = PictoList_Ctor(preset_list, PICTO_PRESET_STD_COUNT);
            ui->list_obj = UIV7_AS_PTR(PictoPresetListObj, preset_list);
            raw_buf = UIV7_AS_PTR(u8, psz_new(PICTO_PRESET_DATA_BUF_SIZE));
            if (raw_buf)
                raw_buf = PictoPresetBuf_Init(raw_buf);
            if (raw_buf) {
                if (SaveData_ReadPresetBlock(10, raw_buf)) {
                    for (entry_idx = 0; entry_idx < PICTO_PRESET_STD_COUNT; entry_idx++)
                        PictoList_SetEntry(ui->list_obj, entry_idx, raw_buf + entry_idx * PICTO_PRESET_ENTRY_STRIDE);
                }
                psz_delete(raw_buf);
            }
        }
    } else if (ui->ui_mode == 3) {
        ui->list_kind = 2;
        preset_list = psz_new(PICTO_PRESET_LIST_OBJ_SIZE);
        if (preset_list)
            preset_list = PictoList_Ctor(preset_list, PICTO_PRESET_NPC_COUNT);
        ui->list_obj = UIV7_AS_PTR(PictoPresetListObj, preset_list);
        PictoPresetUi_FillNpcOrders(ui);
    } else {
        ui->list_kind = 1;
        preset_list = psz_new(PICTO_PRESET_LIST_OBJ_SIZE);
        if (preset_list)
            preset_list = PictoList_Ctor(preset_list, PICTO_PRESET_DEFAULT_COUNT);
        ui->list_obj = UIV7_AS_PTR(PictoPresetListObj, preset_list);
        PictoPresetUi_FillDefaultMsgs(ui);
    }
    ui->list_obj->list_ready = 1;
    ui->archive_handle = ArcMgr_LoadSync(ArcMgr_GetInstance(), g_PictoPresetArcPath, g_PictoPresetArcMount, 2);
}
