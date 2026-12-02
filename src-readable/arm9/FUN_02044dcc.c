// FUN_02044dcc - readable. matched: src/arm9/FUN_02044dcc.c
/* Destroy an AttachedModel3D in place by delegating to Model3D_Dtor. */
#include <psz_model3d.h>

Model3D *AttachedModel3D_Dtor(Model3D *model)
{
    Model3D_Dtor(model);
    return model;
}
