/* func_L02_108150 -- 10320 bytes.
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
extern float sinf(float x);
extern float cosf(float x);
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int unk1, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);
extern void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);
extern const char _vt$10EffectType[];

typedef struct DirectionEntry {
    int unk_00;
    float unk_04;
    float unk_08;
} DirectionEntry;

typedef struct AngleTrigConfig {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    float unk_10;
    char unk_14;
    char unk_15;
    char unk_16;
    char unk_17;
    char unk_18;
    char unk_19;
    short unk_1A;
} AngleTrigConfig;

typedef struct EffectMaterialSet {
    const void *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
} EffectMaterialSet;

typedef struct LightningTreeConfig {
    int unk_00;
    int unk_04;
    unsigned char clear_08[0x40];
    float unk_48;
    float unk_4C;
    float unk_50;
    float unk_54;
    int unk_58;
    int unk_5C;
    int unk_60;
    int unk_64;
    float unk_68;
    float unk_6C;
    float unk_70;
    unsigned int unk_74;
} LightningTreeConfig;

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

typedef struct OrientedState {
    char unk_00[0x5C];
    Vec4 unk_5C;
} OrientedState;

typedef struct Teleport {
    int unk_00;
    int unk_04;
    const void * unk_08;
    char unk_0C[0x10];
    int unk_1C;
} Teleport;

extern Vec4 D_L02_003471C0;
extern Handle D_L02_003471D0[12][6];
extern Handle D_L02_00347410[3];
extern unsigned int g_Clank_GlowMat;
extern Handle D_L02_00347430[4];
extern Handle D_L02_00347450;
extern Handle D_L02_00347458;
extern Handle G_fountainPenSoundHandle[3];
extern Handle D_L02_00347478[4];
extern Handle D_L02_00347498;
extern AngleTrigConfig D_L02_003474A0;
extern LightningTreeConfig D_L02_003474C0[8];
extern LightningTreeConfig D_L02_00347880[8];
extern const float D_L02_00248A54;
extern LightningTreeConfig D_L02_00347C40;
extern DirectionEntry D_L02_00347CB8[6];
extern Handle g_lightningUmbrella_SoundHandles[4];
extern Handle D_L02_00347D20;
extern OrientedState D_L02_00347D28;
extern Handle D_L02_00347D98[7];
extern unsigned int D_L02_00347DD0;
extern float D_L02_00347DD4;
extern Handle D_L02_00347DD8[6];
extern unsigned int D_L02_00347E08;
extern unsigned int D_L02_00347E0C;
extern unsigned int D_L02_00347E10;
extern unsigned int D_L02_00347E14;
extern unsigned int D_L02_00347E18;
extern Handle D_L02_00347E20;
extern unsigned int D_L02_00347E28;
extern LightningTreeConfig g_ccLTConfig2;
extern EffectType ContagiousChargeType;
extern const char _vt$20ContagiousChargeType[];
extern EffectType FistStreakType;
extern const char _vt$14FistStreakType[];
extern Handle g_lightningStorm_SoundHandles[2];
extern LightningTreeConfig g_lsLTConfig2;
extern EffectType LightningStormType;
extern const char _vt$18LightningStormType[];
extern EffectType LightningTreeType;
extern const char _vt$17LightningTreeType[];
extern EffectType D_L02_00347F50;
extern const char _vt$23MobyColorAndFlashEffect[];
extern EffectType MobyFlameType;
extern const char _vt$13MobyFlameType[];
extern EffectType MobyShockedType;
extern const char _vt$15MobyShockedType[];
extern EffectType D_L02_00347F68;
extern const char _vt$9PunchCard[];
extern Teleport D_L02_00347F98;
extern EffectType TeleportType;
extern const char _vt$12TeleportType[];
extern FlareConfig g_AttentionGetter_flareConfig[3];
extern EffectMaterialSet D_L02_003481A8[13];
extern const char D_L02_00212860[];
extern const char D_L02_002129B8[];
extern const char D_L02_00212B10[];
extern const char D_L02_00212C68[];
extern const char D_L02_00212DC0[];
extern const char D_L02_00212F18[];
extern const char D_L02_00213070[];
extern const char D_L02_002131C8[];
extern const char D_L02_00213320[];
extern const char D_L02_00213478[];
extern const char D_L02_002135D0[];
extern const char _vt$8Teleport[];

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

static __inline__ void OrientedState_Init(OrientedState *self)
{
    Vec4_Init(&self->unk_5C, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void TeleportObject_Init(Teleport *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$8Teleport;
    self->unk_1C = 0;
}

void func_L02_108150(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L02_003471C0, 0.0f, 0.0f, 0.0f, 1.0f);
        {
            Handle (*row)[6] = D_L02_003471D0;
            int rows = 11;
            while (rows != -1) {
                {
                    Handle *element = *row;
                    int left = 5;
                    while (left != -1) {
                        Handle_Init(element);
                        element++;
                        left--;
                    }
                }
                row++;
                rows--;
            }
        }
        {
            Handle *element = D_L02_00347410;
            int left = 2;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        g_Clank_GlowMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 2);
        {
            Handle *element = D_L02_00347430;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L02_00347450);
        Handle_Init(&D_L02_00347458);
        {
            Handle *element = G_fountainPenSoundHandle;
            int left = 2;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L02_00347478;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L02_00347498);
        D_L02_003474A0 = (AngleTrigConfig){
            .unk_00 = sinf(0.34906587f), .unk_04 = cosf(0.34906587f), .unk_08 = sinf(0.17453294f),
            .unk_0C = cosf(0.17453294f), .unk_10 = 0.1f, .unk_14 = 1, .unk_16 = 1, .unk_17 = 1,
            .unk_18 = 1
        };
        {
            LightningTreeConfig *entry = D_L02_003474C0;
            *entry = (LightningTreeConfig){
                6, 11, {0}, -0.6108653f, 0.6108653f, 0.05f, 0.05f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
                0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                6, 11, {0}, -0.6108653f, 0.6108653f, 0.075f, 0.075f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
                0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                6, 11, {0}, -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
                0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                6, 11, {0}, -0.6108653f, 0.6108653f, 0.075f, 0.2f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
                0xFFFF5599
            };
            entry++;
            *entry = (LightningTreeConfig){
                6, 11, {0}, -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
                0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                6, 11, {0}, -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
                0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                6, 11, {0}, -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
                0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                6, 11, {0}, -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
                0xFFFF9999
            };
            entry++;
        }
        {
            LightningTreeConfig *entry = D_L02_00347880;
            *entry = (LightningTreeConfig){
                1, 3, {0}, D_L02_00248A54, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                1, 3, {0}, D_L02_00248A54, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                1, 3, {0}, D_L02_00248A54, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                1, 3, {0}, D_L02_00248A54, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFF5599FF
            };
            entry++;
            *entry = (LightningTreeConfig){
                1, 3, {0}, D_L02_00248A54, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                1, 3, {0}, D_L02_00248A54, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                1, 3, {0}, D_L02_00248A54, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                1, 3, {0}, D_L02_00248A54, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
            };
            entry++;
        }
        D_L02_00347C40 = (LightningTreeConfig){
            1, 1, {0}, -0.2617994f, 0.2617994f, 1.25f, 1.5f, 3, 3, 4, 4, 0.1f, 0.02f, 0.02f, 0xFFFF9999
        };
        {
            DirectionEntry *entry = D_L02_00347CB8;
            *entry = (DirectionEntry){
                .unk_04 = cosf(1.0471976f), .unk_08 = sinf(1.0471976f)
            };
            entry++;
            *entry = (DirectionEntry){
                .unk_04 = cosf(2.0943952f), .unk_08 = sinf(2.0943952f)
            };
            entry++;
            *entry = (DirectionEntry){
                .unk_04 = cosf(3.1415927f), .unk_08 = sinf(3.1415927f)
            };
            entry++;
            *entry = (DirectionEntry){
                .unk_04 = cosf(4.1887903f), .unk_08 = sinf(4.1887903f)
            };
            entry++;
            *entry = (DirectionEntry){
                .unk_04 = cosf(5.235988f), .unk_08 = sinf(5.235988f)
            };
            entry++;
            *entry = (DirectionEntry){
                .unk_04 = cosf(0.0f), .unk_08 = sinf(0.0f)
            };
            entry++;
        }
        {
            Handle *element = g_lightningUmbrella_SoundHandles;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L02_00347D20);
        OrientedState_Init(&D_L02_00347D28);
        {
            Handle *element = D_L02_00347D98;
            int left = 6;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L02_00347DD0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 0, 0, 0, 1, 10, 2);
        D_L02_00347DD4 = 1.0f;
        {
            Handle *element = D_L02_00347DD8;
            int left = 5;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L02_00347E08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 2);
        D_L02_00347E0C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 2);
        D_L02_00347E10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 1, 1, 0, 1, 10, 2);
        D_L02_00347E14 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, -2, 0, 0, 1, 1, 0, 1, 8, 2);
        D_L02_00347E18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, -2, 0, 0, 1, 1, 0, 1, 8, 2);
        Handle_Init(&D_L02_00347E20);
        D_L02_00347E28 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 1, 1, 0, 1, 10, 2);
        g_ccLTConfig2 = (LightningTreeConfig){
            4, 8, {0}, D_L02_00248A54, 0, 1.5f, 2.0f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
        };
        EffectType_Init(&ContagiousChargeType);
        ContagiousChargeType.vtable = _vt$20ContagiousChargeType;
        EffectType_Init(&FistStreakType);
        FistStreakType.vtable = _vt$14FistStreakType;
        {
            Handle *element = g_lightningStorm_SoundHandles;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        g_lsLTConfig2 = (LightningTreeConfig){
            4, 8, {0}, -0.017453292f, 0.017453292f, 3.5f, 4.5f, 3, 3, 3, 4, 0.1f, 0.35f, 0.36f,
            0xFFFF9999
        };
        EffectType_Init(&LightningStormType);
        LightningStormType.vtable = _vt$18LightningStormType;
        EffectType_Init(&LightningTreeType);
        LightningTreeType.vtable = _vt$17LightningTreeType;
        EffectType_Init(&D_L02_00347F50);
        D_L02_00347F50.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&MobyFlameType);
        MobyFlameType.vtable = _vt$13MobyFlameType;
        EffectType_Init(&MobyShockedType);
        MobyShockedType.vtable = _vt$15MobyShockedType;
        EffectType_Init(&D_L02_00347F68);
        D_L02_00347F68.vtable = _vt$9PunchCard;
        TeleportObject_Init(&D_L02_00347F98);
        EffectType_Init(&TeleportType);
        TeleportType.vtable = _vt$12TeleportType;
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
        {
            EffectMaterialSet *entry = D_L02_003481A8;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00212860, .unk_04 = 235,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 239,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 240,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 237,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_002129B8, .unk_04 = 235,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 239,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 240,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 237,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00212B10, .unk_04 = 235,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 239,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 240,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 237,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00212C68, .unk_04 = -1, .unk_0C = -1, .unk_14 = -1, .unk_1C = 237,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00212DC0, .unk_04 = 236,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 242,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 241,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 238,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00212C68, .unk_04 = -1, .unk_0C = -1, .unk_14 = -1, .unk_1C = 238,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_002129B8, .unk_04 = 235,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 239,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 240,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 237,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00212F18, .unk_04 = 285,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 285,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 285,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 194,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00213070, .unk_04 = 285,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 285,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 285,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 194,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_002131C8, .unk_04 = 285,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 285,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 285,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 194,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00213320, .unk_04 = 285,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 285,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 285,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 194,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_00213478, .unk_04 = 75,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 3, 6, 0),
                .unk_0C = 75,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
                .unk_14 = 75,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
                .unk_1C = 17,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = &D_L02_002135D0, .unk_04 = 236,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
                .unk_0C = 242,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_14 = 241,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
                .unk_1C = 88,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(12, 0, 0, 1, 1, 1, 0, 7, 10, 2)
            };
            entry++;
        }
    }
}
