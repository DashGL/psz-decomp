// FUN_02044870 - readable. matched: src/arm9/FUN_02044870.c
/* Build a type-16 box shape, allocate its collision handle, and bind it to layer 1. */
#include <psz_model3d.h>

void ColliderBox_Register(ColliderShape *box, u32 user_arg)
{
    ColliderRecord box_buf;
    ColliderBoxRegData reg_data;
    VecFx32 default_vec;

    ColliderBoxBuf_Init(&box_buf);
    if (ColliderShape_BuildTemp(box_buf.body, &box->desc, &box->pos, box->rot_y)) {
        ColliderBoxBuf_SetType(&box_buf, COLLIDER_BOX_REG_TYPE);
        default_vec = COLLIDER_REG_DEFAULT_VEC(g_ColliderDefaultVec);
        COLLIDER_ZERO_REG_DATA(reg_data);
        reg_data.user_arg = user_arg;
        if (ColliderShape_Alloc(box, &box_buf, &default_vec, &reg_data))
            ColliderMgr_SetLayer(ColliderMgr_GetInstance(), box->handle, 1);
    }
}
