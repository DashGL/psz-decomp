// FUN_02092700 - readable. matched: src/arm9/FUN_02092700.c
/* Copy a by-value stage projectile configuration record into a projectile holder object. */
#include <psz_ui_v4.h>

void StageProjHolder_SetConfig(StageProjHolder *holder, StageProjConfig cfg_in)
{
    holder->config.pos = cfg_in.pos;
    holder->config.tag = cfg_in.tag;
    holder->config.param_a = cfg_in.param_a;
    holder->config.speed_cur = cfg_in.speed_cur;
    holder->config.speed_max = cfg_in.speed_max;
    holder->config.flag_a = cfg_in.flag_a;
    holder->config.mode = cfg_in.mode;
    holder->config.flag_b = cfg_in.flag_b;
    holder->config.owner_param = cfg_in.owner_param;
    holder->config.extra_flags = cfg_in.extra_flags;
}
