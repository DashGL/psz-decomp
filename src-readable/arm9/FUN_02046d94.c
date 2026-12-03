// FUN_02046d94 - readable. matched: src/arm9/FUN_02046d94.c
/* Spawn a visual or gameplay effect object by effect preset ID, applying preset data and owner priority tags. */
#define FB_SELF_02046D94
#include "psz_arm9_final_b.h"

char *Effect_SpawnById(u32 *desc_in, int extra_val, int mode_val)
{
    u32 desc[25];
    int priority_tag = 9;
    char *fx_obj = 0;
    char *local_player = g_FbLocalPlayerObj;

    if (local_player && desc_in[22] == FB_LP_U32(local_player, 252))
        priority_tag = 8;

    if (FB_INT(desc_in[21]) < 149) {
        FbFxDesc_Copy(desc, desc_in);
        FbFxDesc_ApplyPreset(desc, desc_in[21]);
        FbTexDesc_LoadById(desc, desc_in[21]);

        switch (desc_in[21]) {
        case 2:
        case 3:
        case 4:
            fx_obj = FbFx_SpawnHitNumber(desc, 0, extra_val);
            priority_tag = 12;
            break;
        case 6:
            priority_tag = 7;
            /* fallthrough */
        case 5: {
            u16 shadow_arg = 0;

            if (extra_val >= 0)
                shadow_arg = FB_U16(extra_val);
            fx_obj = FbFx_SpawnShadow(desc, &shadow_arg, 2);
            if (fx_obj)
                FB_S32_AT(fx_obj, 172) = 2;
            break;
        }
        case 14:
        case 15:
            fx_obj = FbFx_SpawnTrail(desc, extra_val - 1);
            break;
        case 16:
            fx_obj = FbFx_SpawnTechFoie(desc, extra_val);
            break;
        case 17: {
            u32 sub_desc[25];

            FbFxDesc_Init(sub_desc);
            sub_desc[4] = desc[4];
            FB_FX_DESC_VEC3(sub_desc) = FB_FX_DESC_VEC3(desc);
            FB_FX_DESC_ANGLE(sub_desc) = FB_FX_DESC_ANGLE(desc);
            sub_desc[22] = desc[22];
            sub_desc[24] = desc[24];
            sub_desc[21] = 16;
            FbFxDesc_ApplyPreset(sub_desc, 16);
            FbTexDesc_LoadById(sub_desc, sub_desc[21]);
            fx_obj = FbFx_SpawnTechRafoie(sub_desc, extra_val, mode_val);
            break;
        }
        case 18:
            fx_obj = FbFx_SpawnTechBarta(desc, extra_val);
            break;
        case 19:
            fx_obj = FbFx_SpawnTechRabarta(desc, extra_val);
            break;
        case 20:
            fx_obj = FbFx_SpawnTechZonde(desc, extra_val, 0);
            break;
        case 140:
            fx_obj = FbFx_SpawnTechZonde(desc, extra_val, 1);
            break;
        case 21:
            fx_obj = FbFx_SpawnTechRazonde(desc, extra_val, mode_val);
            break;
        case 22: {
            u32 sub_desc[25];
            int tier = (extra_val - 1) / 5;

            FbFxDesc_Init(sub_desc);
            sub_desc[4] = desc[4];
            FB_FX_DESC_VEC3(sub_desc) = FB_FX_DESC_VEC3(desc);
            FB_FX_DESC_ANGLE(sub_desc) = FB_FX_DESC_ANGLE(desc);
            sub_desc[22] = desc[22];
            sub_desc[24] = desc[24];
            if (tier < 1)
                sub_desc[21] = 35;
            else if (tier < 2)
                sub_desc[21] = 134;
            else
                sub_desc[21] = 135;
            FbFxDesc_ApplyPreset(sub_desc, sub_desc[21]);
            FbTexDesc_LoadById(sub_desc, sub_desc[21]);
            fx_obj = FbFx_SpawnTechGrants(sub_desc, extra_val);
            break;
        }
        case 23: {
            u32 sub_desc[25];
            int tier = (extra_val - 1) / 5;

            FbFxDesc_Copy(sub_desc, desc);
            sub_desc[4] = desc[4];
            if (tier < 1)
                sub_desc[21] = 23;
            else if (tier < 2)
                sub_desc[21] = 136;
            else
                sub_desc[21] = 137;
            FbFxDesc_ApplyPreset(sub_desc, sub_desc[21]);
            FbTexDesc_LoadById(sub_desc, sub_desc[21]);
            fx_obj = FbFx_SpawnTechMegid(sub_desc, extra_val);
            break;
        }
        case 24:
            fx_obj = FbFx_SpawnTechResta(desc, extra_val);
            break;
        case 25: {
            u32 sub_desc[25];
            int tier = (extra_val - 1) / 5;

            FbFxDesc_Copy(sub_desc, desc);
            sub_desc[4] = desc[4];
            if (tier < 1)
                sub_desc[21] = 25;
            else if (tier < 2)
                sub_desc[21] = 138;
            else
                sub_desc[21] = 139;
            FbFxDesc_ApplyPreset(sub_desc, sub_desc[21]);
            FbTexDesc_LoadById(sub_desc, sub_desc[21]);
            fx_obj = FbFx_SpawnTechAnti(sub_desc, extra_val);
            break;
        }
        case 11:
            fx_obj = FbFx_SpawnBasic(desc, 0);
            break;
        case 95:
            desc[17] = 3;
            desc[18] = 21;
            desc[19] = ~0u;
            fx_obj = FbFx_SpawnBasic(desc, 0);
            break;
        case 28:
            desc[17] = 72;
            desc[18] = 2;
            desc[19] = ~0u;
            fx_obj = FbFx_SpawnBasic(desc, 0);
            break;
        case 29:
        case 30:
            fx_obj = FbFx_SpawnTechShifta(desc, mode_val);
            break;
        case 12:
        case 13:
            fx_obj = FbFx_SpawnTechDeband(desc, extra_val, mode_val);
            break;
        case 0:
            fx_obj = FbFx_SpawnBasic(desc, 0);
            break;
        case 9:
            fx_obj = FbFx_SpawnBasic(desc, 0);
            break;
        case 1:
        case 8:
        case 10:
        case 26:
        case 27:
        case 35:
        case 36:
        case 39:
        case 40:
        case 45:
        case 46:
        case 47:
        case 48:
        case 52:
        case 53:
        case 55:
        case 66:
        case 67:
        case 68:
        case 69:
        case 72:
        case 73:
        case 74:
        case 75:
        case 76:
        case 77:
        case 78:
        case 79:
        case 80:
        case 81:
        case 82:
        case 83:
        case 84:
        case 85:
        case 86:
        case 87:
        case 88:
        case 89:
        case 90:
        case 91:
        case 92:
        case 93:
        case 94:
        case 96:
        case 97:
        case 98:
        case 99:
        case 100:
        case 101:
        case 103:
        case 104:
        case 105:
        case 106:
        case 107:
        case 108:
        case 109:
        case 110:
        case 111:
        case 112:
        case 113:
        case 114:
        case 115:
        case 116:
        case 117:
        case 118:
        case 119:
        case 120:
        case 121:
        case 122:
        case 124:
        case 125:
        case 126:
        case 127:
        case 128:
        case 129:
        case 130:
        case 131:
        case 132:
        case 133:
        case 134:
        case 135:
        case 136:
        case 137:
        case 138:
        case 139:
        case 141:
        case 142:
        case 143:
        case 144:
        default:
            fx_obj = FbFx_SpawnBasic(desc, 0);
            break;
        case 38:
            fx_obj = FbFx_SpawnTechField(desc, 0, 0);
            break;
        case 37: {
            u32 sub_desc[25];

            FbFxDesc_Copy(sub_desc, desc_in);
            desc[17] = ~0u;
            desc[18] = ~0u;
            desc[19] = ~0u;
            sub_desc[21] = 36;
            FbFxDesc_ApplyPreset(sub_desc, 36);
            FbTexDesc_LoadById(sub_desc, sub_desc[21]);
            fx_obj = FbFx_SpawnCompound(desc, sub_desc);
            break;
        }
        case 41:
        case 42:
        case 44:
            fx_obj = FbFx_SpawnBillboard(desc, extra_val);
            break;
        case 43:
            fx_obj = FbFx_SpawnAura(desc, extra_val);
            break;
        case 49:
        case 50:
        case 51:
        case 145: {
            u32 prev_joint = desc[16];

            desc[16] = ~0u;
            fx_obj = FbFx_SpawnAttachedBeam(desc, prev_joint, extra_val, mode_val);
            break;
        }
        case 31:
            fx_obj = FbFx_SpawnTechJellen(desc, extra_val, mode_val);
            break;
        case 32:
            if (!mode_val)
                fx_obj = FbFx_SpawnTechZalure(desc, extra_val);
            else if (mode_val == 1)
                fx_obj = FbFx_SpawnTechZalureAlt(desc, extra_val);
            break;
        case 102:
            fx_obj = FbFx_SpawnTechGimegid(desc, extra_val);
            break;
        case 33:
            fx_obj = FbFx_SpawnTechReverser(desc, extra_val);
            break;
        case 34:
            fx_obj = FbFx_SpawnTechBeam(desc, 0, &g_FbZeroVec3, &g_FbZeroVec3);
            break;
        case 56:
        case 57:
        case 58:
            if (extra_val == 13)
                fx_obj = FbFx_SpawnLaserA(desc, mode_val);
            else
                fx_obj = FbFx_SpawnLaserB(desc, mode_val);
            break;
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
            fx_obj = FbFx_SpawnOrb(desc);
            break;
        case 70:
            fx_obj = FbFx_SpawnPbA(desc, extra_val);
            break;
        case 71:
            fx_obj = FbFx_SpawnPbB(desc);
            break;
        case 146:
            fx_obj = FbFx_SpawnWarpRing(desc);
            break;
        case 123:
            desc[7] |= 0x08000000u;
            desc[17] = 1;
            desc[18] = 25;
            desc[19] = ~0u;
            fx_obj = FbFx_SpawnBasic(desc, 0);
            break;
        case 7:
        case 54:
            break;
        }
    } else
        fx_obj = FbFx_SpawnBasic(desc_in, 0);

    if (fx_obj)
        fx_obj[252] = FB_S8(priority_tag);
    return fx_obj;
}
