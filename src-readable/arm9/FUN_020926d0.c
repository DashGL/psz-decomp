// FUN_020926d0 - readable. matched: src/arm9/FUN_020926d0.c
/* Initialize a stage projectile configuration block from spawn position, tag, and motion parameters. */
#include <psz_ui_v4.h>

StageProjConfig *StageProjConfig_Init(StageProjConfig *cfg, const VecFx32 *origin, u16 tag_id, u32 param_a, u32 speed_val, u32 owner_param)
{
    cfg->pos = *origin;
    cfg->tag = tag_id;
    cfg->param_a = param_a;
    cfg->speed_cur = speed_val;
    cfg->speed_max = speed_val;
    cfg->flag_a = 0;
    cfg->mode = STAGE_PROJ_DEFAULT_MODE;
    cfg->flag_b = 0;
    cfg->owner_param = owner_param;
    cfg->extra_flags = 0;
    return cfg;
}
