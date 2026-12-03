// FUN_0201c5fc - readable. matched: src/arm9/FUN_0201c5fc.c
/* Draw a single NNS_G3d model shape directly with optional material upload and posScale bracketing. */
#include "psz_arm9_final_a.h"

void FaG3d_DrawResMdlSimple(const FaG3dResMdl *res_mdl, u32 mat_id, u32 shp_id, int send_mat)
{
    u32 cmd_buf[7];
    FaG3dMatAnmResult mat_anm;

    if (res_mdl->pos_scale != 4096)
        FaG3d_GeScale(res_mdl->pos_scale, res_mdl->pos_scale, res_mdl->pos_scale);

    if (send_mat) {
        if (mat_id < res_mdl->num_mat) {
            const FaG3dResMatData *mat_data = FaG3d_GetMatDataByIdx(FaG3d_GetResMat(res_mdl), mat_id);
            if (!(mat_data->poly_attr & 0x001f0000))
                return;
            cmd_buf[0] = 0x00293130;
            cmd_buf[1] = mat_data->diff_amb;
            cmd_buf[2] = mat_data->spec_emi;
            cmd_buf[3] = mat_data->poly_attr;
            if (mat_data->flag & 0x20)
                cmd_buf[3] &= ~0x001f0000u;
            cmd_buf[4] = 0x00002b2a;
            cmd_buf[5] = mat_data->tex_image_param;
            cmd_buf[6] = mat_data->tex_pltt_base;
            FaG3d_GeBufferOpN(cmd_buf[0], &cmd_buf[1], 6);

            if (mat_data->flag & 1) {
                const u8 *extra = FA_CU8_PTR(mat_data) + sizeof(FaG3dResMatData);
                mat_anm.flag = 8;
                mat_anm.orig_width = mat_data->orig_width;
                mat_anm.orig_height = mat_data->orig_height;
                mat_anm.mag_w = mat_data->mag_w;
                mat_anm.mag_h = mat_data->mag_h;

                if (!(mat_data->flag & 2)) {
                    mat_anm.scale_s = *FA_CS32_PTR(extra);
                    mat_anm.scale_t = *FA_CS32_PTR(extra + 4);
                    extra += 8;
                } else
                    mat_anm.flag |= 1;

                if (!(mat_data->flag & 4)) {
                    mat_anm.sin_r = *FA_CS16_PTR(extra);
                    mat_anm.cos_r = *FA_CS16_PTR(extra + 2);
                    extra += 4;
                } else
                    mat_anm.flag |= 2;

                if (!(mat_data->flag & 8)) {
                    mat_anm.trans_s = *FA_CS32_PTR(extra);
                    mat_anm.trans_t = *FA_CS32_PTR(extra + 4);
                } else
                    mat_anm.flag |= 4;

                if (g_FaG3dSendTexSrtTbl[res_mdl->tex_mtx_mode])
                    (*g_FaG3dSendTexSrtTbl[res_mdl->tex_mtx_mode])(&mat_anm);
            }
        }
    }

    if (shp_id < res_mdl->num_shp) {
        const FaG3dResShpData *shp_data = FaG3d_GetShpDataByIdx(FaG3d_GetResShp(res_mdl), shp_id);
        FaG3d_GeSendDL(FA_CU8_PTR(shp_data) + shp_data->ofs_dl, shp_data->size_dl);
    }

    if (res_mdl->inv_pos_scale != 4096)
        FaG3d_GeScale(res_mdl->inv_pos_scale, res_mdl->inv_pos_scale, res_mdl->inv_pos_scale);
}
