// FUN_0201f90c - readable. matched: src/arm9/FUN_0201f90c.c
/* Resolve a palette entry by name from a texture resource and store its VRAM address into mat_result. */
#include <psz_sdk_arm_v3.h>

u32 NNSi_G3dSetTexPatPltt(NnsV3G3dResTex *res_tex, u32 name_key, u32 *mat_result)
{
    u16 *pltt_entry;
    u16 pltt_ofs, base_addr;
    u16 pltt_flags;

    if (res_tex && res_tex->ofs_pltt_dict)
        pltt_entry = NNS_G3dGetResDataByName(SDK_V3_U8_PTR(res_tex) + res_tex->ofs_pltt_dict, name_key);
    else
        pltt_entry = 0;
    base_addr = NNS_V3_G3D_TEX_PLTT_BASE(res_tex);
    base_addr = SDK_V3_U16(SDK_V3_U32(base_addr) & NNS_V3_G3D_TEX_PLTT_ADDR_MASK);
    pltt_flags = pltt_entry[1];
    pltt_ofs = pltt_entry[0];
    if (!(pltt_flags & 1)) {
        pltt_ofs = SDK_V3_U16(pltt_ofs >> 1);
        base_addr = SDK_V3_U16(base_addr >> 1);
    }
    mat_result[5] = pltt_ofs + base_addr;
    return pltt_ofs + base_addr;
}
