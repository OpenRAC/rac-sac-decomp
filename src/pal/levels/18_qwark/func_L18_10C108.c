/* func_L18_10C108 -- 4692 bytes.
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
extern Handle *func_L01_1620F0(Handle *self);
extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);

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
    int unk_34[4];
    Handle unk_44;
    unsigned int unk_4C;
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
} MoveConfig;

typedef struct BoneComponents {
    Vec4 unk_00;
    int unk_10[8];
} BoneComponents;

typedef struct DeathSparkles {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
} DeathSparkles;

typedef struct GooSplash {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C[20];
    int unk_5C;
    int unk_60;
} GooSplash;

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

extern Vec4 D_L18_00349430;
extern Handle D_L18_00349440[4];
extern AngleConst D_L18_00349460;
extern AngleConst D_L18_00349464;
extern AngleConst D_L18_00349468;
extern AngleConst D_L18_0034946C;
extern unsigned int D_L18_00349470;
extern unsigned int D_L18_00349474;
extern unsigned int D_L18_00349478;
extern AngleConst D_L18_0034947C;
extern AngleConst D_L18_00349480;
extern Handle g_boltActor[5];
extern unsigned int D_L18_0034AF84;
extern const char D_L18_0024BBC0[];
extern unsigned int D_L18_0034AF88;
extern float D_L18_0034AF8C;
extern float D_L18_0024C908[];
extern unsigned int D_L18_0034AF90;
extern const char D_L18_0024BBD8[];
extern unsigned int D_L18_0034AF94;
extern const char D_L18_0024BBF0[];
extern unsigned int D_L18_0034AF98;
extern const char D_L18_0024BC08[];
extern unsigned int D_L18_0034AF9C;
extern const char D_L18_0024BC20[];
extern unsigned int D_L18_0034AFA0;
extern const char D_L18_0024BC38[];
extern unsigned int D_L18_0034AFA4;
extern const char D_L18_0024BC50[];
extern unsigned int D_L18_0034AFA8;
extern const char D_L18_0024BC68[];
extern Handle D_L18_0034AFB0;
extern Handle D_L18_0034AFB8;
extern Handle D_L18_0034AFC0[7];
extern Handle D_L18_0034AFF8[2];
extern MoveConfig D_L18_0034B008;
extern const char D_L18_00214518[];
extern const char D_L18_0024D238[];
extern MoveConfig D_L18_0034B0F8;
extern const char D_L18_00214548[];
extern Handle D_L18_0034B1E8[12][6];
extern Handle D_L18_0034B428[1];
extern BoneComponents boneComponents[64];
extern Handle D_L18_0034C030;
extern const char _vt$13DeathSparkles[];
extern DeathSparkles D_L18_0034C038[31];
extern EffectType DeathSparklesType;
extern const char _vt$17DeathSparklesType[];
extern EffectType FistStreakType;
extern const char _vt$14FistStreakType[];
extern const char _vt$9GooSplash[];
extern GooSplash D_L18_0034C3B0[30];
extern EffectType GooSplashType;
extern const char _vt$13GooSplashType[];
extern EffectType D_L18_0034CF70;
extern const char _vt$9PunchCard[];
extern FlareConfig g_AttentionGetter_flareConfig[3];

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

static __inline__ void BoneComponents_Init(BoneComponents *self)
{
    Vec4_Init(&self->unk_00, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void DeathSparkles_Init(DeathSparkles *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$13DeathSparkles;
}

static __inline__ void GooSplash_Init(GooSplash *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$9GooSplash;
    self->unk_5C = 0;
}

static __inline__ void ZeroMemory(void *object, unsigned int size)
{
    memset(object, 0, size);
}

/* Zeroes a configuration and returns it. */
static __inline__ MoveConfig *MoveConfig_Clear(MoveConfig *self)
{
    ZeroMemory(self, sizeof(*self));
    return self;
}

static __inline__ MoveConfig MoveConfig_MakeFirst(void)
{
    MoveConfig config;
    MoveConfig *self = MoveConfig_Clear(&config);

    config.unk_00 = 60.0f * (1.0f / 25.0f);
    config.unk_04 = 50.0f;
    config.unk_08 = 1.0f;
    config.unk_0C = 4;
    config.unk_10 = 7.6f;
    config.unk_14 = 4;
    config.unk_18 = 1;
    config.unk_1C = 1;
    config.unk_20 = 16488;
    config.unk_28 = 1;
    config.unk_2C = 15.0f;
    config.unk_30 = 40.0f;
    func_L01_1620F0(&self->unk_44);
    config.unk_4C = 0x8D506644;
    config.unk_50 = 0x3A3DADA1;
    func_L01_1620F0(&self->unk_54);
    config.unk_74 = 54;
    config.unk_80 = 19;
    config.unk_84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 3, 10, 0);
    config.unk_88 = 0x7FFFFFFF;
    config.unk_8C = 1.2f;
    config.unk_90 = 100;
    config.unk_94 = 3.1415927f * (1.0f / 25.0f);
    config.unk_98 = 12.566371f * (1.0f / 25.0f);
    config.unk_9C = 246;
    config.unk_A0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 0, 0, 1, 6, 0);
    config.unk_A8 = 0.8f;
    config.unk_AC = 0.8f;
    config.unk_B0 = 3.0f;
    config.unk_B4 = 3.0f * (1.0f / 25.0f);
    config.unk_B8 = 0xFFFFFFFF;
    config.unk_BC = 283;
    config.unk_C0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 1, 10, 0);
    config.unk_C4 = D_L18_00214518;
    config.unk_C8 = 1.5f;
    config.unk_CC = 200;
    config.unk_D0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0);
    config.unk_D4 = D_L18_0024D238;
    config.unk_D8 = 30.0f * (1.0f / 25.0f);
    config.unk_DC = 0.2f;
    config.unk_E0 = 0.3f;
    config.unk_E4 = 0.7f;
    config.unk_E8 = 1.0f;
    return config;
}

static __inline__ MoveConfig MoveConfig_MakeSecond(void)
{
    MoveConfig config;
    MoveConfig *self = MoveConfig_Clear(&config);

    config.unk_00 = 60.0f * (1.0f / 25.0f);
    config.unk_04 = 50.0f;
    config.unk_08 = 1.0f;
    config.unk_0C = 4;
    config.unk_10 = 7.6f;
    config.unk_14 = 4;
    config.unk_18 = 1;
    config.unk_1C = 1;
    config.unk_20 = 16488;
    config.unk_28 = 1;
    config.unk_2C = 20.0f;
    config.unk_30 = 40.0f;
    func_L01_1620F0(&self->unk_44);
    func_L01_1620F0(&self->unk_54);
    config.unk_74 = 52;
    config.unk_80 = 259;
    config.unk_84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 3, 10, 0);
    config.unk_88 = 0x7FFFFFFF;
    config.unk_8C = 1.2f;
    config.unk_90 = 100;
    config.unk_94 = 3.1415927f * (1.0f / 25.0f);
    config.unk_98 = 12.566371f * (1.0f / 25.0f);
    config.unk_9C = 247;
    config.unk_A0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 0, 0, 1, 6, 0);
    config.unk_A8 = 0.8f;
    config.unk_AC = 0.8f;
    config.unk_B0 = 3.0f;
    config.unk_B4 = 3.0f * (1.0f / 25.0f);
    config.unk_B8 = 0xFFFFFFFF;
    config.unk_BC = 283;
    config.unk_C0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 1, 10, 0);
    config.unk_C4 = D_L18_00214548;
    config.unk_C8 = 5.0f;
    config.unk_CC = 201;
    config.unk_D0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0);
    config.unk_D4 = D_L18_0024D238;
    config.unk_D8 = 15.0f * (1.0f / 25.0f);
    config.unk_DC = 0.2f;
    config.unk_E0 = 0.3f;
    config.unk_E4 = 0.7f;
    config.unk_E8 = 1.0f;
    return config;
}

void func_L18_10C108(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L18_00349430, 0.0f, 0.0f, 0.0f, 1.0f);
        {
            Handle *element = D_L18_00349440;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L18_00349460 = (AngleConst){ sinf(0.01f * 30.0f * (1.0f / 25.0f)) };
        D_L18_00349464 = (AngleConst){ cosf(0.01f * 30.0f * (1.0f / 25.0f)) };
        D_L18_00349468 = (AngleConst){ sinf(0.9f * (1.0f / 25.0f)) };
        D_L18_0034946C = (AngleConst){ cosf(0.9f * (1.0f / 25.0f)) };
        D_L18_00349470 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
        D_L18_00349474 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
        D_L18_00349478 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
        D_L18_0034947C = (AngleConst){ sinf(3.0f * (1.0f / 25.0f)) };
        D_L18_00349480 = (AngleConst){ cosf(3.0f * (1.0f / 25.0f)) };
        {
            Handle *element = g_boltActor;
            int left = 4;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L18_0034AF84 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L18_0024BBC0);
        D_L18_0034AF88 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        D_L18_0034AF8C = (D_L18_0024C908[6] * 0.25f) * (D_L18_0024C908[6] * 0.25f);
        D_L18_0034AF90 = GenerateHash32__7ApeHashPCc(D_L18_0024BBD8);
        D_L18_0034AF94 = GenerateHash32__7ApeHashPCc(D_L18_0024BBF0);
        D_L18_0034AF98 = GenerateHash32__7ApeHashPCc(D_L18_0024BC08);
        D_L18_0034AF9C = GenerateHash32__7ApeHashPCc(D_L18_0024BC20);
        D_L18_0034AFA0 = GenerateHash32__7ApeHashPCc(D_L18_0024BC38);
        D_L18_0034AFA4 = GenerateHash32__7ApeHashPCc(D_L18_0024BC50);
        D_L18_0034AFA8 = GenerateHash32__7ApeHashPCc(D_L18_0024BC68);
        Handle_Init(&D_L18_0034AFB0);
        Handle_Init(&D_L18_0034AFB8);
        {
            Handle *element = D_L18_0034AFC0;
            int left = 6;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L18_0034AFF8;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L18_0034B008 = MoveConfig_MakeFirst();
        D_L18_0034B0F8 = MoveConfig_MakeSecond();
        {
            Handle (*row)[6] = D_L18_0034B1E8;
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
            Handle *element = D_L18_0034B428;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            BoneComponents *element = boneComponents;
            int left = 63;
            while (left != -1) {
                BoneComponents_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L18_0034C030);
        {
            DeathSparkles *element = D_L18_0034C038;
            int left = 30;
            while (left != -1) {
                DeathSparkles_Init(element);
                element++;
                left--;
            }
        }
        EffectType_Init(&DeathSparklesType);
        DeathSparklesType.vtable = _vt$17DeathSparklesType;
        EffectType_Init(&FistStreakType);
        FistStreakType.vtable = _vt$14FistStreakType;
        {
            GooSplash *element = D_L18_0034C3B0;
            int left = 29;
            while (left != -1) {
                GooSplash_Init(element);
                element++;
                left--;
            }
        }
        EffectType_Init(&GooSplashType);
        GooSplashType.vtable = _vt$13GooSplashType;
        EffectType_Init(&D_L18_0034CF70);
        D_L18_0034CF70.vtable = _vt$9PunchCard;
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
