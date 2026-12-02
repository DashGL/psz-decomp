// FUN_0203c5e8 - readable. matched: src/arm9/FUN_0203c5e8.c
/* Copy a 132-byte player appearance record field-by-field and return the destination pointer. */
#include <psz_game_v6.h>

G6PlayerAppearance *PlayerAppearance_Copy(G6PlayerAppearance *dst_app, const G6PlayerAppearance *src_app)
{
    dst_app->group_a = src_app->group_a;
    dst_app->group_b = src_app->group_b;
    dst_app->group_c = src_app->group_c;
    dst_app->group_d = src_app->group_d;
    dst_app->group_e = src_app->group_e;
    dst_app->group_f = src_app->group_f;
    dst_app->group_g = src_app->group_g;
    dst_app->flags = src_app->flags;
    dst_app->color_a = src_app->color_a;
    dst_app->attr_0 = src_app->attr_0;
    dst_app->attr_1 = src_app->attr_1;
    dst_app->attr_2 = src_app->attr_2;
    dst_app->attr_3 = src_app->attr_3;
    dst_app->color_b = src_app->color_b;
    dst_app->color_c = src_app->color_c;
    dst_app->color_d = src_app->color_d;
    dst_app->color_e = src_app->color_e;
    dst_app->style_a = src_app->style_a;
    dst_app->part_0 = src_app->part_0;
    dst_app->part_1 = src_app->part_1;
    dst_app->part_2 = src_app->part_2;
    dst_app->part_3 = src_app->part_3;
    dst_app->style_b = src_app->style_b;
    return dst_app;
}
