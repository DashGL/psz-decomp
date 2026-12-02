// FUN_02044dd8 - readable. matched: src/arm9/FUN_02044dd8.c
/* Destroy an AttachedModel3D and free its heap allocation. */
#include <psz_model3d.h>

Model3D *AttachedModel3D_Delete(Model3D *model)
{
    Model3D_Dtor(model);
    psz_delete(model);
    return model;
}
