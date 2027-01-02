/* func_L27_102D80 -- 3204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Static initialisation of the level's unity-build translation unit: runs the
 * constructors of its global objects in declaration order (materials, angle
 * constants, object handles, move and effect configurations, effect types).
 */

typedef struct Handle { void *object; unsigned int id; } Handle;
typedef struct AngleConst { float value; } AngleConst;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct EffectType { int unk_00; const void *vtable; } EffectType;
extern float cosf(float x);
extern float sinf(float x);
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int unk1, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);
extern void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);
extern const char _vt$10EffectType[];
extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);

#define DEGREES(x) ((x) * 3.14159265f / 180.0f)

/* Units per second. The plane flies in from x = -100 to -45.871 and out from 51.258 to 100. */
#define PLANE_SPEED 50.0f

typedef struct Config50 {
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
    int unk_40;
    float unk_44;
    float unk_48;
    float unk_4C;
} Config50;

typedef struct Config34 {
    int unk_00;
    float unk_04;
    int unk_08;
    int unk_0C;
    float unk_10;
    unsigned int unk_14;
    int unk_18;
    int unk_1C;
    float unk_20;
    float unk_24;
    float unk_28;
    float unk_2C;
    float unk_30;
} Config34;

typedef struct MoveSound {
    int unk_00;
    int unk_04;
    Handle handle;
} MoveSound;

typedef struct MoveConfig {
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
    int unk_34[2];
    MoveSound unk_3C[2];
    int unk_5C[6];
    int unk_74;
    int unk_78;
    int unk_7C;
    int unk_80;
    int unk_84;
    int unk_88;
    float unk_8C;
    int unk_90;
    float unk_94;
    float unk_98;
    int unk_9C;
    int unk_A0;
    int unk_A4;
    float unk_A8;
    float unk_AC;
    float unk_B0;
    float unk_B4;
    unsigned int unk_B8;
    int unk_BC;
    int unk_C0;
    const void *unk_C4;
    float unk_C8;
    int unk_CC;
    int unk_D0;
    const void *unk_D4;
    float unk_D8;
    float unk_DC;
    float unk_E0;
    float unk_E4;
    float unk_E8;
    int unk_EC;
} MoveConfig;

typedef struct Config34A {
    int unk_00;
    int unk_04;
    float unk_08;
    float unk_0C;
    unsigned int unk_10;
    float unk_14;
    float unk_18;
    float unk_1C;
    float unk_20;
    float unk_24;
    float unk_28;
    float unk_2C;
    float unk_30;
} Config34A;

typedef struct BoneOrbiter {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C[10];
} BoneOrbiter;

typedef struct GooSplash {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C[20];
    int unk_5C;
    int unk_60;
} GooSplash;

extern Vec4 D_L27_0033F430;
extern AngleConst D_L27_0033F440;
extern AngleConst D_L27_0033F444;
extern AngleConst D_L27_0033F448;
extern AngleConst D_L27_0033F44C;
extern unsigned int D_L27_0033F450;
extern unsigned int D_L27_0033F454;
extern unsigned int D_L27_0033F458;
extern AngleConst D_L27_0033F45C;
extern AngleConst D_L27_0033F460;
extern Handle g_boltActor[5];
extern Handle D_L27_00340F68;
extern Handle D_L27_00340F70;
extern Handle D_L27_00340F78[2];
extern Handle D_L27_00340F88[2];
extern Handle D_L27_00340F98;
extern Handle D_L27_00340FA0[5];
extern float D_L27_00340FC8;
extern float D_L27_00340FCC;
extern unsigned int D_L27_00340FD0;
extern const int G_invalidSoundHandle;
extern float D_L27_00340FD4;
extern const float D_L27_00242A20[];
extern Config50 D_L27_00340FD8;
extern Handle D_L27_00341028;
extern Handle D_L27_00341030[9];
extern unsigned int D_L27_00341078;
extern const char D_L27_002423B8[];
extern unsigned int D_L27_0034107C;
extern unsigned int D_L27_00341080;
extern Config34 D_L27_00341088;
extern Handle G_gcpSoundHandle[2];
extern Handle g_gcpMeleeSoundHandles[2];
extern unsigned int g_gqbFlashMaterial;
extern MoveConfig D_L27_003410E8;
extern MoveConfig D_L27_003411D8[1];
extern const char D_L27_00342538[];
extern const char D_L27_00342568[];
extern Config34A D_L27_003412C8;
extern Handle D_L27_00341300;
extern const char _vt$11BoneOrbiter[];
extern BoneOrbiter D_L27_00341308[14];
extern EffectType BoneOrbiterType;
extern const char _vt$15BoneOrbiterType[];
extern EffectType FistStreakType;
extern const char _vt$14FistStreakType[];
extern const char _vt$9GooSplash[];
extern GooSplash D_L27_003415F0[30];
extern EffectType GooSplashType;
extern const char _vt$13GooSplashType[];
extern EffectType D_L27_003421B0;
extern const char _vt$23MobyColorAndFlashEffect[];
extern EffectType D_L27_003421B8;
extern const char _vt$9PunchCard[];

/* Pictures per second. */
static __inline__ float FrameRate(void)
{
    return 25.0f;
}

static __inline__ void Handle_Init(Handle *handle)
{
    handle->object = 0;
    handle->id = -1;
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

static __inline__ void MoveConfig_Init(MoveConfig *self)
{
    MoveSound *element = self->unk_3C;
    int left = 1;

    while (left != -1) {
        Handle_Init(&element->handle);
        element++;
        left--;
    }
}

static __inline__ void BoneOrbiter_Init(BoneOrbiter *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$11BoneOrbiter;
}

static __inline__ void GooSplash_Init(GooSplash *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$9GooSplash;
    self->unk_5C = 0;
}

void func_L27_102D80(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L27_0033F430, 0.0f, 0.0f, 0.0f, 1.0f);
        D_L27_0033F440 = (AngleConst){ sinf(0.01f * 30.0f * (1.0f / 25.0f)) };
        D_L27_0033F444 = (AngleConst){ cosf(0.01f * 30.0f * (1.0f / 25.0f)) };
        D_L27_0033F448 = (AngleConst){ sinf(0.9f * (1.0f / 25.0f)) };
        D_L27_0033F44C = (AngleConst){ cosf(0.9f * (1.0f / 25.0f)) };
        D_L27_0033F450 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
        D_L27_0033F454 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
        D_L27_0033F458 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
        D_L27_0033F45C = (AngleConst){ sinf(3.0f * (1.0f / 25.0f)) };
        D_L27_0033F460 = (AngleConst){ cosf(3.0f * (1.0f / 25.0f)) };
        {
            Handle *element = g_boltActor;
            int left = 4;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L27_00340F68);
        Handle_Init(&D_L27_00340F70);
        {
            Handle *element = D_L27_00340F78;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L27_00340F88;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L27_00340F98);
        {
            Handle *element = D_L27_00340FA0;
            int left = 4;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L27_00340FC8 = 1.0f / ((100.0f - 45.871f) / PLANE_SPEED * FrameRate());
        D_L27_00340FCC = 1.0f / ((100.0f - 51.258f) / PLANE_SPEED * FrameRate());
        D_L27_00340FD0 = G_invalidSoundHandle;
        D_L27_00340FD4 = D_L27_00242A20[2] * 2.0f * 0.25f;
        D_L27_00340FD8 = (Config50){
            .unk_00 = 1.0f, .unk_04 = 1.0f, .unk_08 = D_L27_00242A20[0], .unk_0C = D_L27_00242A20[0],
            .unk_10 = 15.0f, .unk_14 = 25.0f, .unk_18 = 0.25f, .unk_1C = 60.0f, .unk_20 = 75.0f,
            .unk_24 = -0.4f, .unk_28 = -0.5f, .unk_2C = 0.01f, .unk_30 = DEGREES(270.0f) * (1.0f / 25.0f),
            .unk_34 = DEGREES(540.0f) * (1.0f / 25.0f), .unk_38 = DEGREES(45.0f) * (1.0f / 25.0f),
            .unk_3C = DEGREES(90.0f) * (1.0f / 25.0f), .unk_40 = 0x7F447F44,
            .unk_44 = 0.94f, .unk_48 = 0.95f, .unk_4C = 0.9f
        };
        Handle_Init(&D_L27_00341028);
        {
            Handle *element = D_L27_00341030;
            int left = 8;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L27_00341078 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L27_002423B8);
        D_L27_0034107C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        D_L27_00341080 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 1, 0, 0);
        D_L27_00341088 = (Config34){
            .unk_00 = 12, .unk_04 = 1.0f, .unk_08 = 1, .unk_0C = D_L27_00341080, .unk_10 = 0.25f,
            .unk_14 = 0xFFFFFFFF, .unk_1C = 8, .unk_20 = 0.15f, .unk_24 = 1.0f / (3.0f * 25.0f), .unk_28 = 0.1f,
            .unk_2C = 0.9f, .unk_30 = 1.0f
        };
        {
            Handle *element = G_gcpSoundHandle;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = g_gcpMeleeSoundHandles;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        g_gqbFlashMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, -2, 0, 1, 1, 1, 0, 3, 0, 0);
        MoveConfig_Init(&D_L27_003410E8);
        {
            MoveConfig *entry = D_L27_003411D8;
            MoveConfig config;

            memset(&config, 0, sizeof(config));
            config.unk_00 = 120.0f * (1.0f / 25.0f);
            config.unk_04 = 150.0f;
            config.unk_08 = 3.0f;
            config.unk_0C = 4;
            config.unk_10 = 7.6f;
            config.unk_14 = 4;
            config.unk_18 = 4;
            config.unk_1C = 8;
            config.unk_20 = 16488;
            config.unk_2C = 30.0f;
            config.unk_30 = 80.0f;
            Handle_Init(&config.unk_3C[0].handle);
            Handle_Init(&config.unk_3C[1].handle);
            config.unk_74 = 54;
            config.unk_80 = 19;
            config.unk_84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 3, 10, 0);
            config.unk_88 = 0x7FFFFFFF;
            config.unk_8C = 2.4f;
            config.unk_90 = 100;
            config.unk_94 = DEGREES(180.0f) * (1.0f / 25.0f);
            config.unk_98 = DEGREES(720.0f) * (1.0f / 25.0f);
            config.unk_9C = 246;
            config.unk_A0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 0, 0, 1, 6, 0);
            config.unk_A8 = 1.6f;
            config.unk_AC = 1.6f;
            config.unk_B0 = 3.0f;
            config.unk_B4 = 3.0f * (1.0f / 25.0f);
            config.unk_B8 = 0xFFFFFFFF;
            config.unk_BC = 283;
            config.unk_C0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 1, 10, 0);
            config.unk_C4 = D_L27_00342538;
            config.unk_C8 = 3.0f;
            config.unk_CC = 200;
            config.unk_D0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0);
            config.unk_D4 = D_L27_00342568;
            config.unk_D8 = 30.0f * (1.0f / 25.0f);
            config.unk_DC = 0.4f;
            config.unk_E0 = 0.6f;
            config.unk_E4 = 0.7f;
            config.unk_E8 = 1.0f;
            *entry = config;
        }
        D_L27_003412C8 = (Config34A){
            .unk_00 = 296,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 3, 10, 2),
            .unk_08 = 0.4f, .unk_0C = 0.5f, .unk_10 = 0xFFFFFFFF, .unk_14 = 1.0f, .unk_18 = 1.0f,
            .unk_1C = 40.0f, .unk_20 = 50.0f, .unk_24 = 1.0f / 25.0f, .unk_28 = 2.0f * (1.0f / 25.0f),
            .unk_2C = DEGREES(180.0f) * (1.0f / 25.0f), .unk_30 = DEGREES(360.0f) * (1.0f / 25.0f)
        };
        Handle_Init(&D_L27_00341300);
        {
            BoneOrbiter *element = D_L27_00341308;
            int left = 13;
            while (left != -1) {
                BoneOrbiter_Init(element);
                element++;
                left--;
            }
        }
        EffectType_Init(&BoneOrbiterType);
        BoneOrbiterType.vtable = _vt$15BoneOrbiterType;
        EffectType_Init(&FistStreakType);
        FistStreakType.vtable = _vt$14FistStreakType;
        {
            GooSplash *element = D_L27_003415F0;
            int left = 29;
            while (left != -1) {
                GooSplash_Init(element);
                element++;
                left--;
            }
        }
        EffectType_Init(&GooSplashType);
        GooSplashType.vtable = _vt$13GooSplashType;
        EffectType_Init(&D_L27_003421B0);
        D_L27_003421B0.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&D_L27_003421B8);
        D_L27_003421B8.vtable = _vt$9PunchCard;
    }
}
