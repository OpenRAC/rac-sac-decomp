/* func_L05_0FACA0 -- 2800 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static initialisation of the level's unity-build translation unit: runs the
 * constructors of its global objects in declaration order (materials, angle
 * constants, object handles, move and effect configurations, effect types).
 */

typedef struct Handle { void *object; unsigned int id; } Handle;
typedef struct AngleConst { float value; } AngleConst;
typedef struct DistanceConst { float value; } DistanceConst;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct EffectType { int unk_00; const void *vtable; } EffectType;
extern float cosf(float x);
extern float sinf(float x);
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int unk1, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);
extern void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);
extern const char _vt$10EffectType[];
extern int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);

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

typedef struct Config10 {
    int unk_00;
    int unk_04;
    Handle unk_08;
} Config10;

typedef struct ConfigF0 {
    int unk_00[15];
    Config10 unk_3C[2];
    int unk_5C[37];
} ConfigF0;

typedef struct ConfigF0A {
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
    int unk_34;
    int unk_38;
    int unk_3C;
    int unk_40;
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
} ConfigF0A;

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

typedef struct OrientedState {
    int unk_00[23];
    Vec4 unk_5C;
} OrientedState;

typedef struct BoneOrbiter {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C[10];
} BoneOrbiter;

extern Vec4 D_L05_00334E20;
extern AngleConst D_L05_00334E30;
extern AngleConst D_L05_00334E34;
extern AngleConst D_L05_00334E38;
extern AngleConst D_L05_00334E3C;
extern unsigned int D_L05_00334E40;
extern unsigned int D_L05_00334E44;
extern unsigned int D_L05_00334E48;
extern AngleConst D_L05_00334E4C;
extern AngleConst D_L05_00334E50;
extern Handle g_boltActor[5];
extern unsigned int D_L05_00336954;
extern const char D_L05_00237F38[];
extern unsigned int D_L05_00336958;
extern unsigned int D_L05_0033695C;
extern Config34 D_L05_00336960;
extern Handle G_gcpSoundHandle[2];
extern Handle g_gcpMeleeSoundHandles[2];
extern unsigned int g_gqbFlashMaterial;
extern ConfigF0 D_L05_003369C0;
extern ConfigF0A D_L05_00336AB0[1];
extern const char D_L05_00337460[];
extern const char D_L05_00337490[];
extern Config34A D_L05_00336BA0;
extern Handle D_L05_00336BD8[2];
extern Handle D_L05_00336BE8;
extern Handle D_L05_00336BF0;
extern OrientedState D_L05_00336BF8;
extern DistanceConst D_L05_00336C64;
extern const float D_L05_00238E38;
extern DistanceConst D_L05_00336C68;
extern Handle D_L05_00336C70[5];
extern Handle D_L05_00336C98;
extern float D_L05_00336CA0;
extern const float D_L05_00239128[];
extern Handle D_L05_00336CA8;
extern Handle D_L05_00336CB0;
extern Handle D_L05_00336CB8;
extern const char _vt$11BoneOrbiter[];
extern BoneOrbiter D_L05_00336CC0[14];
extern EffectType BoneOrbiterType;
extern const char _vt$15BoneOrbiterType[];
extern EffectType g_electric_for_init;
extern const char _vt$14ElectricEffect[];
extern EffectType FistStreakType;
extern const char _vt$14FistStreakType[];
extern EffectType D_L05_00336FB0;
extern const char _vt$23MobyColorAndFlashEffect[];
extern EffectType D_L05_00336FB8;
extern const char _vt$9PunchCard[];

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

static __inline__ void Config10_Init(Config10 *self)
{
    Handle_Init(&self->unk_08);
}

static __inline__ void ConfigF0_Init(ConfigF0 *self)
{
    Config10 *element = self->unk_3C;
    int left = 1;
    while (left != -1) {
        Config10_Init(element);
        element++;
        left--;
    }
}

static __inline__ void OrientedState_Init(OrientedState *self)
{
    Vec4_Init(&self->unk_5C, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void BoneOrbiter_Init(BoneOrbiter *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$11BoneOrbiter;
}

void func_L05_0FACA0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L05_00334E20, 0.0f, 0.0f, 0.0f, 1.0f);
        D_L05_00334E30 = (AngleConst){ sinf(0.01f) };
        D_L05_00334E34 = (AngleConst){ cosf(0.01f) };
        D_L05_00334E38 = (AngleConst){ sinf(0.030000001f) };
        D_L05_00334E3C = (AngleConst){ cosf(0.030000001f) };
        D_L05_00334E40 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
        D_L05_00334E44 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
        D_L05_00334E48 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
        D_L05_00334E4C = (AngleConst){ sinf(0.10000001f) };
        D_L05_00334E50 = (AngleConst){ cosf(0.10000001f) };
        {
            Handle *element = g_boltActor;
            int left = 4;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L05_00336954 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L05_00237F38);
        D_L05_00336958 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        D_L05_0033695C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 1, 0, 0);
        D_L05_00336960 = (Config34){
            .unk_00 = 12, .unk_04 = 1.0f, .unk_08 = 1, .unk_0C = D_L05_0033695C, .unk_10 = 0.25f,
            .unk_14 = 0xFFFFFFFF, .unk_1C = 8, .unk_20 = 0.15f, .unk_24 = 0.011111111f, .unk_28 = 0.1f,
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
        ConfigF0_Init(&D_L05_003369C0);
        {
            ConfigF0A *entry = D_L05_00336AB0;
            ConfigF0A object = {0};
            object.unk_00 = 4.0f;
            object.unk_04 = 150.0f;
            object.unk_08 = 3.0f;
            object.unk_0C = 4;
            object.unk_10 = 7.6f;
            object.unk_14 = 4;
            object.unk_18 = 4;
            object.unk_1C = 8;
            object.unk_20 = 16488;
            object.unk_2C = 30.0f;
            object.unk_30 = 80.0f;
            Handle_Init(&object.unk_44);
            Handle_Init(&object.unk_54);
            object.unk_74 = 54;
            object.unk_80 = 19;
            object.unk_84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 3, 10, 0);
            object.unk_88 = 0x7FFFFFFF;
            object.unk_8C = 2.4f;
            object.unk_90 = 100;
            object.unk_94 = 0.104719765f;
            object.unk_98 = 0.41887906f;
            object.unk_9C = 246;
            object.unk_A0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 0, 0, 1, 6, 0);
            object.unk_A8 = 1.6f;
            object.unk_AC = 1.6f;
            object.unk_B0 = 3.0f;
            object.unk_B4 = 0.10000001f;
            object.unk_B8 = 0xFFFFFFFF;
            object.unk_BC = 283;
            object.unk_C0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 1, 10, 0);
            object.unk_C4 = D_L05_00337460;
            object.unk_C8 = 3.0f;
            object.unk_CC = 200;
            object.unk_D0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0);
            object.unk_D4 = D_L05_00337490;
            object.unk_D8 = 1.0f;
            object.unk_DC = 0.4f;
            object.unk_E0 = 0.6f;
            object.unk_E4 = 0.7f;
            object.unk_E8 = 1.0f;
            *entry = object;
        }
        D_L05_00336BA0 = (Config34A){
            .unk_00 = 296,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 3, 10, 2),
            .unk_08 = 0.4f, .unk_0C = 0.5f, .unk_10 = 0xFFFFFFFF, .unk_14 = 1.0f, .unk_18 = 1.0f,
            .unk_1C = 40.0f, .unk_20 = 50.0f, .unk_24 = 0.033333335f, .unk_28 = 0.06666667f,
            .unk_2C = 0.104719765f, .unk_30 = 0.20943953f
        };
        {
            Handle *element = D_L05_00336BD8;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L05_00336BE8);
        Handle_Init(&D_L05_00336BF0);
        OrientedState_Init(&D_L05_00336BF8);
        D_L05_00336C64 = (DistanceConst){ D_L05_00238E38 + 9.0f };
        D_L05_00336C68 = (DistanceConst){ D_L05_00238E38 + 1.5f };
        {
            Handle *element = D_L05_00336C70;
            int left = 4;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L05_00336C98);
        D_L05_00336CA0 = (1.0f / D_L05_00239128[1]);
        Handle_Init(&D_L05_00336CA8);
        Handle_Init(&D_L05_00336CB0);
        Handle_Init(&D_L05_00336CB8);
        {
            BoneOrbiter *element = D_L05_00336CC0;
            int left = 13;
            while (left != -1) {
                BoneOrbiter_Init(element);
                element++;
                left--;
            }
        }
        EffectType_Init(&BoneOrbiterType);
        BoneOrbiterType.vtable = _vt$15BoneOrbiterType;
        EffectType_Init(&g_electric_for_init);
        g_electric_for_init.vtable = _vt$14ElectricEffect;
        EffectType_Init(&FistStreakType);
        FistStreakType.vtable = _vt$14FistStreakType;
        EffectType_Init(&D_L05_00336FB0);
        D_L05_00336FB0.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&D_L05_00336FB8);
        D_L05_00336FB8.vtable = _vt$9PunchCard;
    }
}
