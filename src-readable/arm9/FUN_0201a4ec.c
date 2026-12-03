// FUN_0201a4ec - readable. matched: src/arm9/FUN_0201a4ec.c
/* Execute the NNS_G3d SBC MAT command: evaluate or fetch cached material animation and send GX commands. */
#define FA_SELF_0201A4EC
#include "psz_arm9_final_a.h"

void FaG3d_SbcCmdMat(FaG3dRS *rs, u32 opt, const FaG3dResMatData *mat_data, u32 mat_idx)
{
    int timing;
    FaG3dMatAnmResult *mat_res;

    rs->current_mat = FA_U8(mat_idx);
    rs->flag |= 8;
    rs->mat_anm_result = &rs->tmp_mat_anm_result;

    timing = FaG3d_CheckMatCb(rs);
    if (!FaG3d_RunMatCbStage(rs, &timing, 1)) {
        FaG3dMatAnmResult *rec_tbl = rs->render_obj->rec_mat_anm;
        if (rec_tbl && !(rs->flag & 0x80))
            mat_res = rec_tbl + mat_idx;
        else {
            if ((opt == 0x20 || opt == 0x40) && (rs->is_mat_cached[mat_idx >> 5] & (1U << (mat_idx & 31)))) {
                if (rec_tbl)
                    mat_res = rec_tbl + mat_idx;
                else
                    mat_res = &g_FaG3dMatCache[mat_idx];
            } else {
                if (rec_tbl) {
                    rs->is_mat_cached[mat_idx >> 5] |= 1U << (mat_idx & 31);
                    mat_res = rs->render_obj->rec_mat_anm + mat_idx;
                } else if (opt == 0x40) {
                    rs->is_mat_cached[mat_idx >> 5] |= 1U << (mat_idx & 31);
                    mat_res = &g_FaG3dMatCache[mat_idx];
                } else
                    mat_res = &rs->tmp_mat_anm_result;

                mat_res->flag = 0;

                if (FaG3d_GetMatDataByIdx(rs->res_mat, mat_idx)->flag & 0x20)
                    mat_res->flag |= 0x20;

                {
                    u32 mask = g_FaG3dMatColorMaskTbl[(mat_data->flag >> 6) & 7];
                    mat_res->prm_mat_color0 = (g_FaG3dGlb.prm_mat_color0 & ~mask) | (mat_data->diff_amb & mask);
                }
                {
                    u32 mask = g_FaG3dMatColorMaskTbl[(mat_data->flag >> 9) & 7];
                    mat_res->prm_mat_color1 = (g_FaG3dGlb.prm_mat_color1 & ~mask) | (mat_data->spec_emi & mask);
                }
                mat_res->prm_polygon_attr = (g_FaG3dGlb.prm_polygon_attr & ~mat_data->poly_attr_mask)
                                            | (mat_data->poly_attr & mat_data->poly_attr_mask);
                mat_res->prm_tex_image = mat_data->tex_image_param;
                mat_res->prm_tex_pltt = mat_data->tex_pltt_base;

                if (mat_data->flag & 1) {
                    const u8 *extra = FA_CU8_PTR(mat_data) + sizeof(FaG3dResMatData);
                    if (!(mat_data->flag & 2)) {
                        mat_res->scale_s = *FA_CS32_PTR(extra);
                        mat_res->scale_t = *FA_CS32_PTR(extra + 4);
                        extra += 8;
                    } else
                        mat_res->flag |= 1;
                    if (!(mat_data->flag & 4)) {
                        mat_res->sin_r = *FA_CS16_PTR(extra);
                        mat_res->cos_r = *FA_CS16_PTR(extra + 2);
                        extra += 4;
                    } else
                        mat_res->flag |= 2;
                    if (!(mat_data->flag & 8)) {
                        mat_res->trans_s = *FA_CS32_PTR(extra);
                        mat_res->trans_t = *FA_CS32_PTR(extra + 4);
                    } else
                        mat_res->flag |= 4;
                    mat_res->flag |= 8;
                }

                if (rs->render_obj->anm_mat && (rs->render_obj->flag_mat_anm[mat_idx >> 5] & (1U << (mat_idx & 31))))
                    rs->render_obj->func_blend_mat(mat_res, rs->render_obj->anm_mat, mat_idx);

                if (mat_res->flag & 0x18) {
                    mat_res->orig_width = mat_data->orig_width;
                    mat_res->orig_height = mat_data->orig_height;
                    mat_res->mag_w = mat_data->mag_w;
                    mat_res->mag_h = mat_data->mag_h;
                }
            }
        }
        rs->mat_anm_result = mat_res;
    }

    if (!FaG3d_RunMatCbStage(rs, &timing, 2)) {
        FaG3dMatAnmResult *active = rs->mat_anm_result;
        if (active->prm_polygon_attr & 0x1f0000) {
            if (active->flag & 0x20)
                active->prm_polygon_attr &= ~0x1f0000;
            rs->flag &= ~2;
            if (!(rs->flag & 0x100)) {
                u32 cmd_buf[7];
                cmd_buf[0] = 0x00293130;
                cmd_buf[1] = active->prm_mat_color0;
                cmd_buf[2] = active->prm_mat_color1;
                cmd_buf[3] = active->prm_polygon_attr;
                cmd_buf[4] = 0x00002b2a;
                cmd_buf[5] = active->prm_tex_image;
                cmd_buf[6] = active->prm_tex_pltt;
                FaG3d_GeBufferOpN(cmd_buf[0], &cmd_buf[1], 6);

                if (active->flag & 0x18)
                    rs->func_tex_srt(active);
            }
        } else
            rs->flag |= 2;
    }

    FaG3d_RunMatCbStage(rs, &timing, 3);
}
