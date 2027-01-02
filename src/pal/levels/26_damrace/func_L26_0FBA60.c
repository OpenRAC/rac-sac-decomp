/* func_L26_0FBA60 -- 6476 bytes.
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
    int unk_4C;
    int unk_50;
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
extern Vec4 D_L26_003367A0;
extern Config40 D_L26_003367B0;
extern const float g_cvSpeedBrake;
extern const float g_cvSpeedMax;
extern Handle D_L26_003367F0[1];
extern Handle D_L26_003367F8[1];
extern Handle D_L26_00336800[1];
extern Config48 D_L26_00336808[8];
extern Block18 D_L26_00236EB8[];
extern Block18 D_L26_00236F00[];
extern Block18 D_L26_00236F48[];
extern Block18 D_L26_00236F90[];
extern Block18 D_L26_00236FD8[];
extern Block18 D_L26_00237020[];
extern Block18 D_L26_00237068[];
extern Block18 D_L26_002370B0[];
extern Handle D_L26_00336A48[1];
extern Handle D_L26_00336A50[2];
extern Handle D_L26_00336A60[1];
extern Handle D_L26_00336A68[1];
extern unsigned int D_L26_00336A70;
extern Handle D_L26_00336A78[4];
extern Handle D_L26_00336A98;
extern Handle D_L26_00336AA0[2];
extern unsigned int D_L26_00336AB0;
extern unsigned int D_L26_00336AB4;
extern EffectType g_electric_for_init;
extern const char _vt$14ElectricEffect[];
extern EffectType D_L26_00336AC0;
extern const char _vt$23MobyColorAndFlashEffect[];
extern EffectType mobyGlowType;
extern const char _vt$12MobyGlowType[];
extern const char _vt$8MobyGlow[];
extern MobyGlow D_L26_00336AD0[16];
extern unsigned int D_L26_00336CD0;
extern EffectType MobyShockedType;
extern const char _vt$15MobyShockedType[];
extern Config0C D_L26_00336CE0;
extern const char D_L26_00238CD0[];
extern const float G_yClampDist;
extern Config0C D_L26_00336CF0;
extern const char D_L26_00238D00[];
extern ConfigB0 D_L26_00336D00;
extern Handle D_L26_00336DB0[1];
extern Handle g_l09rSoundHandle[25];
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

void func_L26_0FBA60(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L26_003367A0, 0.0f, 0.0f, 0.0f, 1.0f);
        D_L26_003367B0 = (Config40){
            .unk_00 = g_cvSpeedBrake, .unk_04 = g_cvSpeedMax, .unk_08 = 7.0f * (1.0f / 25.0f),
            .unk_0C = 0.79188955f, .unk_10 = -10.0f * (1.0f / 25.0f) * (1.0f / 25.0f),
            .unk_14 = 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), .unk_18 = 30.0f * (1.0f / 25.0f),
            .unk_1C = 0.36787945f, .unk_20 = -10.0f * (1.0f / 25.0f),
            .unk_24 = 10.0f * (1.0f / 25.0f), .unk_28 = 14.0f * (1.0f / 25.0f),
            .unk_2C = 0.6270891f, .unk_30 = -10.0f * (1.0f / 25.0f) * (1.0f / 25.0f),
            .unk_34 = 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), .unk_38 = 2.0f * (1.0f / 25.0f),
            .unk_3C = 0.935507f
        };
        Handle_InitArray(D_L26_003367F0, 1);
        Handle_InitArray(D_L26_003367F8, 1);
        Handle_InitArray(D_L26_00336800, 1);
        {
            Config48 *entry = D_L26_00336808;
            *entry = (Config48){
                .unk_00 = D_L26_00236EB8[0], .unk_18 = D_L26_00236EB8[1], .unk_30 = D_L26_00236EB8[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L26_00236F00[0], .unk_18 = D_L26_00236F00[1], .unk_30 = D_L26_00236F00[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L26_00236F48[0], .unk_18 = D_L26_00236F48[1], .unk_30 = D_L26_00236F48[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L26_00236F90[0], .unk_18 = D_L26_00236F90[1], .unk_30 = D_L26_00236F90[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L26_00236FD8[0], .unk_18 = D_L26_00236FD8[1], .unk_30 = D_L26_00236FD8[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L26_00237020[0], .unk_18 = D_L26_00237020[1], .unk_30 = D_L26_00237020[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L26_00237068[0], .unk_18 = D_L26_00237068[1], .unk_30 = D_L26_00237068[2]
            };
            entry++;
            *entry = (Config48){
                .unk_00 = D_L26_002370B0[0], .unk_18 = D_L26_002370B0[1], .unk_30 = D_L26_002370B0[2]
            };
            entry++;
        }
        Handle_InitArray(D_L26_00336A48, 1);
        Handle_InitArray(D_L26_00336A50, 2);
        Handle_InitArray(D_L26_00336A60, 1);
        Handle_InitArray(D_L26_00336A68, 1);
        D_L26_00336A70 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        Handle_InitArray(D_L26_00336A78, 4);
        Handle_Init(&D_L26_00336A98);
        Handle_InitArray(D_L26_00336AA0, 2);
        D_L26_00336AB0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
        D_L26_00336AB4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
        EffectType_Init(&g_electric_for_init);
        g_electric_for_init.vtable = _vt$14ElectricEffect;
        EffectType_Init(&D_L26_00336AC0);
        D_L26_00336AC0.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&mobyGlowType);
        mobyGlowType.vtable = _vt$12MobyGlowType;
        MobyGlow_InitArray(D_L26_00336AD0, 16);
        D_L26_00336CD0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
        EffectType_Init(&MobyShockedType);
        MobyShockedType.vtable = _vt$15MobyShockedType;
        D_L26_00336CE0 = (Config0C){
            .unk_00 = 3, .unk_04 = D_L26_00238CD0, .unk_08 = G_yClampDist
        };
        D_L26_00336CF0 = (Config0C){
            .unk_00 = 5, .unk_04 = D_L26_00238D00, .unk_08 = G_yClampDist
        };
        {
            ConfigB0 *entry = &D_L26_00336D00;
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
                config.unk_20 = 16424;
                config.unk_2C = 1.0f;
                config.unk_30 = 2.0f;
                func_L01_1620F0(&config.unk_44);
                config.unk_4C = 0xFD27C2EC;
                config.unk_50 = 0x5BABDAEF;
                func_L01_1620F0(&config.unk_54);
                config.unk_74 = 19;
                config.unk_80 = 296;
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
        Handle_InitArray(D_L26_00336DB0, 1);
        Handle_InitArray(g_l09rSoundHandle, 25);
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
