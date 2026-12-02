// FUN_02047ae8 - readable. matched: src/arm9/FUN_02047ae8.c
/* Reset an AuraFxConfig block to sentinel IDs, unit fixed-point scale, and zeroed fields. */
#include <psz_combat.h>

AuraFxConfig *AuraFxConfig_Reset(AuraFxConfig *cfg)
{
    cfg->id_a = ~0u;
    cfg->id_b = ~0u;
    cfg->scale = FX32_ONE;
    cfg->_zero0c = 0;
    cfg->_zero10 = 0;
    cfg->ref_a = ~0u;
    cfg->ref_b = ~0u;
    cfg->ref_c = ~0u;
    cfg->_zero20 = 0;
    cfg->_zero24 = 0;
    cfg->_zero28 = 0;
    cfg->_zero2c = 0;
    cfg->_zero30 = 0;
    return cfg;
}
