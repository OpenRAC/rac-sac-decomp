/* func_L10_15B300 -- 31472 bytes.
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
typedef struct ApeArrayFlags { unsigned int pool : 8; unsigned int options : 24; } ApeArrayFlags;
typedef struct ApeArrayBase { void *unk_00; short unk_04; short unk_06; ApeArrayFlags flags; short unk_0C; int unk_10; } ApeArrayBase;
typedef struct EffectType { int unk_00; const void *vtable; } EffectType;
extern float cosf(float x);
extern float sinf(float x);
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int unk1, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);
extern void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);
extern const char _vt$10EffectType[];
typedef struct ConfigValues {
    int unk_00;
    int unk_04;
} ConfigValues;
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int count, void *allocator, int flag);
extern const ConfigValues *HenchbotShared_GetNavToConfigHop__Fv(void);
extern const ConfigValues *HenchbotShared_GetNavToConfigWalk__Fv(void);
extern int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);
extern void *func_L01_1620C8(void *self);
extern void *func_L01_1620F0(Handle *self);

typedef union Vec3f {
    struct {
        float x;
        float y;
        float z;
    } p;
    float v[3];
} Vec3f;

typedef struct WhipEmitterConfig {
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
    int unk_28;
    int unk_2C;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4C;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5C;
    int unk_60;
} WhipEmitterConfig;

typedef struct Config0C {
    int unk_00;
    int unk_04;
    float unk_08;
} Config0C;

typedef struct Config10 {
    const void *unk_00;
    const void *unk_04;
    int unk_08;
    int unk_0C;
} Config10;

typedef struct CharacterAnimConfig {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    float unk_28;
    int unk_2C;
    int unk_30;
    float unk_34;
    float unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
    short unk_48;
    short unk_4A;
    int unk_4C;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5C;
    int unk_60;
    int unk_64;
    int unk_68;
    int unk_6C;
    int unk_70;
    Vec3f unk_74;
    int unk_80;
    int unk_84;
    int unk_88;
    int unk_8C;
    int unk_90;
    int unk_94;
    int unk_98;
    int unk_9C;
    int unk_A0;
    int unk_A4;
    int unk_A8;
    int unk_AC;
    int unk_B0;
    int unk_B4;
    int unk_B8;
    int unk_BC;
    int unk_C0;
    int unk_C4;
    int unk_C8;
    int unk_CC;
    int unk_D0;
    int unk_D4;
    int unk_D8;
    int unk_DC;
    int unk_E0;
    int unk_E4;
    int unk_E8;
    int unk_EC;
    int unk_F0;
    int unk_F4;
    int unk_F8;
    int unk_FC;
    int unk_100;
    int unk_104;
    int unk_108;
    int unk_10C;
    int unk_110;
    int unk_114;
    int unk_118;
    int unk_11C;
    int unk_120;
    int unk_124;
    int unk_128;
    int unk_12C;
    int unk_130;
    int unk_134;
    int unk_138;
    int unk_13C;
    int unk_140;
    int unk_144;
    int unk_148;
    int unk_14C;
    int unk_150;
    int unk_154;
    int unk_158;
    int unk_15C;
    int unk_160;
    int unk_164;
    int unk_168;
    int unk_16C;
    int unk_170;
    int unk_174;
    int unk_178;
    int unk_17C;
} CharacterAnimConfig;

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

typedef struct DirectionEntry {
    int unk_00;
    float unk_04;
    float unk_08;
} DirectionEntry;

typedef struct Config1A0 {
    int unk_00;
    int unk_04;
    float unk_08;
    int unk_0C;
    float unk_10;
    int unk_14;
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
    float unk_40;
    int unk_44;
    int unk_48;
    int unk_4C;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5C;
    int unk_60;
    int unk_64;
    float unk_68;
    float unk_6C;
    float unk_70;
    float unk_74;
    float unk_78;
    float unk_7C;
    float unk_80;
    int unk_84;
    int unk_88;
    int unk_8C;
    int unk_90;
    int unk_94;
    int unk_98;
    int unk_9C;
    int unk_A0;
    int unk_A4;
    int unk_A8;
    int unk_AC;
    float unk_B0;
    float unk_B4;
    float unk_B8;
    float unk_BC;
    float unk_C0;
    float unk_C4;
    float unk_C8;
    float unk_CC;
    float unk_D0;
    int unk_D4;
    int unk_D8;
    int unk_DC;
    int unk_E0;
    float unk_E4;
    float unk_E8;
    float unk_EC;
    float unk_F0;
    float unk_F4;
    float unk_F8;
    float unk_FC;
    int unk_100;
    int unk_104;
    int unk_108;
    int unk_10C;
    float unk_110;
    float unk_114;
    int unk_118;
    int unk_11C;
    int unk_120;
    int unk_124;
    int unk_128;
    float unk_12C;
    float unk_130;
    float unk_134;
    float unk_138;
    float unk_13C;
    float unk_140;
    float unk_144;
    float unk_148;
    float unk_14C;
    int unk_150;
    int unk_154;
    int unk_158;
    int unk_15C;
    float unk_160;
    float unk_164;
    float unk_168;
    float unk_16C;
    float unk_170;
    float unk_174;
    float unk_178;
    int unk_17C;
    int unk_180;
    int unk_184;
    int unk_188;
    float unk_18C;
    float unk_190;
    int unk_194;
    int unk_198;
    int unk_19C;
} Config1A0;

typedef struct OrientedState {
    int unk_00[23];
    Vec4 unk_5C;
} OrientedState;

typedef struct Config18 {
    int unk_00;
    short unk_04;
    char unk_06;
    char unk_07;
    char unk_08;
    char unk_09;
    char unk_0A;
    char unk_0B;
    float unk_0C;
    float unk_10;
    float unk_14;
} Config18;

typedef struct Config48 {
    Config18 unk_00;
    Config18 unk_18;
    Config18 unk_30;
} Config48;

typedef struct GlowRingConfig {
    float unk_00;
    float unk_04;
    float unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    float unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2C;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
} GlowRingConfig;

typedef struct Config18A {
    ApeArrayBase unk_00;
    int unk_14;
} Config18A;

typedef struct Config24 {
    float unk_00;
    int unk_04;
    float unk_08;
    int unk_0C;
    float unk_10;
    int unk_14;
    float unk_18;
    int unk_1C;
    float unk_20;
} Config24;

typedef struct Config30 {
    Vec4 unk_00;
    int unk_10[8];
} Config30;

typedef struct AcidSmoke {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C[8];
    int unk_2C;
    int unk_30;
} AcidSmoke;

typedef struct GooSplash {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C[20];
    int unk_5C;
    int unk_60;
} GooSplash;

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

typedef struct Teleport {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
} Teleport;

typedef struct Config0CA {
    int unk_00;
    const void *unk_04;
    float unk_08;
} Config0CA;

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

extern Vec4 D_L10_003ACD48;
extern Handle D_L10_003ACD58[4];
extern AngleConst D_L10_003ACD78;
extern AngleConst D_L10_003ACD7C;
extern AngleConst D_L10_003ACD80;
extern AngleConst D_L10_003ACD84;
extern unsigned int D_L10_003ACD88;
extern unsigned int D_L10_003ACD8C;
extern unsigned int D_L10_003ACD90;
extern AngleConst D_L10_003ACD94;
extern AngleConst D_L10_003ACD98;
extern Handle g_boltActor[5];
extern Handle D_L10_003AE8A0[12][6];
extern Handle D_L10_003AEAE0[3];
extern unsigned int g_Clank_GlowMat;
extern Handle D_L10_003AEB00[3];
extern Handle D_L10_003AEB18[1];
extern Handle D_L10_003AEB20[1];
extern Handle D_L10_003AEB28[4];
extern Handle D_L10_003AEB48;
extern unsigned int D_L10_003AEB50;
extern const char D_L10_002ACF70[];
extern WhipEmitterConfig D_L10_003AEB58;
extern Handle D_L10_003AEBC0;
extern Handle D_L10_003AEBC8;
extern Handle D_L10_003AEBD0;
extern Handle D_L10_003AEBD8;
extern unsigned int D_L10_003AEBE0;
extern Handle D_L10_003AEBE8;
extern Handle G_fountainPenSoundHandle[3];
extern Config0C D_L10_003AEC08;
extern const float G_yClampDist;
extern Config10 D_L10_003AEC18;
extern unsigned int g_holoDisguise_scanline;
extern unsigned int g_holoDisguise_groundLight;
extern Handle D_L10_003AEC30[1];
extern Handle D_L10_003AEC38[4];
extern Handle D_L10_003AEC58;
extern CharacterAnimConfig D_L10_003AEC60[32];
extern Handle D_L10_003B1C60[6];
extern AngleConst D_L10_003B1C90;
extern unsigned int g_holoMonocle_reticleMat;
extern unsigned int g_holoMonocleMark_material;
extern Handle D_L10_003B1CA0[2];
extern Handle D_L10_003B1CB0[3];
extern AngleTrigConfig D_L10_003B1CC8;
extern LightningTreeConfig D_L10_003B1CE8[8];
extern LightningTreeConfig D_L10_003B20A8[8];
extern const float D_L10_002ACF88;
extern LightningTreeConfig D_L10_003B2468;
extern DirectionEntry D_L10_003B24E0[6];
extern Handle g_lightningUmbrella_SoundHandles[4];
extern Handle D_L10_003B2548;
extern Handle D_L10_003B2550[2];
extern unsigned int g_lvl04DisguiseCart_glowCardMat;
extern unsigned int g_lvl04DisguiseCart_glowCardMat2;
extern Handle D_L10_003B2568[2];
extern Config1A0 D_L10_003B2578[3];
extern Handle D_L10_003B2A58[4];
extern OrientedState D_L10_003B2A78;
extern OrientedState D_L10_003B2AE8;
extern Config18 D_L10_003B2B58[8];
extern unsigned short D_L10_0026E598;
extern Config48 D_L10_003B2C18[4];
extern OrientedState D_L10_003B2D38;
extern Handle D_L10_003B2DA8[1];
extern AngleConst D_L10_003B2DB0;
extern GlowRingConfig D_L10_003B2DB8[3];
extern int D_L10_0026E730[];
extern Handle D_L10_003B2E90[3];
extern Handle D_L10_003B2EA8;
extern AngleConst D_L10_003B2EB0;
extern unsigned int g_powAmmoGlow1Mat;
extern unsigned int g_powAmmoGlow2Mat;
extern WhipEmitterConfig g_fireWhipEmitDefault;
extern unsigned int g_spitfireWhipInner;
extern Handle D_L10_003B2F28[2];
extern Handle D_L10_003B2F38[2];
extern Handle D_L10_003B2F48;
extern Handle D_L10_003B2F50[7];
extern unsigned int D_L10_003B2F88;
extern Config18A s_pThermOpticObjectsForRender;
extern unsigned int D_L10_003B2FA8[6];
extern float D_L10_003B2FC0;
extern Handle D_L10_003B2FC8[6];
extern OrientedState D_L10_003B2FF8;
extern Config24 D_L10_003B3068;
extern unsigned int D_L10_003B308C;
extern unsigned int D_L10_003B3090;
extern Config30 boneComponents[64];
extern Handle D_L10_003B3C98;
extern unsigned int D_L10_003B3CA0;
extern const char _vt$9AcidSmoke[];
extern AcidSmoke D_L10_003B3CA8[4];
extern EffectType acidSmokeType;
extern const char _vt$13AcidSmokeType[];
extern LightningTreeConfig g_ccLTConfig2;
extern EffectType ContagiousChargeType;
extern const char _vt$20ContagiousChargeType[];
extern EffectType FistStreakType;
extern const char _vt$14FistStreakType[];
extern EffectType FloatUpTextType;
extern const char _vt$15FloatUpTextType[];
extern const char _vt$9GooSplash[];
extern GooSplash D_L10_003B3E10[30];
extern EffectType GooSplashType;
extern const char _vt$13GooSplashType[];
extern Handle g_lightningStorm_SoundHandles[2];
extern LightningTreeConfig g_lsLTConfig2;
extern EffectType LightningStormType;
extern const char _vt$18LightningStormType[];
extern EffectType LightningTreeType;
extern const char _vt$17LightningTreeType[];
extern EffectType D_L10_003B4A68;
extern const char _vt$23MobyColorAndFlashEffect[];
extern EffectType MobyFlameType;
extern const char _vt$13MobyFlameType[];
extern EffectType mobyGlowType;
extern const char _vt$12MobyGlowType[];
extern const char _vt$8MobyGlow[];
extern MobyGlow D_L10_003B4A80[16];
extern unsigned int D_L10_003B4C80;
extern EffectType MobyShockedType;
extern const char _vt$15MobyShockedType[];
extern EffectType D_L10_003B4C90;
extern const char _vt$9PunchCard[];
extern EffectType TangleGrowthType;
extern const char _vt$16TangleGrowthType[];
extern const char _vt$8Teleport[];
extern Teleport D_L10_003B4CC8;
extern EffectType TeleportType;
extern const char _vt$12TeleportType[];
extern Config0CA D_L10_003B4CF8;
extern const char D_L10_002B0A50[];
extern Config0CA D_L10_003B4D08;
extern const char D_L10_002B0A80[];
extern ConfigB0 D_L10_003B4D18;
extern Handle D_L10_003B4DC8[1];
extern Handle D_L10_003B4DD0[2];
extern Config0CA D_L10_003B4DE0;
extern const char D_L10_002B0D40[];
extern Config0CA D_L10_003B4DF0;
extern const char D_L10_0026F718[];
extern FlareConfig g_AttentionGetter_flareConfig[3];
extern EffectMaterialSet D_L10_003B4FE0[13];
extern const char D_L10_0026F7A0[];
extern const char D_L10_0026F8F8[];
extern const char D_L10_0026FA50[];
extern const char D_L10_0026FBA8[];
extern const char D_L10_0026FD00[];
extern const char D_L10_0026FE58[];
extern const char D_L10_0026FFB0[];
extern const char D_L10_00270108[];
extern const char D_L10_00270260[];
extern const char D_L10_002703B8[];
extern const char D_L10_00270510[];

static __inline__ void Handle_Init(Handle *handle)
{
    handle->object = 0;
    handle->id = -1;
}


static __inline__ void ApeArrayBase_Init(ApeArrayBase *self, int elementSize, unsigned int count)
{
    ApeArrayFlags flags;

    flags.pool = 0;
    flags.options = 0;
    self->unk_00 = 0;
    self->unk_0C = elementSize;
    self->unk_04 = 0;
    self->unk_06 = 0;
    self->flags = flags;
    self->unk_10 = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(self, count, 0, 0);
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

static __inline__ void Config18A_Init(Config18A *self)
{
    ApeArrayBase_Init(&self->unk_00, 4, 4);
}

static __inline__ void Config30_Init(Config30 *self)
{
    Vec4_Init(&self->unk_00, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void AcidSmoke_Init(AcidSmoke *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$9AcidSmoke;
    self->unk_2C = 0;
    self->unk_30 = 0;
}

static __inline__ void GooSplash_Init(GooSplash *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$9GooSplash;
    self->unk_5C = 0;
}

static __inline__ void MobyGlow_Init(MobyGlow *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$8MobyGlow;
    self->unk_18 = 0;
    self->unk_1C = 0;
}

static __inline__ void Teleport_Init(Teleport *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = _vt$8Teleport;
    self->unk_1C = 0;
}

void func_L10_15B300(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L10_003ACD48, 0.0f, 0.0f, 0.0f, 1.0f);
        {
            Handle *element = D_L10_003ACD58;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L10_003ACD78 = (AngleConst){ sinf(0.01f * 30.0f * (1.0f / 25.0f)) };
        D_L10_003ACD7C = (AngleConst){ cosf(0.01f * 30.0f * (1.0f / 25.0f)) };
        D_L10_003ACD80 = (AngleConst){ sinf(0.9f * (1.0f / 25.0f)) };
        D_L10_003ACD84 = (AngleConst){ cosf(0.9f * (1.0f / 25.0f)) };
        D_L10_003ACD88 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
        D_L10_003ACD8C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
        D_L10_003ACD90 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
        D_L10_003ACD94 = (AngleConst){ sinf(3.0f * (1.0f / 25.0f)) };
        D_L10_003ACD98 = (AngleConst){ cosf(3.0f * (1.0f / 25.0f)) };
        {
            Handle *element = g_boltActor;
            int left = 4;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle (*row)[6] = D_L10_003AE8A0;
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
            Handle *element = D_L10_003AEAE0;
            int left = 2;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        g_Clank_GlowMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 2);
        {
            Handle *element = D_L10_003AEB00;
            int left = 2;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L10_003AEB18;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L10_003AEB20;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L10_003AEB28;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L10_003AEB48);
        D_L10_003AEB50 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L10_002ACF70);
        D_L10_003AEB58 = (WhipEmitterConfig){
            .unk_00 = 0.15f, .unk_04 = 0.2f, .unk_08 = 0.4f, .unk_0C = 0.025f, .unk_10 = 0.5f,
            .unk_14 = 1.0f, .unk_18 = -0.3f, .unk_1C = 0.05f, .unk_20 = 0.05f, .unk_24 = 0.25f,
            .unk_28 = 0x3366FFFF, .unk_2C = 0x33CCFFFF, .unk_30 = 0x770066FF, .unk_34 = 0x770066FF,
            .unk_38 = 0x9BC3A26B, .unk_3C = 0x97FF872F, .unk_44 = 0x5514DCB3, .unk_48 = 3
        };
        func_L01_1620C8(&D_L10_003AEB58.unk_4C);
        Handle_Init(&D_L10_003AEBC0);
        Handle_Init(&D_L10_003AEBC8);
        Handle_Init(&D_L10_003AEBD0);
        Handle_Init(&D_L10_003AEBD8);
        D_L10_003AEBE0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        Handle_Init(&D_L10_003AEBE8);
        {
            Handle *element = G_fountainPenSoundHandle;
            int left = 2;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L10_003AEC08 = (Config0C){
            .unk_00 = 4, .unk_04 = HenchbotShared_GetNavToConfigHop__Fv()->unk_04, .unk_08 = G_yClampDist
        };
        D_L10_003AEC18 = (Config10){
            .unk_00 = HenchbotShared_GetNavToConfigWalk__Fv(), .unk_04 = &D_L10_003AEC08
        };
        g_holoDisguise_scanline = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
        g_holoDisguise_groundLight = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
        {
            Handle *element = D_L10_003AEC30;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L10_003AEC38;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L10_003AEC58);
        {
            CharacterAnimConfig *entry = D_L10_003AEC60;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xECB2A677, .unk_04 = 0xECB2A677, .unk_08 = 0x1A3F3720, .unk_0C = 0x1A3F3720,
                .unk_2C = 1, .unk_30 = 6, .unk_34 = 0.18f, .unk_38 = cosf(2.3561945f), .unk_40 = 3,
                .unk_44 = 5, .unk_4C = 7, .unk_5C = -1, .unk_60 = -1, .unk_64 = 7124, .unk_70 = 15,
                .unk_80 = -1, .unk_84 = -1, .unk_88 = 7125, .unk_94 = 3, .unk_A4 = -1, .unk_AC = 7126,
                .unk_B8 = 3, .unk_C8 = -1, .unk_CC = 2, .unk_D0 = 7127, .unk_DC = 3, .unk_EC = -1,
                .unk_F0 = 3, .unk_F4 = 7128, .unk_100 = 3, .unk_110 = -1, .unk_114 = 1, .unk_118 = 7129,
                .unk_16C = 7115, .unk_170 = 7122, .unk_174 = 7113, .unk_178 = 7114, .unk_17C = 7123
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xB150C270, .unk_04 = 0x59E3B0B2, .unk_08 = 0xB150C270, .unk_0C = 0xFBB8D654,
                .unk_10 = 0xECB2A677, .unk_14 = 0x59E3B0B2, .unk_18 = 0x1A3F3720, .unk_1C = 0x59E3B0B2,
                .unk_2C = 1, .unk_30 = 6, .unk_34 = 0.18f, .unk_38 = cosf(2.3561945f), .unk_40 = 3,
                .unk_44 = 5, .unk_4C = 39, .unk_5C = -1, .unk_60 = -1, .unk_64 = 7141, .unk_70 = 3,
                .unk_80 = -1, .unk_84 = -1, .unk_88 = 7142, .unk_94 = 10, .unk_A4 = -1, .unk_A8 = -1,
                .unk_AC = 7143, .unk_B8 = 16, .unk_C8 = -1, .unk_CC = -1, .unk_D0 = 7144, .unk_16C = 7132,
                .unk_170 = 7139, .unk_174 = 7130, .unk_178 = 7131, .unk_17C = 7140
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x6132FFE8, .unk_04 = 0x6132FFE8, .unk_30 = 12, .unk_34 = 0.12f,
                .unk_38 = cosf(2.3561945f), .unk_3C = 6, .unk_40 = 13, .unk_44 = 11, .unk_4C = 4,
                .unk_5C = -1, .unk_60 = -1, .unk_64 = 7098, .unk_70 = 8, .unk_80 = -1, .unk_84 = -1,
                .unk_88 = 7099, .unk_94 = 12, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7100, .unk_B8 = 35,
                .unk_C8 = -1, .unk_CC = -1, .unk_D0 = 7101, .unk_DC = 21, .unk_EC = -1, .unk_F0 = -1,
                .unk_F4 = 7102, .unk_16C = 7089, .unk_170 = 7096, .unk_174 = 7087, .unk_178 = 7088,
                .unk_17C = 7097
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xCD7FBFA1, .unk_04 = 0xCD7FBFA1, .unk_30 = 5, .unk_34 = 0.12f,
                .unk_38 = cosf(2.3561945f), .unk_3C = 8, .unk_40 = 11, .unk_44 = 12, .unk_4C = 33,
                .unk_5C = -1, .unk_60 = -1, .unk_64 = 7111, .unk_70 = 2, .unk_80 = -1, .unk_84 = -1,
                .unk_88 = 7109, .unk_94 = 5, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7110, .unk_B8 = 28,
                .unk_C8 = -1, .unk_CC = -1, .unk_D0 = 7112, .unk_16C = 7105, .unk_170 = 7107,
                .unk_174 = 7103, .unk_178 = 7104, .unk_17C = 7108
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xDFFC9975, .unk_04 = 0xDFFC9975, .unk_2C = 1, .unk_30 = 7, .unk_34 = 0.12f,
                .unk_38 = cosf(2.3561945f), .unk_3C = 5, .unk_40 = 6, .unk_44 = 6, .unk_4A = 7,
                .unk_4C = 27, .unk_5C = 5, .unk_60 = -1, .unk_64 = 7353, .unk_70 = 38, .unk_80 = 5,
                .unk_84 = -1, .unk_88 = 7354, .unk_94 = 22, .unk_A4 = 5, .unk_A8 = -1, .unk_AC = 7355,
                .unk_B8 = 13, .unk_C8 = 5, .unk_CC = -1, .unk_D0 = 7356, .unk_DC = 16, .unk_EC = 5,
                .unk_F0 = -1, .unk_F4 = 7357, .unk_100 = 7, .unk_110 = 5, .unk_114 = -1, .unk_118 = 7358,
                .unk_124 = 7, .unk_134 = 2, .unk_138 = -1, .unk_13C = 7359, .unk_148 = 38, .unk_158 = 2,
                .unk_15C = -1, .unk_160 = 7360, .unk_16C = 7344, .unk_170 = 7351, .unk_174 = 7342,
                .unk_178 = 7343, .unk_17C = 7352
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xC1455728, .unk_04 = 0xC1455728, .unk_08 = 0x9B68AAB9, .unk_0C = 0x9B68AAB9,
                .unk_30 = 14, .unk_34 = 0.12f, .unk_38 = cosf(2.3561945f), .unk_40 = 1, .unk_44 = 27,
                .unk_4C = 17, .unk_5C = 5, .unk_60 = -1, .unk_64 = 7164, .unk_70 = 2, .unk_80 = 6,
                .unk_84 = -1, .unk_88 = 7165, .unk_94 = 20, .unk_A4 = 1, .unk_A8 = -1, .unk_AC = 7166,
                .unk_B8 = 14, .unk_C8 = 4, .unk_CC = -1, .unk_D0 = 7167, .unk_DC = 17, .unk_EC = 3,
                .unk_F0 = -1, .unk_F4 = 7168, .unk_100 = 15, .unk_110 = -1, .unk_114 = -1,
                .unk_118 = 7169, .unk_124 = 16, .unk_134 = -1, .unk_138 = -1, .unk_13C = 7170,
                .unk_148 = 3, .unk_158 = 8, .unk_15C = -1, .unk_160 = 7171, .unk_16C = 7148,
                .unk_170 = 7162, .unk_174 = 7145, .unk_178 = 7147, .unk_17C = 7163
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x195FB77F, .unk_04 = 0xD3429D42, .unk_08 = 0xA5ECBCBA, .unk_0C = 0xD3429D42,
                .unk_2C = 1, .unk_30 = 6, .unk_34 = 0.22f, .unk_38 = cosf(2.3561945f), .unk_40 = 12,
                .unk_44 = 8, .unk_4C = 1, .unk_5C = -1, .unk_60 = -1, .unk_64 = 7040, .unk_70 = 14,
                .unk_80 = -1, .unk_84 = -1, .unk_88 = 7041, .unk_94 = 18, .unk_A4 = -1, .unk_A8 = -1,
                .unk_AC = 7042, .unk_B8 = 10, .unk_C8 = -1, .unk_CC = -1, .unk_D0 = 7043, .unk_16C = 7031,
                .unk_170 = 7038, .unk_174 = 7029, .unk_178 = 7030, .unk_17C = 7039
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xECB512FB, .unk_04 = 0xECB512FB, .unk_2C = 2, .unk_30 = 7, .unk_34 = 0.2f,
                .unk_38 = cosf(2.3561945f), .unk_40 = 11, .unk_44 = 8, .unk_4C = 2, .unk_5C = -1,
                .unk_60 = -1, .unk_64 = 7068, .unk_70 = 21, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7069,
                .unk_94 = 7, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7070, .unk_B8 = 20, .unk_C8 = -1,
                .unk_CC = -1, .unk_D0 = 7071, .unk_16C = 7059, .unk_170 = 7066, .unk_174 = 7057,
                .unk_178 = 7058, .unk_17C = 7067
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xECB512FB, .unk_04 = 0xB2BE971B, .unk_2C = 2, .unk_30 = 7, .unk_34 = 0.2f,
                .unk_38 = cosf(2.3561945f), .unk_40 = 11, .unk_44 = 8, .unk_4C = 2, .unk_5C = -1,
                .unk_60 = -1, .unk_64 = 7083, .unk_70 = 21, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7084,
                .unk_94 = 7, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7085, .unk_B8 = 20, .unk_C8 = -1,
                .unk_CC = -1, .unk_D0 = 7086, .unk_16C = 7074, .unk_170 = 7081, .unk_174 = 7072,
                .unk_178 = 7073, .unk_17C = 7082
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x0CAD4AF1, .unk_04 = 0x0CAD4AF1, .unk_2C = 1, .unk_30 = 6, .unk_34 = 0.3f,
                .unk_38 = cosf(2.3561945f), .unk_40 = 3, .unk_44 = 11, .unk_4C = 1, .unk_5C = -1,
                .unk_60 = -1, .unk_64 = 7336, .unk_70 = 21, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7337,
                .unk_94 = 22, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7338, .unk_B8 = 6, .unk_C8 = -1,
                .unk_CC = -1, .unk_D0 = 7339, .unk_DC = 7, .unk_EC = -1, .unk_F0 = -1, .unk_F4 = 7340,
                .unk_100 = 20, .unk_110 = -1, .unk_114 = -1, .unk_118 = 7341, .unk_16C = 7327,
                .unk_170 = 7334, .unk_174 = 7325, .unk_178 = 7326, .unk_17C = 7335
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x0CAD4AF1, .unk_04 = 0x574B54EE, .unk_2C = 1, .unk_30 = 6, .unk_34 = 0.3f,
                .unk_38 = cosf(2.3561945f), .unk_40 = 3, .unk_44 = 11, .unk_4C = 1, .unk_5C = -1,
                .unk_60 = -1, .unk_64 = 7319, .unk_70 = 21, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7320,
                .unk_94 = 22, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7321, .unk_B8 = 6, .unk_C8 = -1,
                .unk_CC = -1, .unk_D0 = 7322, .unk_DC = 7, .unk_EC = -1, .unk_F0 = -1, .unk_F4 = 7323,
                .unk_100 = 20, .unk_110 = -1, .unk_114 = -1, .unk_118 = 7324, .unk_16C = 7310,
                .unk_170 = 7317, .unk_174 = 7308, .unk_178 = 7309, .unk_17C = 7318
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xFB530059, .unk_04 = 0xC82368F0, .unk_28 = 0.2f, .unk_2C = 1, .unk_30 = 3,
                .unk_34 = 0.3f, .unk_38 = cosf(1.5707964f), .unk_40 = 1, .unk_44 = 1, .unk_16C = 7221,
                .unk_170 = 7228, .unk_174 = 7219, .unk_178 = 7220, .unk_17C = 7229
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xFB530059, .unk_04 = 0x3541918A, .unk_28 = 0.2f, .unk_2C = 1, .unk_30 = 3,
                .unk_34 = 0.3f, .unk_38 = cosf(1.5707964f), .unk_40 = 1, .unk_44 = 1, .unk_16C = 7232,
                .unk_170 = 7239, .unk_174 = 7230, .unk_178 = 7231, .unk_17C = 7240
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x49D8EF0F, .unk_04 = 0x49D8EF0F, .unk_30 = 16, .unk_34 = 0.2f,
                .unk_38 = cosf(2.3561945f), .unk_3C = 3, .unk_40 = 12, .unk_44 = 8, .unk_4C = 2,
                .unk_5C = -1, .unk_60 = -1, .unk_64 = 7215, .unk_70 = 16, .unk_80 = -1, .unk_84 = -1,
                .unk_88 = 7216, .unk_94 = 9, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7217, .unk_B8 = 25,
                .unk_C8 = -1, .unk_CC = -1, .unk_D0 = 7218, .unk_16C = 7205, .unk_170 = 7212,
                .unk_174 = 7203, .unk_178 = 7204, .unk_17C = 7214
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x5C069615, .unk_04 = 0x5C069615, .unk_2C = 1, .unk_30 = 6, .unk_34 = 0.22f,
                .unk_38 = cosf(2.3561945f), .unk_40 = 14, .unk_44 = 8, .unk_4C = 1, .unk_5C = -1,
                .unk_60 = -1, .unk_64 = 7183, .unk_70 = 14, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7184,
                .unk_94 = 18, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7185, .unk_B8 = 10, .unk_C8 = -1,
                .unk_CC = -1, .unk_D0 = 7186, .unk_16C = 7174, .unk_170 = 7181, .unk_174 = 7172,
                .unk_178 = 7173, .unk_17C = 7182
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x5C069615, .unk_04 = 0x027194C1, .unk_2C = 1, .unk_30 = 6, .unk_34 = 0.22f,
                .unk_38 = cosf(2.3561945f), .unk_40 = 14, .unk_44 = 8, .unk_4C = 1, .unk_5C = -1,
                .unk_60 = -1, .unk_64 = 7199, .unk_70 = 14, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7200,
                .unk_94 = 18, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7201, .unk_B8 = 10, .unk_C8 = -1,
                .unk_CC = -1, .unk_D0 = 7202, .unk_16C = 7189, .unk_170 = 7197, .unk_174 = 7187,
                .unk_178 = 7188, .unk_17C = 7198
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x9FBB73F4, .unk_04 = 0x7DEB7190, .unk_4C = 22, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7388, .unk_70 = 31, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7389, .unk_94 = 7,
                .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7390, .unk_16C = 7386, .unk_170 = 7386,
                .unk_174 = 7384, .unk_178 = 7385, .unk_17C = 7387
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xF29C4C65, .unk_04 = 0xF29C4C65, .unk_30 = 18, .unk_34 = 0.15f,
                .unk_38 = cosf(2.3561945f), .unk_40 = 2, .unk_44 = 6, .unk_4C = 10, .unk_5C = -1,
                .unk_60 = -1, .unk_64 = 7025, .unk_70 = 3, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7027,
                .unk_94 = 28, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7026, .unk_B8 = 17, .unk_C8 = -1,
                .unk_CC = -1, .unk_D0 = 7028, .unk_16C = 7015, .unk_170 = 7023, .unk_174 = 7013,
                .unk_178 = 7014, .unk_17C = 7024
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xCE54959E, .unk_04 = 0xCE54959E, .unk_08 = 0x88D45F7B, .unk_0C = 0x88D45F7B,
                .unk_2C = 1, .unk_30 = 19, .unk_34 = 0.15f, .unk_38 = cosf(2.3561945f), .unk_40 = 2,
                .unk_44 = 3, .unk_4C = 29, .unk_5C = -1, .unk_60 = -1, .unk_64 = 7365, .unk_70 = 21,
                .unk_74 = { { 0.1f } }, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7366, .unk_94 = 19,
                .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7367, .unk_B8 = 14, .unk_C8 = -1, .unk_CC = -1,
                .unk_D0 = 7368, .unk_16C = 7363, .unk_170 = 7363, .unk_174 = 7361, .unk_178 = 7362,
                .unk_17C = 7364
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x24446D92, .unk_04 = 0x09E658AD, .unk_2C = 1, .unk_30 = 19, .unk_34 = 0.22f,
                .unk_38 = cosf(2.3561945f), .unk_40 = 3, .unk_44 = 3, .unk_4C = 21, .unk_5C = -1,
                .unk_60 = -1, .unk_64 = 7380, .unk_70 = 25, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7381,
                .unk_94 = 7, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7382, .unk_B8 = 6, .unk_C8 = -1,
                .unk_CC = -1, .unk_D0 = 7383, .unk_16C = 7371, .unk_170 = 7378, .unk_174 = 7369,
                .unk_178 = 7370, .unk_17C = 7379
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xD1054DAD, .unk_04 = 0xD1054DAD, .unk_4C = 2, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7293, .unk_70 = 5, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7294, .unk_16C = 7284,
                .unk_170 = 7291, .unk_174 = 7282, .unk_178 = 7283, .unk_17C = 7292
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xFD30C5D1, .unk_04 = 0xFD30C5D1, .unk_4C = 2, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7267, .unk_70 = 5, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7268, .unk_16C = 7258,
                .unk_170 = 7265, .unk_174 = 7256, .unk_178 = 7257, .unk_17C = 7266
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x01E87BBD, .unk_04 = 0x01E87BBD, .unk_4C = 16, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7055, .unk_70 = 13, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7056, .unk_16C = 7046,
                .unk_170 = 7053, .unk_174 = 7044, .unk_178 = 7045, .unk_17C = 7054
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x19DFD3D4, .unk_04 = 0x19DFD3D4, .unk_4C = 1, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7252, .unk_70 = 6, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7253, .unk_94 = 3,
                .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7254, .unk_B8 = 5, .unk_C8 = -1, .unk_CC = -1,
                .unk_D0 = 7255, .unk_16C = 7243, .unk_170 = 7250, .unk_174 = 7241, .unk_178 = 7242,
                .unk_17C = 7251
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x9EEF046C, .unk_04 = 0x9EEF046C, .unk_4C = 21, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7440, .unk_70 = 33, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7441, .unk_94 = 2,
                .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7442, .unk_16C = 7438, .unk_170 = 7438,
                .unk_174 = 7436, .unk_178 = 7437, .unk_17C = 7439
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x6857DB98, .unk_04 = 0x6857DB98, .unk_08 = 0xD3BB32C0, .unk_0C = 0xD3BB32C0,
                .unk_16C = 7434, .unk_170 = 7434, .unk_174 = 7432, .unk_178 = 7433, .unk_17C = 7435
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x87610D90, .unk_04 = 0x87610D90, .unk_4C = 8, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7422, .unk_70 = 12, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7423, .unk_94 = 5,
                .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7425, .unk_16C = 7420, .unk_170 = 7420,
                .unk_174 = 7418, .unk_178 = 7419, .unk_17C = 7421
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x6FE027BD, .unk_04 = 0x6FE027BD, .unk_4C = 1, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7430, .unk_70 = 9, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7431, .unk_16C = 7428,
                .unk_170 = 7428, .unk_174 = 7426, .unk_178 = 7427, .unk_17C = 7429
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xDD406F08, .unk_04 = 0xDD406F08, .unk_4C = 11, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7413, .unk_70 = 24, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7414, .unk_94 = 4,
                .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7415, .unk_B8 = 35, .unk_C8 = -1, .unk_CC = -1,
                .unk_D0 = 7416, .unk_DC = 53, .unk_EC = -1, .unk_F0 = -1, .unk_F4 = 7417, .unk_16C = 7411,
                .unk_170 = 7411, .unk_174 = 7409, .unk_178 = 7410, .unk_17C = 7412
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x8FC03FBE, .unk_04 = 0x8FC03FBE, .unk_4C = 25, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7404, .unk_70 = 38, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7406, .unk_94 = 5,
                .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7407, .unk_B8 = 16, .unk_C8 = -1, .unk_CC = -1,
                .unk_D0 = 7408, .unk_16C = 7402, .unk_170 = 7402, .unk_174 = 7400, .unk_178 = 7401,
                .unk_17C = 7403
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0x985C7186, .unk_04 = 0x985C7186, .unk_4C = 5, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7395, .unk_70 = 17, .unk_74 = { { -1.0f, 0.0f, -0.2f } }, .unk_80 = -1,
                .unk_84 = -1, .unk_88 = 7396, .unk_94 = 14, .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7398,
                .unk_B8 = 3, .unk_C8 = -1, .unk_CC = -1, .unk_D0 = 7399, .unk_DC = 31, .unk_EC = -1,
                .unk_F0 = -1, .unk_F4 = 7397, .unk_16C = 7393, .unk_170 = 7393, .unk_174 = 7391,
                .unk_178 = 7392, .unk_17C = 7394
            };
            entry++;
            *entry = (CharacterAnimConfig){
                .unk_00 = 0xAC04CC3A, .unk_04 = 0xAC04CC3A, .unk_4C = 4, .unk_5C = -1, .unk_60 = -1,
                .unk_64 = 7447, .unk_70 = 8, .unk_80 = -1, .unk_84 = -1, .unk_88 = 7448, .unk_94 = 12,
                .unk_A4 = -1, .unk_A8 = -1, .unk_AC = 7449, .unk_B8 = 35, .unk_C8 = -1, .unk_CC = -1,
                .unk_D0 = 7450, .unk_16C = 7445, .unk_170 = 7445, .unk_174 = 7443, .unk_178 = 7444,
                .unk_17C = 7446
            };
            entry++;
        }
        {
            Handle *element = D_L10_003B1C60;
            int left = 5;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L10_003B1C90 = (AngleConst){ cosf(2.3561945f) };
        g_holoMonocle_reticleMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 1, 0, 1, 10, 0);
        g_holoMonocleMark_material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 1, 1, 0, 1, 10, 0);
        {
            Handle *element = D_L10_003B1CA0;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L10_003B1CB0;
            int left = 2;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L10_003B1CC8 = (AngleTrigConfig){
            .unk_00 = sinf(0.34906587f), .unk_04 = cosf(0.34906587f), .unk_08 = sinf(0.17453294f),
            .unk_0C = cosf(0.17453294f), .unk_10 = 0.1f, .unk_14 = 1, .unk_16 = 1, .unk_17 = 1,
            .unk_18 = 1
        };
        {
            LightningTreeConfig *entry = D_L10_003B1CE8;
            *entry = (LightningTreeConfig){
                .unk_00 = 6, .unk_04 = 11, .clear_08 = {0}, .unk_48 = -0.6108653f, .unk_4C = 0.6108653f,
                .unk_50 = 0.05f, .unk_54 = 0.05f, .unk_58 = 2, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
                .unk_68 = 0.04f, .unk_6C = 0.01f, .unk_70 = 0.01f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 6, .unk_04 = 11, .clear_08 = {0}, .unk_48 = -0.6108653f, .unk_4C = 0.6108653f,
                .unk_50 = 0.075f, .unk_54 = 0.075f, .unk_58 = 2, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
                .unk_68 = 0.04f, .unk_6C = 0.01f, .unk_70 = 0.01f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 6, .unk_04 = 11, .clear_08 = {0}, .unk_48 = -0.6108653f, .unk_4C = 0.6108653f,
                .unk_50 = 0.075f, .unk_54 = 0.1f, .unk_58 = 2, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
                .unk_68 = 0.04f, .unk_6C = 0.01f, .unk_70 = 0.01f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 6, .unk_04 = 11, .clear_08 = {0}, .unk_48 = -0.6108653f, .unk_4C = 0.6108653f,
                .unk_50 = 0.075f, .unk_54 = 0.2f, .unk_58 = 2, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
                .unk_68 = 0.04f, .unk_6C = 0.01f, .unk_70 = 0.01f, .unk_74 = 0xFFFF5599
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 6, .unk_04 = 11, .clear_08 = {0}, .unk_48 = -0.6108653f, .unk_4C = 0.6108653f,
                .unk_50 = 0.075f, .unk_54 = 0.1f, .unk_58 = 2, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
                .unk_68 = 0.04f, .unk_6C = 0.01f, .unk_70 = 0.01f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 6, .unk_04 = 11, .clear_08 = {0}, .unk_48 = -0.6108653f, .unk_4C = 0.6108653f,
                .unk_50 = 0.075f, .unk_54 = 0.1f, .unk_58 = 2, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
                .unk_68 = 0.04f, .unk_6C = 0.01f, .unk_70 = 0.01f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 6, .unk_04 = 11, .clear_08 = {0}, .unk_48 = -0.6108653f, .unk_4C = 0.6108653f,
                .unk_50 = 0.075f, .unk_54 = 0.1f, .unk_58 = 2, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
                .unk_68 = 0.04f, .unk_6C = 0.01f, .unk_70 = 0.01f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 6, .unk_04 = 11, .clear_08 = {0}, .unk_48 = -0.6108653f, .unk_4C = 0.6108653f,
                .unk_50 = 0.075f, .unk_54 = 0.1f, .unk_58 = 2, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
                .unk_68 = 0.04f, .unk_6C = 0.01f, .unk_70 = 0.01f, .unk_74 = 0xFFFF9999
            };
            entry++;
        }
        {
            LightningTreeConfig *entry = D_L10_003B20A8;
            *entry = (LightningTreeConfig){
                .unk_00 = 1, .unk_04 = 3, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 3.5f,
                .unk_54 = 4.5f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
                .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 1, .unk_04 = 3, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 3.5f,
                .unk_54 = 4.5f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
                .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 1, .unk_04 = 3, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 3.5f,
                .unk_54 = 4.5f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
                .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 1, .unk_04 = 3, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 3.5f,
                .unk_54 = 4.5f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
                .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFF5599FF
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 1, .unk_04 = 3, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 3.5f,
                .unk_54 = 4.5f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
                .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 1, .unk_04 = 3, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 3.5f,
                .unk_54 = 4.5f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
                .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 1, .unk_04 = 3, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 3.5f,
                .unk_54 = 4.5f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
                .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFFFF9999
            };
            entry++;
            *entry = (LightningTreeConfig){
                .unk_00 = 1, .unk_04 = 3, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 3.5f,
                .unk_54 = 4.5f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
                .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFFFF9999
            };
            entry++;
        }
        D_L10_003B2468 = (LightningTreeConfig){
            .unk_00 = 1, .unk_04 = 1, .clear_08 = {0}, .unk_48 = -0.2617994f, .unk_4C = 0.2617994f,
            .unk_50 = 1.25f, .unk_54 = 1.5f, .unk_58 = 3, .unk_5C = 3, .unk_60 = 4, .unk_64 = 4,
            .unk_68 = 0.1f, .unk_6C = 0.02f, .unk_70 = 0.02f, .unk_74 = 0xFFFF9999
        };
        {
            DirectionEntry *entry = D_L10_003B24E0;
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
        Handle_Init(&D_L10_003B2548);
        {
            Handle *element = D_L10_003B2550;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        g_lvl04DisguiseCart_glowCardMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 1, 1, 0, 3, 10, 2);
        g_lvl04DisguiseCart_glowCardMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 1, 1, 0, 3, 10, 2);
        {
            Handle *element = D_L10_003B2568;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Config1A0 *entry = D_L10_003B2578;
            *entry = (Config1A0){
                .unk_00 = 268,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 3, 6, 0),
                .unk_08 = 0.2f, .unk_10 = 0.7f, .unk_18 = 1.5707964f * (1.0f / 25.0f),
                .unk_1C = 2.0943952f * (1.0f / 25.0f), .unk_20 = 0.05f, .unk_24 = 0.1f,
                .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f, .unk_30 = 1.0f,
                .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.1f, .unk_3C = 0.2f,
                .unk_40 = 0.75f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
                .unk_50 = 0x80008000, .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f),
                .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f),
                .unk_78 = 0.2f, .unk_7C = 0.4f, .unk_80 = 0.75f, .unk_88 = 0x40000000,
                .unk_8C = 32768, .unk_90 = 0x40008000, .unk_94 = 0x00FF8080, .unk_A8 = 296,
                .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 3, 0, 0),
                .unk_B0 = 22.5f * (1.0f / 25.0f), .unk_B4 = 90.0f * (1.0f / 25.0f), .unk_B8 = 0.01f,
                .unk_BC = 0.075f, .unk_C0 = 0.1f, .unk_C4 = 4.0f / 30.0f * 25.0f,
                .unk_C8 = 5.0f / 30.0f * 25.0f, .unk_CC = 0.04f * 30.0f * (1.0f / 25.0f),
                .unk_D0 = 1.5f * (1.0f / 25.0f), .unk_E4 = 0.05f, .unk_E8 = 0.5f, .unk_EC = 0.6f,
                .unk_F0 = 3.0f / 30.0f * 25.0f, .unk_F4 = 4.0f / 30.0f * 25.0f,
                .unk_F8 = 12.0f * (1.0f / 25.0f), .unk_FC = 18.0f * (1.0f / 25.0f), .unk_110 = 0.8f,
                .unk_114 = 0.9f, .unk_118 = 0x66FFFFFF, .unk_124 = 289,
                .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
                .unk_12C = 22.5f * (1.0f / 25.0f), .unk_130 = 90.0f * (1.0f / 25.0f),
                .unk_134 = 0.01f, .unk_138 = 0.075f, .unk_13C = 0.1f,
                .unk_140 = 4.0f / 30.0f * 25.0f, .unk_144 = 5.0f / 30.0f * 25.0f,
                .unk_148 = 0.04f * 30.0f * (1.0f / 25.0f), .unk_14C = 1.5f * (1.0f / 25.0f),
                .unk_160 = 0.05f, .unk_164 = 0.3f, .unk_168 = 0.5f, .unk_16C = 5.0f / 30.0f * 25.0f,
                .unk_170 = 6.0f / 30.0f * 25.0f, .unk_174 = 12.0f * (1.0f / 25.0f),
                .unk_178 = 18.0f * (1.0f / 25.0f), .unk_18C = 0.4f, .unk_190 = 0.9f,
                .unk_194 = 0x66667744
            };
            entry++;
            *entry = (Config1A0){
                .unk_00 = 268,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
                .unk_08 = 0.2f, .unk_10 = 0.7f, .unk_18 = 1.5707964f * (1.0f / 25.0f),
                .unk_1C = 2.0943952f * (1.0f / 25.0f), .unk_20 = 0.05f, .unk_24 = 0.1f,
                .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f, .unk_30 = 1.0f,
                .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.1f, .unk_3C = 0.2f,
                .unk_40 = 0.75f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
                .unk_50 = 0x80008000, .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f),
                .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f),
                .unk_78 = 0.2f, .unk_7C = 0.4f, .unk_80 = 0.75f, .unk_88 = 0x40000000,
                .unk_8C = 32768, .unk_90 = 0x40008000, .unk_94 = 0x00FF8080, .unk_A8 = 296,
                .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 3, 0, 0),
                .unk_B0 = 22.5f * (1.0f / 25.0f), .unk_B4 = 90.0f * (1.0f / 25.0f), .unk_B8 = 0.01f,
                .unk_BC = 0.075f, .unk_C0 = 0.1f, .unk_C4 = 4.0f / 30.0f * 25.0f,
                .unk_C8 = 5.0f / 30.0f * 25.0f, .unk_CC = 0.04f * 30.0f * (1.0f / 25.0f),
                .unk_D0 = 1.5f * (1.0f / 25.0f), .unk_E4 = 0.05f, .unk_E8 = 0.7f, .unk_EC = 0.8f,
                .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
                .unk_F8 = 12.0f * (1.0f / 25.0f), .unk_FC = 18.0f * (1.0f / 25.0f), .unk_110 = 0.8f,
                .unk_114 = 0.9f, .unk_118 = 0x66FFFFFF, .unk_124 = 289,
                .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
                .unk_12C = 22.5f * (1.0f / 25.0f), .unk_130 = 90.0f * (1.0f / 25.0f),
                .unk_134 = 0.01f, .unk_138 = 0.075f, .unk_13C = 0.1f,
                .unk_140 = 4.0f / 30.0f * 25.0f, .unk_144 = 5.0f / 30.0f * 25.0f,
                .unk_148 = 0.04f * 30.0f * (1.0f / 25.0f), .unk_14C = 1.5f * (1.0f / 25.0f),
                .unk_160 = 0.05f, .unk_164 = 0.5f, .unk_168 = 0.6f, .unk_16C = 5.0f / 30.0f * 25.0f,
                .unk_170 = 6.0f / 30.0f * 25.0f, .unk_174 = 12.0f * (1.0f / 25.0f),
                .unk_178 = 18.0f * (1.0f / 25.0f), .unk_18C = 0.4f, .unk_190 = 0.9f,
                .unk_194 = 0x66667744
            };
            entry++;
            *entry = (Config1A0){
                .unk_00 = 268,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
                .unk_08 = 0.2f, .unk_10 = 0.7f, .unk_18 = 1.5707964f * (1.0f / 25.0f),
                .unk_1C = 2.0943952f * (1.0f / 25.0f), .unk_20 = 0.05f, .unk_24 = 0.1f,
                .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f, .unk_30 = 1.0f,
                .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.1f, .unk_3C = 0.2f,
                .unk_40 = 0.75f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
                .unk_50 = 0x80008000, .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f),
                .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f),
                .unk_78 = 0.2f, .unk_7C = 0.4f, .unk_80 = 0.75f, .unk_88 = 0x40000000,
                .unk_8C = 32768, .unk_90 = 0x40008000, .unk_94 = 0x00FF8080, .unk_A8 = 43,
                .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 2, 0, 0),
                .unk_B0 = 22.5f * (1.0f / 25.0f), .unk_B4 = 90.0f * (1.0f / 25.0f), .unk_B8 = 0.01f,
                .unk_BC = 0.075f, .unk_C0 = 0.1f, .unk_C4 = 4.0f / 30.0f * 25.0f,
                .unk_C8 = 5.0f / 30.0f * 25.0f, .unk_CC = 0.04f * 30.0f * (1.0f / 25.0f),
                .unk_D0 = 1.5f * (1.0f / 25.0f), .unk_E4 = 0.05f, .unk_E8 = 0.8f, .unk_EC = 1.0f,
                .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
                .unk_F8 = 12.0f * (1.0f / 25.0f), .unk_FC = 18.0f * (1.0f / 25.0f), .unk_110 = 0.8f,
                .unk_114 = 0.9f, .unk_118 = 0x66FFFFFF, .unk_124 = 289,
                .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
                .unk_12C = 22.5f * (1.0f / 25.0f), .unk_130 = 90.0f * (1.0f / 25.0f),
                .unk_134 = 0.01f, .unk_138 = 0.075f, .unk_13C = 0.1f,
                .unk_140 = 4.0f / 30.0f * 25.0f, .unk_144 = 5.0f / 30.0f * 25.0f,
                .unk_148 = 0.04f * 30.0f * (1.0f / 25.0f), .unk_14C = 1.5f * (1.0f / 25.0f),
                .unk_160 = 0.05f, .unk_164 = 0.8f, .unk_168 = 1.0f, .unk_16C = 5.0f / 30.0f * 25.0f,
                .unk_170 = 6.0f / 30.0f * 25.0f, .unk_174 = 12.0f * (1.0f / 25.0f),
                .unk_178 = 18.0f * (1.0f / 25.0f), .unk_18C = 0.4f, .unk_190 = 0.9f,
                .unk_194 = 0x66667744
            };
            entry++;
        }
        {
            Handle *element = D_L10_003B2A58;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        OrientedState_Init(&D_L10_003B2A78);
        OrientedState_Init(&D_L10_003B2AE8);
        {
            Config18 *entry = D_L10_003B2B58;
            *entry = (Config18){
                .unk_04 = D_L10_0026E598, .unk_08 = -1, .unk_0C = 17.003f, .unk_10 = -6.91571f,
                .unk_14 = -11.27948f
            };
            entry++;
            *entry = (Config18){
                .unk_04 = D_L10_0026E598, .unk_08 = -1, .unk_0C = 17.002f, .unk_10 = 0.31188f,
                .unk_14 = -10.45498f
            };
            entry++;
            *entry = (Config18){
                .unk_04 = D_L10_0026E598, .unk_08 = -1, .unk_0C = 4.88797f, .unk_10 = 0.3122f,
                .unk_14 = -10.45374f
            };
            entry++;
            *entry = (Config18){
                .unk_04 = D_L10_0026E598, .unk_08 = -1, .unk_0C = 4.88816f, .unk_10 = -6.91556f,
                .unk_14 = -11.27934f
            };
            entry++;
            *entry = (Config18){
                .unk_04 = D_L10_0026E598, .unk_08 = -1, .unk_0C = 17.003f, .unk_10 = -6.91571f,
                .unk_14 = 11.27948f
            };
            entry++;
            *entry = (Config18){
                .unk_04 = D_L10_0026E598, .unk_08 = -1, .unk_0C = 17.002f, .unk_10 = 0.31188f,
                .unk_14 = 10.45498f
            };
            entry++;
            *entry = (Config18){
                .unk_04 = D_L10_0026E598, .unk_08 = -1, .unk_0C = 4.88797f, .unk_10 = 0.3122f,
                .unk_14 = 10.45374f
            };
            entry++;
            *entry = (Config18){
                .unk_04 = D_L10_0026E598, .unk_08 = -1, .unk_0C = 4.88816f, .unk_10 = -6.91556f,
                .unk_14 = 11.27934f
            };
            entry++;
        }
        {
            Config48 *entry = D_L10_003B2C18;
            *entry = (Config48){
                .unk_00 = *(D_L10_003B2B58 + 0), .unk_18 = *(D_L10_003B2B58 + 1),
                .unk_30 = *(D_L10_003B2B58 + 3)
            };
            entry++;
            *entry = (Config48){
                .unk_00 = *(D_L10_003B2B58 + 1), .unk_18 = *(D_L10_003B2B58 + 3),
                .unk_30 = *(D_L10_003B2B58 + 2)
            };
            entry++;
            *entry = (Config48){
                .unk_00 = *(D_L10_003B2B58 + 4), .unk_18 = *(D_L10_003B2B58 + 5),
                .unk_30 = *(D_L10_003B2B58 + 7)
            };
            entry++;
            *entry = (Config48){
                .unk_00 = *(D_L10_003B2B58 + 5), .unk_18 = *(D_L10_003B2B58 + 7),
                .unk_30 = *(D_L10_003B2B58 + 6)
            };
            entry++;
        }
        OrientedState_Init(&D_L10_003B2D38);
        {
            Handle *element = D_L10_003B2DA8;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L10_003B2DB0 = (AngleConst){ cosf(1.134464f) };
        {
            GlowRingConfig *entry = D_L10_003B2DB8;
            *entry = (GlowRingConfig){
                .unk_00 = 15.0f, .unk_04 = 2.6f, .unk_08 = 0.01f,
                .unk_0C = ((D_L10_0026E730[0] & 0xFFFFFF) | 0x66000000),
                .unk_10 = (D_L10_0026E730[0] & 0xFFFFFF), .unk_18 = 1.25f
            };
            entry++;
            *entry = (GlowRingConfig){
                .unk_00 = 12.0f, .unk_04 = 2.4f, .unk_08 = 0.01f,
                .unk_0C = ((D_L10_0026E730[1] & 0xFFFFFF) | 0x66000000),
                .unk_10 = (D_L10_0026E730[1] & 0xFFFFFF), .unk_18 = 1.25f
            };
            entry++;
            *entry = (GlowRingConfig){
                .unk_00 = 9.0f, .unk_04 = 2.2f, .unk_08 = 0.01f,
                .unk_0C = ((D_L10_0026E730[2] & 0xFFFFFF) | 0x66000000),
                .unk_10 = (D_L10_0026E730[2] & 0xFFFFFF), .unk_18 = 1.25f
            };
            entry++;
        }
        {
            Handle *element = D_L10_003B2E90;
            int left = 2;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L10_003B2EA8);
        D_L10_003B2EB0 = (AngleConst){ cosf(0.7853982f) };
        g_powAmmoGlow1Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 0);
        g_powAmmoGlow2Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 10, 0);
        g_fireWhipEmitDefault = (WhipEmitterConfig){
            .unk_00 = 0.15f, .unk_04 = 0.2f, .unk_08 = 0.2f, .unk_0C = 0.025f, .unk_10 = 0.3f,
            .unk_14 = 0.3f, .unk_18 = 0.1f, .unk_1C = 0.1f, .unk_20 = 0.1f, .unk_24 = 0.05f,
            .unk_28 = 0x3366FFFF, .unk_2C = 0x33CCFFFF, .unk_30 = 0x770066FF, .unk_34 = 0x770066FF,
            .unk_38 = 0x36919224, .unk_3C = 0x3F98BF1E, .unk_40 = 0x3D34A867, .unk_44 = 0x386106A5,
            .unk_48 = 7
        };
        func_L01_1620C8(&g_fireWhipEmitDefault.unk_4C);
        g_spitfireWhipInner = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 3, 10, 2);
        {
            Handle *element = D_L10_003B2F28;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L10_003B2F38;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L10_003B2F48);
        {
            Handle *element = D_L10_003B2F50;
            int left = 6;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L10_003B2F88 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 0, 0, 0, 1, 10, 2);
        Config18A_Init(&s_pThermOpticObjectsForRender);
        {
            unsigned int *entry = D_L10_003B2FA8;
            *entry = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0);
            entry++;
            *entry = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0);
            entry++;
            *entry = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0);
            entry++;
            *entry = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0);
            entry++;
            *entry = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0);
            entry++;
            *entry = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0);
            entry++;
        }
        D_L10_003B2FC0 = 1.0f;
        {
            Handle *element = D_L10_003B2FC8;
            int left = 5;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        OrientedState_Init(&D_L10_003B2FF8);
        D_L10_003B3068 = (Config24){
            .unk_00 = cosf(1.5707964f * (1.0f / 25.0f)),
            .unk_08 = -sinf(1.5707964f * (1.0f / 25.0f)), .unk_10 = 1.0f,
            .unk_18 = sinf(1.5707964f * (1.0f / 25.0f)), .unk_20 = cosf(1.5707964f * (1.0f / 25.0f))
        };
        D_L10_003B308C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
        D_L10_003B3090 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
        {
            Config30 *element = boneComponents;
            int left = 63;
            while (left != -1) {
                Config30_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L10_003B3C98);
        D_L10_003B3CA0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 1, 1, 0, 1, 10, 2);
        {
            AcidSmoke *element = D_L10_003B3CA8;
            int left = 3;
            while (left != -1) {
                AcidSmoke_Init(element);
                element++;
                left--;
            }
        }
        EffectType_Init(&acidSmokeType);
        acidSmokeType.vtable = _vt$13AcidSmokeType;
        g_ccLTConfig2 = (LightningTreeConfig){
            .unk_00 = 4, .unk_04 = 8, .clear_08 = {0}, .unk_48 = D_L10_002ACF88, .unk_50 = 1.5f,
            .unk_54 = 2.0f, .unk_58 = 2, .unk_5C = 2, .unk_60 = 3, .unk_64 = 4, .unk_68 = 0.2f,
            .unk_6C = 0.5f, .unk_70 = 0.16f, .unk_74 = 0xFFFF9999
        };
        EffectType_Init(&ContagiousChargeType);
        ContagiousChargeType.vtable = _vt$20ContagiousChargeType;
        EffectType_Init(&FistStreakType);
        FistStreakType.vtable = _vt$14FistStreakType;
        EffectType_Init(&FloatUpTextType);
        FloatUpTextType.vtable = _vt$15FloatUpTextType;
        {
            GooSplash *element = D_L10_003B3E10;
            int left = 29;
            while (left != -1) {
                GooSplash_Init(element);
                element++;
                left--;
            }
        }
        EffectType_Init(&GooSplashType);
        GooSplashType.vtable = _vt$13GooSplashType;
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
            .unk_00 = 4, .unk_04 = 8, .clear_08 = {0}, .unk_48 = -0.017453292f, .unk_4C = 0.017453292f,
            .unk_50 = 3.5f, .unk_54 = 4.5f, .unk_58 = 3, .unk_5C = 3, .unk_60 = 3, .unk_64 = 4,
            .unk_68 = 0.1f, .unk_6C = 0.35f, .unk_70 = 0.36f, .unk_74 = 0xFFFF9999
        };
        EffectType_Init(&LightningStormType);
        LightningStormType.vtable = _vt$18LightningStormType;
        EffectType_Init(&LightningTreeType);
        LightningTreeType.vtable = _vt$17LightningTreeType;
        EffectType_Init(&D_L10_003B4A68);
        D_L10_003B4A68.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&MobyFlameType);
        MobyFlameType.vtable = _vt$13MobyFlameType;
        EffectType_Init(&mobyGlowType);
        mobyGlowType.vtable = _vt$12MobyGlowType;
        {
            MobyGlow *element = D_L10_003B4A80;
            int left = 15;
            while (left != -1) {
                MobyGlow_Init(element);
                element++;
                left--;
            }
        }
        D_L10_003B4C80 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
        EffectType_Init(&MobyShockedType);
        MobyShockedType.vtable = _vt$15MobyShockedType;
        EffectType_Init(&D_L10_003B4C90);
        D_L10_003B4C90.vtable = _vt$9PunchCard;
        EffectType_Init(&TangleGrowthType);
        TangleGrowthType.vtable = _vt$16TangleGrowthType;
        Teleport_Init(&D_L10_003B4CC8);
        EffectType_Init(&TeleportType);
        TeleportType.vtable = _vt$12TeleportType;
        D_L10_003B4CF8 = (Config0CA){
            .unk_00 = 3, .unk_04 = D_L10_002B0A50, .unk_08 = G_yClampDist
        };
        D_L10_003B4D08 = (Config0CA){
            .unk_00 = 5, .unk_04 = D_L10_002B0A80, .unk_08 = G_yClampDist
        };
        {
            ConfigB0 *entry = &D_L10_003B4D18;
            {
                ConfigB0 object;

                object = (ConfigB0){
                    .unk_00 = 10.0f * (1.0f / 25.0f), .unk_04 = 30.0f, .unk_08 = 1.0f, .unk_0C = 4,
                    .unk_10 = 7.6f, .unk_14 = 4, .unk_18 = 1, .unk_1C = 1, .unk_20 = 16424,
                    .unk_2C = 1.0f, .unk_30 = 2.0f
                };
                func_L01_1620F0(&object.unk_44);
                object.unk_4C = 0xFD27C2EC;
                object.unk_50 = 0x5BABDAEF;
                func_L01_1620F0(&object.unk_54);
                object.unk_74 = 19;
                object.unk_80 = 296;
                object.unk_84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 5, 10, 2);
                object.unk_88 = 0xFFFFFFFF;
                object.unk_8C = 0.2f;
                object.unk_90 = 100;
                object.unk_94 = 245;
                object.unk_98 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 2, 6, 0);
                object.unk_9C = 0.15f;
                object.unk_A0 = 0.2f;
                object.unk_A4 = 0.2f;
                object.unk_A8 = 0xFFFFFFFF;
                *entry = object;
            }
        }
        {
            Handle *element = D_L10_003B4DC8;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L10_003B4DD0;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L10_003B4DE0 = (Config0CA){
            .unk_00 = 1, .unk_04 = D_L10_002B0D40, .unk_08 = G_yClampDist
        };
        D_L10_003B4DF0 = (Config0CA){
            .unk_00 = 3, .unk_04 = D_L10_0026F718, .unk_08 = G_yClampDist
        };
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
            EffectMaterialSet *entry = D_L10_003B4FE0;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L10_0026F7A0, .unk_04 = 235,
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
                .unk_00 = D_L10_0026F8F8, .unk_04 = 235,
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
                .unk_00 = D_L10_0026FA50, .unk_04 = 235,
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
                .unk_00 = D_L10_0026FBA8, .unk_04 = -1, .unk_0C = -1, .unk_14 = -1, .unk_1C = 237,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L10_0026FD00, .unk_04 = 236,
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
                .unk_00 = D_L10_0026FBA8, .unk_04 = -1, .unk_0C = -1, .unk_14 = -1, .unk_1C = 238,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L10_0026F8F8, .unk_04 = 235,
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
                .unk_00 = D_L10_0026FE58, .unk_04 = 285,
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
                .unk_00 = D_L10_0026FFB0, .unk_04 = 285,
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
                .unk_00 = D_L10_00270108, .unk_04 = 285,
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
                .unk_00 = D_L10_00270260, .unk_04 = 285,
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
                .unk_00 = D_L10_002703B8, .unk_04 = 75,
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
                .unk_00 = D_L10_00270510, .unk_04 = 236,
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
