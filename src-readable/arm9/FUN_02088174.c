// FUN_02088174 - readable. matched: src/arm9/FUN_02088174.c
/* Render a speech bubble tail triangle using the actor's world transform and computed shade color. */
#include <psz_ui_v7.h>

void SpeechBubble_RenderTailTriangle(SpeechBubbleActor *actor)
{
    VecFx32 vert_a;
    VecFx32 vert_b;
    VecFx32 vert_c;

    if (!SpeechBubble_ComputeTailVerts(actor, &vert_a, &vert_b, &vert_c))
        return;
    {
        s32 world_mtx[12];
        s32 shade_rgb;

        Gx_BeginTailTransform();
        GX_REG_MTX_PUSH = 0;
        Mtx33_CopyRaw(&actor->rot_mtx, world_mtx);
        world_mtx[9] = actor->world_pos.x;
        world_mtx[10] = actor->world_pos.y;
        world_mtx[11] = actor->world_pos.z;
        Gx_LoadMtx43(world_mtx);
        GX_REG_MTX_TRANS = actor->trans_x;
        GX_REG_MTX_TRANS = 0;
        GX_REG_MTX_TRANS = 0;
        GX_REG_MTX_MODE = GX_MTXMODE_POSITION_VECTOR;
        shade_rgb = SpeechBubble_LookupColor(actor, actor->color_index);
        Gx_SetDiffuseAmbient(shade_rgb, shade_rgb, 1);
        Gx_SetSpecularEmission(shade_rgb, shade_rgb, 0);
        Gx_SetPolygonAttr(1, 0, 3, g_SpeechPolyAttrId[1], 31, 0);
        GX_REG_BEGIN_VTXS = 0;
        Gx_SubmitVtx16(UIV7_TO_S16(vert_a.x), UIV7_TO_S16(vert_a.y), UIV7_TO_S16(vert_a.z));
        Gx_SubmitVtx16(UIV7_TO_S16(vert_b.x), UIV7_TO_S16(vert_b.y), UIV7_TO_S16(vert_b.z));
        Gx_SubmitVtx16(UIV7_TO_S16(vert_c.x), UIV7_TO_S16(vert_c.y), UIV7_TO_S16(vert_c.z));
        GX_REG_END_VTXS = 0;
        GX_REG_MTX_POP = 1;
    }
}
