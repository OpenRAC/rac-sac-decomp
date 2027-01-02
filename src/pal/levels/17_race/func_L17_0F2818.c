/* func_L17_0F2818 -- 6724 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Static initialisation of the level's unity-build translation unit: runs the
 * constructors of its global objects in declaration order (materials, angle
 * constants, object handles, move and effect configurations, effect types).
 */

typedef struct Handle { void *object; unsigned int id; } Handle;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct EffectType { int unk_00; const void *vtable; } EffectType;
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int unk1, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);
extern void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);
extern const char _vt$10EffectType[];
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);

typedef struct Block18 {
    int unk_00[6];
} Block18;

typedef struct Config40 {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    float unk_10;
    float unk_14;
    float unk_18;
    float unk_1C;
    float unk_20;
    float unk_24;
    float unk_28;
    float unk_2C;
    float unk_30;
    float unk_34;
    float unk_38;
    float unk_3C;
} Config40;

typedef struct Config24 {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    float unk_10;
    int unk_14;
    float unk_18;
    float unk_1C;
    const void *unk_20;
} Config24;

typedef struct Config48 {
    Block18 unk_00;
    Block18 unk_18;
    Block18 unk_30;
} Config48;

typedef struct MobyGlow {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    char unk_1C;
    char unk_1D;
    char unk_1E;
    char unk_1F;
} MobyGlow;

typedef struct Config0C {
    int unk_00;
    const void *unk_04;
    float unk_08;
} Config0C;

typedef struct ConfigB0 {
    float unk_00;
    float unk_04;
    float unk_08;
    int unk_0C;
    float unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
    float unk_2C;
    float unk_30;
    int unk_34[4];
    Handle unk_44;
    unsigned int unk_4C;
    unsigned int unk_50;
    Handle unk_54;
    int unk_5C[6];
    int unk_74;
    int unk_78;
    int unk_7C;
    int unk_80;
    int unk_84;
    unsigned int unk_88;
    float unk_8C;
    int unk_90;
    int unk_94;
    int unk_98;
    float unk_9C;
    float unk_A0;
    float unk_A4;
    unsigned int unk_A8;
    int unk_AC;
} ConfigB0;

typedef struct FlareConfig {
    int unk_00;
    int unk_04;
    float unk_08;
    int unk_0C;
    float unk_10;
    float unk_14;
    float unk_18;
    float unk_1C;
    float unk_20;
    float unk_24;
    float unk_28;
    float unk_2C;
    float unk_30;
    float unk_34;
    float unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
    int unk_48;
    unsigned int unk_4C;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5C;
    float unk_60;
    float unk_64;
    float unk_68;
    float unk_6C;
    float unk_70;
    float unk_74;
    float unk_78;
    int unk_7C;
    int unk_80;
    int unk_84;
    int unk_88;
    unsigned int unk_8C;
    int unk_90;
    int unk_94;
    int unk_98;
    int unk_9C;
} FlareConfig;

extern Handle *func_L01_1620F0(Handle *handle);

extern Vec4 D_L17_0032CDA0;
extern Config40 D_L17_0032CDB0;
extern const float g_cvSpeedBrake;
extern const float g_cvSpeedMax;
extern Config24 D_L17_0032CDF0;
extern const char D_L17_001FA018[];
extern Handle D_L17_0032CE18[1];
extern Handle D_L17_0032CE20[1];
extern Handle D_L17_0032CE28[1];
extern Config48 D_L17_0032CE30[8];
extern Block18 D_L17_0022F3D8[];
extern Block18 D_L17_0022F420[];
extern Block18 D_L17_0022F468[];
extern Block18 D_L17_0022F4B0[];
extern Block18 D_L17_0022F4F8[];
extern Block18 D_L17_0022F540[];
extern Block18 D_L17_0022F588[];
extern Block18 D_L17_0022F5D0[];
extern unsigned int D_L17_0032D070;
extern const char D_L17_0022F128[];
extern Handle D_L17_0032D078[3];
extern Config24 D_L17_0032D090;
extern const char D_L17_001FA288[];
extern Config24 D_L17_0032D0B8;
extern const char D_L17_001FA328[];
extern Config24 D_L17_0032D0E0;
extern const char D_L17_001FA3D8[];
extern unsigned int D_L17_0032D104;
extern Handle D_L17_0032D108[4];
extern Handle D_L17_0032D128;
extern Handle D_L17_0032D130[2];
extern unsigned int D_L17_0032D140;
extern unsigned int D_L17_0032D144;
extern unsigned int D_L17_0032D148;
extern EffectType D_L17_0032D150;
extern const char _vt$23MobyColorAndFlashEffect[];
extern EffectType mobyGlowType;
extern const char _vt$12MobyGlowType[];
extern const char _vt$8MobyGlow[];
extern MobyGlow D_L17_0032D160[16];
extern unsigned int D_L17_0032D360;
extern Config0C D_L17_0032D368;
extern const char D_L17_00230F08[];
extern const float G_yClampDist;
extern Config0C D_L17_0032D378;
extern const char D_L17_00230F38[];
extern ConfigB0 D_L17_0032D388;
extern Handle D_L17_0032D438[1];
extern Handle g_l06rSoundHandle[28];
extern Handle g_rssSoundHandle[11];
extern FlareConfig g_AttentionGetter_flareConfig[3];

static __inline__ void Handle_Init(Handle *handle)
{
    handle->object = 0;
    handle->id = -1;
}

static __inline__ void Handle_InitArray(Handle *element, int count)
{
    while (--count != -1) {
        Handle_Init(element);
        element++;
    }
}

static __inline__ void Vec4_Init(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void EffectType_Init(EffectType *type)
{
    type->vtable = _vt$10EffectType;
    EffectsManager_AddEffectType__FP10EffectType(type);
}

static __inline__ void MobyGlow_Init(MobyGlow *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$8MobyGlow;
    self->unk_18 = 0;
    self->unk_1C = 0;
}

static __inline__ void MobyGlow_InitArray(MobyGlow *element, int count)
{
    while (--count != -1) {
        MobyGlow_Init(element);
        element++;
    }
}

void func_L17_0F2818(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L17_0032CDA0, 0.0f, 0.0f, 0.0f, 1.0f);
        D_L17_0032CDB0 = (Config40){
            .unk_00 = g_cvSpeedBrake, .unk_04 = g_cvSpeedMax, .unk_08 = 7.0f * (1.0f / 25.0f),
            .unk_0C = 0.79188955f, .unk_10 = -10.0f * (1.0f / 25.0f) * (1.0f / 25.0f),
            .unk_14 = 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), .unk_18 = 30.0f * (1.0f / 25.0f),
            .unk_1C = 0.36787945f, .unk_20 = -10.0f * (1.0f / 25.0f),
            .unk_24 = 10.0f * (1.0f / 25.0f), .unk_28 = 14.0f * (1.0f / 25.0f),
            .unk_2C = 0.6270891f, .unk_30 = -10.0f * (1.0f / 25.0f) * (1.0f / 25.0f),
            .unk_34 = 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), .unk_38 = 2.0f * (1.0f / 25.0f),
            .unk_3C = 0.935507f
        };
        D_L17_0032CDF0 = (Config24){
            .unk_00 = g_cvSpeedMax, .unk_04 = g_cvSpeedBrake, .unk_08 = 200.0f * (1.0f / 25.0f),
            .unk_0C = 0.3926991f, .unk_10 = 0.3926991f, .unk_18 = 0.4f, .unk_1C = 0.9f,
            .unk_20 = D_L17_001FA018
        };
        Handle_InitArray(D_L17_0032CE18, 1);
        Handle_InitArray(D_L17_0032CE20, 1);
        Handle_InitArray(D_L17_0032CE28, 1);
        {
            Config48 *entry = D_L17_0032CE30;
            *entry = (Config48){
                .unk_00 = D_L17_0022F3D8[0], .unk_18 = D_L17_0022F3D8[1], .unk_30 = D_L17_0022F3D8[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L17_0022F420[0], .unk_18 = D_L17_0022F420[1], .unk_30 = D_L17_0022F420[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L17_0022F468[0], .unk_18 = D_L17_0022F468[1], .unk_30 = D_L17_0022F468[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L17_0022F4B0[0], .unk_18 = D_L17_0022F4B0[1], .unk_30 = D_L17_0022F4B0[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L17_0022F4F8[0], .unk_18 = D_L17_0022F4F8[1], .unk_30 = D_L17_0022F4F8[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L17_0022F540[0], .unk_18 = D_L17_0022F540[1], .unk_30 = D_L17_0022F540[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L17_0022F588[0], .unk_18 = D_L17_0022F588[1], .unk_30 = D_L17_0022F588[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L17_0022F5D0[0], .unk_18 = D_L17_0022F5D0[1], .unk_30 = D_L17_0022F5D0[2]
            };
            entry++;
        }
        D_L17_0032D070 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L17_0022F128);
        Handle_InitArray(D_L17_0032D078, 3);
        D_L17_0032D090 = (Config24){
            .unk_00 = g_cvSpeedMax, .unk_04 = g_cvSpeedBrake, .unk_08 = 200.0f * (1.0f / 25.0f),
            .unk_0C = 0.3926991f, .unk_10 = 0.3926991f, .unk_18 = 0.4f, .unk_1C = 0.9f,
            .unk_20 = D_L17_001FA288
        };
        D_L17_0032D0B8 = (Config24){
            .unk_00 = g_cvSpeedMax, .unk_04 = g_cvSpeedBrake, .unk_08 = 200.0f * (1.0f / 25.0f),
            .unk_0C = 0.3926991f, .unk_10 = 0.3926991f, .unk_18 = 0.4f, .unk_1C = 0.9f,
            .unk_20 = D_L17_001FA328
        };
        D_L17_0032D0E0 = (Config24){
            .unk_00 = g_cvSpeedMax, .unk_04 = g_cvSpeedBrake, .unk_08 = 200.0f * (1.0f / 25.0f),
            .unk_0C = 0.3926991f, .unk_10 = 0.3926991f, .unk_18 = 0.4f, .unk_1C = 0.9f,
            .unk_20 = D_L17_001FA3D8
        };
        D_L17_0032D104 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        Handle_InitArray(D_L17_0032D108, 4);
        Handle_Init(&D_L17_0032D128);
        Handle_InitArray(D_L17_0032D130, 2);
        D_L17_0032D140 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
        D_L17_0032D144 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
        D_L17_0032D148 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 1, 1, 0, 1, 10, 0);
        EffectType_Init(&D_L17_0032D150);
        D_L17_0032D150.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&mobyGlowType);
        mobyGlowType.vtable = _vt$12MobyGlowType;
        MobyGlow_InitArray(D_L17_0032D160, 16);
        D_L17_0032D360 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
        D_L17_0032D368 = (Config0C){
            .unk_00 = 3, .unk_04 = D_L17_00230F08, .unk_08 = G_yClampDist
        };
        D_L17_0032D378 = (Config0C){
            .unk_00 = 5, .unk_04 = D_L17_00230F38, .unk_08 = G_yClampDist
        };
        {
            ConfigB0 *entry = &D_L17_0032D388;
            {
                ConfigB0 config = { 0 };

                config.unk_00 = 10.0f * (1.0f / 25.0f);
                config.unk_04 = 30.0f;
                config.unk_08 = 1.0f;
                config.unk_0C = 4;
                config.unk_10 = 7.6f;
                config.unk_14 = 4;
                config.unk_18 = 1;
                config.unk_1C = 1;
                config.unk_20 = 0x4028;
                config.unk_2C = 1.0f;
                config.unk_30 = 2.0f;
                func_L01_1620F0(&config.unk_44);
                config.unk_4C = 0xFD27C2EC;
                config.unk_50 = 0x5BABDAEF;
                func_L01_1620F0(&config.unk_54);
                config.unk_74 = 19;
                config.unk_80 = 0x128;
                config.unk_84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 5, 10, 2);
                config.unk_88 = 0xFFFFFFFF;
                config.unk_8C = 0.2f;
                config.unk_90 = 100;
                config.unk_94 = 245;
                config.unk_98 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 2, 6, 0);
                config.unk_9C = 0.15f;
                config.unk_A0 = 0.2f;
                config.unk_A4 = 0.2f;
                config.unk_A8 = 0xFFFFFFFF;
                *entry = config;
            }
        }
        Handle_InitArray(D_L17_0032D438, 1);
        Handle_InitArray(g_l06rSoundHandle, 28);
        Handle_InitArray(g_rssSoundHandle, 11);
        {
            FlareConfig *entry = g_AttentionGetter_flareConfig;
            *entry = (FlareConfig){
                .unk_00 = 13,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
                .unk_08 = 1.2f, .unk_10 = 0.7853982f * (1.0f / 25.0f),
                .unk_14 = 1.0471976f * (1.0f / 25.0f), .unk_18 = 0.1f, .unk_1C = 0.2f,
                .unk_20 = 7.853981f * (1.0f / 25.0f), .unk_24 = 1.0f, .unk_28 = 1.0f,
                .unk_2C = 31.415926f * (1.0f / 25.0f), .unk_30 = 0.2f, .unk_34 = 0.4f,
                .unk_38 = 0.6f, .unk_40 = 0x00400000, .unk_44 = 64, .unk_48 = 0x00400040,
                .unk_4C = 0xFFFFFF80, .unk_60 = -20.943952f * (1.0f / 25.0f), .unk_64 = 1.0f,
                .unk_68 = 1.0f, .unk_6C = 6.2831855f * (1.0f / 25.0f), .unk_70 = 0.05f,
                .unk_74 = 0.1f, .unk_78 = 0.7f, .unk_7C = 0x00400000, .unk_80 = 0x00800000,
                .unk_84 = 0x00400040, .unk_88 = 0x00800040, .unk_8C = 0x80FFFFFF
            };
            entry++;
            *entry = (FlareConfig){
                .unk_00 = 230,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
                .unk_08 = 1.2f, .unk_10 = 0.7853982f * (1.0f / 25.0f),
                .unk_14 = 1.0471976f * (1.0f / 25.0f), .unk_18 = 0.1f, .unk_1C = 0.2f,
                .unk_20 = 7.853981f * (1.0f / 25.0f), .unk_24 = 1.0f, .unk_28 = 1.0f,
                .unk_2C = 31.415926f * (1.0f / 25.0f), .unk_30 = 0.2f, .unk_34 = 0.4f,
                .unk_38 = 0.6f, .unk_40 = 0x00400000, .unk_44 = 64, .unk_48 = 0x00400040,
                .unk_4C = 0xFFFFFF80, .unk_60 = -20.943952f * (1.0f / 25.0f), .unk_64 = 1.0f,
                .unk_68 = 1.0f, .unk_6C = 6.2831855f * (1.0f / 25.0f), .unk_70 = 0.05f,
                .unk_74 = 0.1f, .unk_78 = 0.7f, .unk_7C = 0x00400000, .unk_80 = 0x00800000,
                .unk_84 = 0x00400040, .unk_88 = 0x00800040, .unk_8C = 0x80FFFFFF
            };
            entry++;
            *entry = (FlareConfig){
                .unk_00 = 12,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
                .unk_08 = 1.2f, .unk_10 = 0.7853982f * (1.0f / 25.0f),
                .unk_14 = 1.0471976f * (1.0f / 25.0f), .unk_18 = 0.1f, .unk_1C = 0.2f,
                .unk_20 = 7.853981f * (1.0f / 25.0f), .unk_24 = 1.0f, .unk_28 = 1.0f,
                .unk_2C = 31.415926f * (1.0f / 25.0f), .unk_30 = 0.2f, .unk_34 = 0.4f,
                .unk_38 = 0.6f, .unk_40 = 0x00400000, .unk_44 = 64, .unk_48 = 0x00400040,
                .unk_4C = 0xFFFFFF80, .unk_60 = -20.943952f * (1.0f / 25.0f), .unk_64 = 1.0f,
                .unk_68 = 1.0f, .unk_6C = 6.2831855f * (1.0f / 25.0f), .unk_70 = 0.05f,
                .unk_74 = 0.1f, .unk_78 = 0.7f, .unk_7C = 0x00400000, .unk_80 = 0x00800000,
                .unk_84 = 0x00400040, .unk_88 = 0x00800040, .unk_8C = 0x80FFFFFF
            };
            entry++;
        }
    }
}
