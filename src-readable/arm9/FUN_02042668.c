// FUN_02042668 - readable. matched: src/arm9/FUN_02042668.c
/* Copy the model world position vector into out_pos. */
#include <psz_model3d.h>

void Model3D_GetWorldPos(Model3D *model, VecFx32 *out_pos)
{
    VecFx32_Assign(out_pos, &model->world_pos);
}
