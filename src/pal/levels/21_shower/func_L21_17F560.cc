/* func_L21_17F560 -- 23832 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Static initialisation of the level's unity-build translation unit: runs the
 * constructors of its global objects in declaration order (materials, angle
 * constants, object handles, move and effect configurations, effect types).
 *
 * The file holds only the definitions of the static objects of a source file,
 * in their order. The compiler makes the function from them: it runs their
 * constructors and stores their initial values.
 */

struct Handle {
    void *object;
    unsigned int id;

    Handle();
};
struct AngleConst { float value; };
struct Vec3 { float x, y, z; };
struct Vec4 {
    float x, y, z, w;

    Vec4(float x, float y, float z, float w);
};
struct EffectType {
    int unk_00;
    const void *vtable;

    EffectType();
};
extern "C" float cosf(float x);
extern "C" float sinf(float x);
extern "C" int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int unk1, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);
extern "C" void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);
extern "C" const char _vt$10EffectType[];
extern "C" int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);

struct Values30 {
    float unk_00[12];
};

struct Block08 {
    int unk_00;
    int unk_04;
};

struct Block18 {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
};

struct Block28 {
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
};

struct Block30 {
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
    int unk_28;
    int unk_2C;
};

struct Config14 {
    const void *unk_00;
    float unk_04;
    float unk_08;
    const void *unk_0C;
    float unk_10;
};

struct Config18 {
    const void *unk_00;
    int unk_04;
    char unk_08;
    char unk_09;
    char unk_0A;
    char unk_0B;
    const void *unk_0C;
    float unk_10;
    const void *unk_14;
};

struct Config3C {
    const void *unk_00;
    float unk_04;
    float unk_08;
    int unk_0C;
    float unk_10;
    float unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    float unk_28;
    float unk_2C;
    float unk_30;
    int unk_34;
    int unk_38;
};

struct Config18A {
    const void *unk_00;
    float unk_04;
    float unk_08;
    int unk_0C;
    const void *unk_10;
    const void *unk_14;
};

struct Config14A {
    const void *unk_00;
    float unk_04;
    int unk_08;
    const void *unk_0C;
    const void *unk_10;
};

struct Config20 {
    const void *unk_00;
    const void *unk_04;
    const void *unk_08;
    float unk_0C;
    float unk_10;
    const void *unk_14;
    const void *unk_18;
    float unk_1C;
};

struct Config1C {
    const void *unk_00;
    const void *unk_04;
    const void *unk_08;
    float unk_0C;
    float unk_10;
    const void *unk_14;
    const void *unk_18;
};

struct DirectionEntry {
    int unk_00;
    float unk_04;
    float unk_08;
};

struct Config58 {
    Block28 unk_00;
    float unk_28;
    float unk_2C;
    float unk_30;
    float unk_34;
    unsigned int unk_38;
    int unk_3C;
    int unk_40;
    float unk_44;
    float unk_48;
    int unk_4C;
    int unk_50;
    int unk_54;
};

struct Config10 {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
};

struct Config3CA {
    const void *unk_00;
    const void *unk_04;
    const void *unk_08;
    const void *unk_0C;
    const void *unk_10;
    float unk_14;
    float unk_18;
    float unk_1C;
    float unk_20;
    char unk_24;
    char unk_25;
    char unk_26;
    char unk_27;
    float unk_28;
    float unk_2C;
    float unk_30;
    const void *unk_34;
    const void *unk_38;
};

struct Config28 {
    Vec3 unk_00;
    float unk_0C;
    float unk_10;
    float unk_14;
    float unk_18;
    float unk_1C;
    float unk_20;
    char unk_24;
    char unk_25;
    char unk_26;
    char unk_27;
};

struct Config48 {
    Block18 unk_00;
    Block18 unk_18;
    Block18 unk_30;
};

struct Config54 {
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
    float unk_2C;
    int unk_30;
    float unk_34;
    float unk_38;
    float unk_3C;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4C;
    int unk_50;
};

struct Config48A {
    float unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    float unk_10;
    float unk_14;
    float unk_18;
    float unk_1C;
    int unk_20;
    float unk_24;
    float unk_28;
    float unk_2C;
    float unk_30;
    float unk_34;
    int unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
};

struct FlareConfig {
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
};

struct Color {
    unsigned int value;

    Color(unsigned int value_) { value = value_; }
};

/* Zeroed as a whole where it is value-initialized. */
struct Block40 {
    int unk_00[16];
};

struct LightningTreeConfig {
    int unk_00;
    int unk_04;
    Block40 unk_08;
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
    Color unk_74;
};

/* No constructor of its own: the compiler makes one behind the initializer. */
struct HandleTriple {
    Handle unk_00;
    Handle unk_08;
    Handle unk_10;
};

/* The grid of the bolts; only the handles at its start have a constructor. */
struct BoltActorGrid {
    Handle unk_0000[5];
    char unk_0028[0x1AFC - 0x28];
};

struct WhipEmitterConfig {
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
    HandleTriple unk_4C;
};

struct CensorBar {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C;
    int unk_10;

    CensorBar();
};

struct DeathSparkles {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;

    DeathSparkles();
};

struct GooSplash {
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

    GooSplash();
};

struct Teleport {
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

    Teleport();
};

struct TimeWarp {
    int unk_00;
    int unk_04;
    const void *unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;

    TimeWarp();
};

struct EffectMaterialSet {
    const void *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
};

extern "C" const char D_L21_002CC598[];
extern "C" const float D_L21_002CC5F8[];
extern "C" const char Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData[];
extern "C" const char D_L21_002CC5A8[];
extern "C" const char D_L21_002CC5C8[];
extern "C" const char D_L21_002CC568[];
extern "C" const Block30 D_L21_002CC608[];
extern "C" const char g_AnimData_None[];
extern "C" const char D_L21_002CC5B8[];
extern "C" const char D_L21_002CC588[];
extern "C" const float D_L21_002CC5D8[];
extern "C" const float D_L21_002CC5E8[];
extern "C" const char D_L21_002CC578[];
extern "C" const Block08 D_L21_002CC698[];
extern "C" const char D_L21_002CC918[];
extern "C" const char D_L21_002CC908[];
extern "C" const char D_L21_002CC948[];
extern "C" const char D_L21_002CC978[];
extern "C" const float D_L21_002CCB18[];
extern "C" const char D_L21_002CCBB8[];
extern "C" const float D_L21_002CCBE8[];
extern "C" const char D_L21_002CCBC8[];
extern "C" const char D_L21_002CCBD8[];
extern "C" const char D_L21_002CCB88[];
extern "C" const char D_L21_002CCB78[];
extern "C" const char D_L21_002CCB48[];
extern "C" const char D_L21_002CCB80[];
extern "C" const char D_L21_002CCB98[];
extern "C" const char D_L21_002CCBA8[];
extern "C" const Values30 D_L21_002CCFD0[];
extern "C" const float D_L21_002CD090[];
extern "C" const float D_L21_002CD030[];
extern "C" const Block28 D_L21_002CD380;
extern "C" const float D_L21_002CD308[];
extern "C" const float D_L21_002CD3A8[];
extern "C" const float D_L21_002CD4C0;
extern "C" const float D_L21_002CD538;
extern "C" const char D_L21_002CD1D0[];
extern "C" const char D_L21_002CD200[];
extern "C" const char D_L21_002CD210[];
extern "C" const char D_L21_002CD220[];
extern "C" const float D_L21_002CD230[];
extern "C" const Block08 D_L21_002CD150[];
extern "C" const char D_L21_002CD190[];
extern "C" const char D_L21_002CD1C0[];
extern "C" const char D_L21_002CD1B0[];
extern "C" const char D_L21_002CD1A0[];
extern "C" const Values30 D_L21_002CD6A8[];
extern "C" const float D_L21_002CD708[];
extern "C" const float D_L21_002CD768[];
extern "C" const char D_L21_002CD7E0[];
extern "C" const float D_L21_002CD800[];
extern "C" const char D_L21_002CD7F0[];
extern "C" const char D_L21_002CD7C0[];
extern "C" const char D_L21_002CD7B0[];
extern "C" const Block08 D_L21_002CD798[];
extern "C" const Vec3 D_L21_002CDC28;
extern "C" Block18 D_L21_002CE1D8[];
extern "C" Block18 D_L21_002CE220[];
extern "C" Block18 D_L21_002CE268[];
extern "C" Block18 D_L21_002CE2B0[];
extern "C" Block18 D_L21_002CE2F8[];
extern "C" Block18 D_L21_002CE340[];
extern "C" Block18 D_L21_002CE388[];
extern "C" Block18 D_L21_002CE3D0[];
extern "C" const char D_L21_002CC030[];
extern "C" const float g_porkBombGun_bombGrav;
extern "C" const float D_L21_002CF510;
extern "C" const char D_L21_002CC048[];
extern "C" const char _vt$18AcidFoodSplashType[];
extern "C" const char _vt$9CensorBar[];
extern "C" const char _vt$13CensorBarType[];
extern "C" const float D_L21_002CC054;
extern "C" const char _vt$20ContagiousChargeType[];
extern "C" const char _vt$13DeathSparkles[];
extern "C" const char _vt$17DeathSparklesType[];
extern "C" const char _vt$14ElectricEffect[];
extern "C" const char _vt$9GooSplash[];
extern "C" const char _vt$13GooSplashType[];
extern "C" const char _vt$17LightningTreeType[];
extern "C" const char _vt$16MobyBoneGlowType[];
extern "C" const char _vt$23MobyColorAndFlashEffect[];
extern "C" const char _vt$13MobyFlameType[];
extern "C" const char _vt$14MobyPoisonType[];
extern "C" const char _vt$15MobyShockedType[];
extern "C" const char _vt$14SoapSplashType[];
extern "C" const char _vt$8Teleport[];
extern "C" const char _vt$12TeleportType[];
extern "C" const char _vt$8TimeWarp[];
extern "C" const char _vt$12TimeWarpType[];
extern "C" const char _vt$16WalloperBurnType[];
extern "C" const char D_L21_002900B8[];
extern "C" const char D_L21_00290210[];
extern "C" const char D_L21_00290368[];
extern "C" const char D_L21_002904C0[];
extern "C" const char D_L21_00290618[];
extern "C" const char D_L21_00290770[];
extern "C" const char D_L21_002908C8[];
extern "C" const char D_L21_00290A20[];
extern "C" const char D_L21_00290B78[];
extern "C" const char D_L21_00290CD0[];
extern "C" const char D_L21_00290E28[];

inline Handle::Handle()
{
    object = 0;
    id = -1;
}

inline Vec4::Vec4(float x, float y, float z, float w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

inline EffectType::EffectType()
{
    vtable = _vt$10EffectType;
    EffectsManager_AddEffectType__FP10EffectType(this);
}

inline CensorBar::CensorBar()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = _vt$9CensorBar;
    unk_10 = 0;
}

inline DeathSparkles::DeathSparkles()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = _vt$13DeathSparkles;
}

inline GooSplash::GooSplash()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = _vt$9GooSplash;
    unk_5C = 0;
}

inline Teleport::Teleport()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = _vt$8Teleport;
    unk_1C = 0;
}

inline TimeWarp::TimeWarp()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = _vt$8TimeWarp;
    unk_18 = 0;
}

struct AcidFoodSplashType_ : EffectType {
    AcidFoodSplashType_() { vtable = _vt$18AcidFoodSplashType; }
};

struct CensorBarType_ : EffectType {
    CensorBarType_() { vtable = _vt$13CensorBarType; }
};

struct ContagiousChargeType_ : EffectType {
    ContagiousChargeType_() { vtable = _vt$20ContagiousChargeType; }
};

struct DeathSparklesType_ : EffectType {
    DeathSparklesType_() { vtable = _vt$17DeathSparklesType; }
};

struct ElectricEffect : EffectType {
    ElectricEffect() { vtable = _vt$14ElectricEffect; }
};

struct GooSplashType_ : EffectType {
    GooSplashType_() { vtable = _vt$13GooSplashType; }
};

struct LightningTreeType_ : EffectType {
    LightningTreeType_() { vtable = _vt$17LightningTreeType; }
};

struct MobyBoneGlowType_ : EffectType {
    MobyBoneGlowType_() { vtable = _vt$16MobyBoneGlowType; }
};

struct MobyColorAndFlashEffect : EffectType {
    MobyColorAndFlashEffect() { vtable = _vt$23MobyColorAndFlashEffect; }
};

struct MobyFlameType_ : EffectType {
    MobyFlameType_() { vtable = _vt$13MobyFlameType; }
};

struct MobyPoisonType_ : EffectType {
    MobyPoisonType_() { vtable = _vt$14MobyPoisonType; }
};

struct MobyShockedType_ : EffectType {
    MobyShockedType_() { vtable = _vt$15MobyShockedType; }
};

struct SoapSplashType_ : EffectType {
    SoapSplashType_() { vtable = _vt$14SoapSplashType; }
};

struct TeleportType_ : EffectType {
    TeleportType_() { vtable = _vt$12TeleportType; }
};

struct TimeWarpType_ : EffectType {
    TimeWarpType_() { vtable = _vt$12TimeWarpType; }
};

struct WalloperBurnType_ : EffectType {
    WalloperBurnType_() { vtable = _vt$16WalloperBurnType; }
};

/* The compiler generates this function for the static objects below; the label
   gives it the name of the unit.  */
static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("func_L21_17F560");

Vec4 D_L21_003CCD40(0.0f, 0.0f, 0.0f, 1.0f);
AngleConst D_L21_003CCD50 = {
    cosf(0.08726647f)
};
Handle D_L21_003CCD58[5];
Handle D_L21_003CCD80[3];
Handle D_L21_003CCD98;
Config14 D_L21_003CCDA0[3] = {
    {
        D_L21_002CC598, 1.0f, D_L21_002CC5F8[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L21_002CC598, 1.25f, D_L21_002CC5F8[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L21_002CC598, 3.0f, D_L21_002CC5F8[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    }
};
Config14 D_L21_003CCDE0[3] = {
    {
        D_L21_002CC5A8, 1.0f, D_L21_002CC5F8[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L21_002CC5A8, 1.25f, D_L21_002CC5F8[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L21_002CC5A8, 3.0f, D_L21_002CC5F8[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    }
};
Config14 D_L21_003CCE20 = {
    D_L21_002CC5A8, 0, D_L21_002CC5F8[1],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L21_003CCE38 = {
    D_L21_002CC5C8, 0, 0, 0, 1, 0, D_L21_002CC568, cosf(0.15707964f), &D_L21_002CC608[1]
};
Config18 D_L21_003CCE50 = {
    g_AnimData_None, 0, 0, 0, 1, 0, D_L21_002CC5B8, cosf(0.15707964f), &D_L21_002CC608[1]
};
Config3C D_L21_003CCE68[3] = {
    {
        D_L21_002CC588, D_L21_002CC5D8[0], D_L21_002CC5E8[0], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L21_002CC588, D_L21_002CC5D8[1], D_L21_002CC5E8[1], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L21_002CC588, D_L21_002CC5D8[2], D_L21_002CC5E8[2], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        3.0f, 0.9f, 0, 0xC8F5462D
    }
};
Config18A D_L21_003CCF20[3] = {
    {
        D_L21_002CC578, 3.0f, 3.5f, (unsigned int)D_L21_002CC5F8[0], &D_L21_002CC608[0],
        &D_L21_002CC698[0]
    },
    {
        D_L21_002CC578, 3.0f, 3.5f, (unsigned int)D_L21_002CC5F8[1], &D_L21_002CC608[1],
        &D_L21_002CC698[1]
    },
    {
        D_L21_002CC578, 4.0f, 5.5f, (unsigned int)D_L21_002CC5F8[2], &D_L21_002CC608[2],
        &D_L21_002CC698[2]
    }
};
Config14A D_L21_003CCF68[3] = {
    {
        D_L21_002CC578, 5.0f, (unsigned int)D_L21_002CC5F8[0], &D_L21_002CC608[0],
        &D_L21_002CC698[0]
    },
    {
        D_L21_002CC578, 5.0f, (unsigned int)D_L21_002CC5F8[1], &D_L21_002CC608[1],
        &D_L21_002CC698[1]
    },
    {
        D_L21_002CC578, 5.0f, (unsigned int)D_L21_002CC5F8[2], &D_L21_002CC608[2],
        &D_L21_002CC698[2]
    }
};
Config20 D_L21_003CCFA8[3] = {
    {
        D_L21_002CC578, D_L21_002CC578, D_L21_002CC568, D_L21_002CC5F8[0], 3.0f, &D_L21_002CC608[0],
        &D_L21_002CC698[0]
    },
    {
        D_L21_002CC578, D_L21_002CC578, D_L21_002CC568, D_L21_002CC5F8[1], 3.0f, &D_L21_002CC608[1],
        &D_L21_002CC698[1]
    },
    {
        D_L21_002CC578, D_L21_002CC578, D_L21_002CC568, D_L21_002CC5F8[2], 3.0f, &D_L21_002CC608[2],
        &D_L21_002CC698[2]
    }
};
Config1C D_L21_003CD008 = {
    D_L21_002CC918, D_L21_002CC918, D_L21_002CC908, 0.4f, cosf(0.2617994f), D_L21_002CC948,
    D_L21_002CC978
};
DirectionEntry D_L21_003CD028[2] = {
    {
        3, (D_L21_002CCB18[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L21_002CCB18[18] / (4.0f * (1.0f / 25.0f))) / 1.75f), 0.125f
    }
};
Handle D_L21_003CD040[3][12][6];
Config14 D_L21_003CD700[2] = {
    {
        D_L21_002CCBB8, 1.5f, D_L21_002CCBE8[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L21_002CCBB8, 3.0f, D_L21_002CCBE8[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L21_003CD728[2] = {
    {
        D_L21_002CCBC8, 1.5f, D_L21_002CCBE8[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L21_002CCBC8, 3.0f, D_L21_002CCBE8[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L21_003CD750 = {
    D_L21_002CCBD8, 0, D_L21_002CCBE8[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L21_003CD768[2] = {
    {
        &D_L21_003CD028[0], &D_L21_003CD028[0], D_L21_002CCB88, 0.5f, 3.0f, D_L21_002CCB18,
        D_L21_002CCB78, cosf(0.17453294f)
    },
    {
        &D_L21_003CD028[1], &D_L21_003CD028[0], D_L21_002CCB88, 0.5f, 3.0f, D_L21_002CCB48,
        D_L21_002CCB80, cosf(0.17453294f)
    }
};
Config18 D_L21_003CD7A8[2] = {
    {
        D_L21_002CCB98, 0, 0, 0, 1, 0, &D_L21_003CD028[0], cosf(0.15707964f), D_L21_002CCB18
    },
    {
        D_L21_002CCB98, 0, 0, 0, 1, 0, &D_L21_003CD028[0], cosf(0.15707964f), D_L21_002CCB48
    }
};
Config18 D_L21_003CD7D8[2] = {
    {
        D_L21_002CCBA8, 0, 0, 0, 1, 0, &D_L21_003CD028[0], cosf(0.15707964f), D_L21_002CCB18
    },
    {
        D_L21_002CCBA8, 0, 0, 0, 1, 0, &D_L21_003CD028[0], cosf(0.15707964f), D_L21_002CCB48
    }
};
Config18A D_L21_003CD808[2] = {
    {
        &D_L21_003CD028[0], 3.0f, 3.5f, (unsigned int)D_L21_002CCBE8[0], D_L21_002CCB18,
        D_L21_002CCB78
    },
    {
        &D_L21_003CD028[1], 3.0f, 3.5f, (unsigned int)D_L21_002CCBE8[1], D_L21_002CCB48,
        D_L21_002CCB80
    }
};
Config14A D_L21_003CD838[2] = {
    {
        &D_L21_003CD028[0], 5.0f, (unsigned int)D_L21_002CCBE8[0], D_L21_002CCB18, D_L21_002CCB78
    },
    {
        &D_L21_003CD028[1], 5.0f, (unsigned int)D_L21_002CCBE8[1], D_L21_002CCB48, D_L21_002CCB80
    }
};
Handle D_L21_003CD860[3];
unsigned int g_aLizardThugShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_aLizardThugShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L21_003CD880[1];
Handle D_L21_003CD888[3][12][6];
Handle D_L21_003CDF48[1];
DirectionEntry D_L21_003CDF50[2] = {
    {
        17, (D_L21_002CCFD0[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L21_002CCFD0[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L21_003CDF68[2] = {
    {
        17, (D_L21_002CD090[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L21_002CD090[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L21_003CDF80[2] = {
    {
        19, (D_L21_002CD030[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        19, ((D_L21_002CD030[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
Config58 D_L21_003CDF98 = {
    D_L21_002CD380, 0.2f, 3.0f, 0.25f, 0.1f, 0xFFFFFFFF, 0x00FFFFFF, 0x00111111, 1.0f, 0.1f,
    0xA552C8CB, 0x38A6ED64
};
Config10 D_L21_003CDFF0[2] = {
    {
        0, D_L21_002CD308[11], 0.5f, 0.5f
    },
    {
        0, D_L21_002CD308[26], 0.5f, 0.5f
    }
};
Config10 D_L21_003CE010[2] = {
    {
        0, D_L21_002CD3A8[13], 0.5f, 0.5f
    },
    {
        0, D_L21_002CD3A8[29], 0.5f, 0.5f
    }
};
Config10 D_L21_003CE030 = {
    D_L21_002CD4C0, 8.0f, 0.5f, 0.5f
};
Config10 D_L21_003CE040 = {
    D_L21_002CD538, 15.0f, 0.5f, 0.5f
};
Config3CA D_L21_003CE050[2] = {
    {
        &D_L21_003CDF50[1], D_L21_002CD1D0, D_L21_002CD200, D_L21_002CD210, D_L21_002CD220, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L21_002CD230[0], 0.99f, &D_L21_002CCFD0[0],
        &D_L21_002CD150[0]
    },
    {
        &D_L21_003CDF50[1], D_L21_002CD1D0, D_L21_002CD200, D_L21_002CD210, D_L21_002CD220, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L21_002CD230[1], 0.99f, &D_L21_002CCFD0[1],
        &D_L21_002CD150[1]
    }
};
Config14 D_L21_003CE0C8 = {
    D_L21_002CD190, 0, D_L21_002CD230[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config14 D_L21_003CE0E0[2] = {
    {
        D_L21_002CD1C0, 3.0f, D_L21_002CD230[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L21_002CD1C0, 5.0f, D_L21_002CD230[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L21_003CE108[2] = {
    {
        D_L21_002CD1B0, 1.5f, D_L21_002CD230[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L21_002CD1B0, 3.0f, D_L21_002CD230[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L21_003CE130 = {
    D_L21_002CD1A0, 1.5f, D_L21_002CD230[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Handle D_L21_003CE148[1];
Handle D_L21_003CE150[3][12][6];
Handle D_L21_003CE810[1];
DirectionEntry D_L21_003CE818[2] = {
    {
        3, (D_L21_002CD6A8[0].unk_00[6] / (2.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L21_002CD6A8[1].unk_00[6] / (2.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
DirectionEntry D_L21_003CE830[2] = {
    {
        5, (D_L21_002CD708[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        5, ((D_L21_002CD708[18] / (4.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
const DirectionEntry D_L21_003CE848 = {
    5, (D_L21_002CD768[6] / (4.0f * (1.0f / 25.0f))), 0.125f
};
Config14 D_L21_003CE858[2] = {
    {
        D_L21_002CD7E0, 1.5f, D_L21_002CD800[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L21_002CD7E0, 3.0f, D_L21_002CD800[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L21_003CE880 = {
    D_L21_002CD7F0, 0, D_L21_002CD800[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L21_003CE898[2] = {
    {
        D_L21_002CD7C0, 0, 0, 0, 1, 0, &D_L21_003CE818[0], cosf(0.15707964f), &D_L21_002CD6A8[0]
    },
    {
        D_L21_002CD7C0, 0, 0, 0, 1, 0, &D_L21_003CE818[0], cosf(0.15707964f), &D_L21_002CD6A8[1]
    }
};
Config1C D_L21_003CE8C8[2] = {
    {
        &D_L21_003CE818[0], &D_L21_003CE818[0], D_L21_002CD7B0, D_L21_002CD800[0], cosf(0.2617994f),
        &D_L21_002CD6A8[0], &D_L21_002CD798[0]
    },
    {
        &D_L21_003CE818[1], &D_L21_003CE818[0], D_L21_002CD7B0, D_L21_002CD800[1], cosf(0.2617994f),
        &D_L21_002CD6A8[1], &D_L21_002CD798[1]
    }
};
Handle g_beemine_soundHandles[12];
Config28 D_L21_003CE960 = {
    D_L21_002CDC28, 1.25f, 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 0.8f, 0.7f, 0.99215674f,
    -0.125f, 1
};
Handle D_L21_003CE988;
Handle D_L21_003CE990[1];
unsigned int g_BlasterShot_bullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShot_bullet_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_bullet_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 0, 0, 1, 7, 0);
unsigned int g_BlasterShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
AngleConst D_L21_003CE9AC = {
    sinf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L21_003CE9B0 = {
    cosf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L21_003CE9B4 = {
    sinf(0.9f * (1.0f / 25.0f))
};
AngleConst D_L21_003CE9B8 = {
    cosf(0.9f * (1.0f / 25.0f))
};
unsigned int D_L21_003CE9BC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int D_L21_003CE9C0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
unsigned int D_L21_003CE9C4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
AngleConst D_L21_003CE9C8 = {
    sinf(3.0f * (1.0f / 25.0f))
};
AngleConst D_L21_003CE9CC = {
    cosf(3.0f * (1.0f / 25.0f))
};
BoltActorGrid g_boltActor;
Handle D_L21_003D04D0[1];
Handle D_L21_003D04D8[1];
Config48 D_L21_003D04E0[8] = {
    {
        D_L21_002CE1D8[0], D_L21_002CE1D8[1], D_L21_002CE1D8[2]
    },
    {
        D_L21_002CE220[0], D_L21_002CE220[1], D_L21_002CE220[2]
    },
    {
        D_L21_002CE268[0], D_L21_002CE268[1], D_L21_002CE268[2]
    },
    {
        D_L21_002CE2B0[0], D_L21_002CE2B0[1], D_L21_002CE2B0[2]
    },
    {
        D_L21_002CE2F8[0], D_L21_002CE2F8[1], D_L21_002CE2F8[2]
    },
    {
        D_L21_002CE340[0], D_L21_002CE340[1], D_L21_002CE340[2]
    },
    {
        D_L21_002CE388[0], D_L21_002CE388[1], D_L21_002CE388[2]
    },
    {
        D_L21_002CE3D0[0], D_L21_002CE3D0[1], D_L21_002CE3D0[2]
    }
};
Handle D_L21_003D0720;
Handle D_L21_003D0728;
unsigned int D_L21_003D0730 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L21_002CC030);
unsigned int g_explosiveBee_glowMat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 2);
unsigned int g_explosiveBee_glowMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int g_explosiveBee_wingMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 0, 1, 1, 0, 0, 6, 0);
unsigned int D_L21_003D0740[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L21_003D0760[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0)
};
unsigned int D_L21_003D0780 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
Handle D_L21_003D0788[12];
unsigned int g_mSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L21_003D07F0[1];
unsigned int g_mlSphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
unsigned int g_mlSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L21_003D0800;
Handle D_L21_003D0808;
Handle D_L21_003D0810;
Handle D_L21_003D0818[1];
Handle D_L21_003D0820[8];
Handle D_L21_003D0860;
Handle D_L21_003D0868[4];
Config54 D_L21_003D0888 = {
    g_porkBombGun_bombGrav, 0.6f, 0.5f, 0.65f, 0.5f, 0.9f, 0.01f * (1.0f / 25.0f), 0.95f, 0.85f,
    0.15f * 25.0f, 2, 3.0f / 30.0f * 25.0f, 0, 0.017f * 25.0f, 5.0f, 100.0f, 2152
};
Handle D_L21_003D08E0;
unsigned int g_powAmmoGlow1Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_powAmmoGlow2Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 10, 0);
Config48A D_L21_003D08F0 = {
    0.97f, 0, 0, 0, D_L21_002CF510, D_L21_002CF510, 0.6f, 1.0f, 0, 6.2831855f, -0.02f, 0.02f,
    2.0f * 25.0f, 3.0f * 25.0f, 0x60FFFFFF, 0x80FFFFFF, 1, 1
};
Handle D_L21_003D0938[12][6];
Handle D_L21_003D0B78[2];
Handle D_L21_003D0B88;
Handle D_L21_003D0B90;
Handle D_L21_003D0B98;
FlareConfig D_L21_003D0BA0 = {
    11,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
    1.2f, 0, 0.7853982f * (1.0f / 25.0f), 1.0471976f * (1.0f / 25.0f), 0.1f, 0.2f,
    7.853981f * (1.0f / 25.0f), 1.0f, 1.0f, 31.415926f * (1.0f / 25.0f), 0.2f, 0.4f, 0.6f, 0,
    0x00400000, 64, 0x00400040, 0xFFFFFF80, 0, 0, 0, 0, -20.943952f * (1.0f / 25.0f), 1.0f, 1.0f,
    6.2831855f * (1.0f / 25.0f), 0.05f, 0.1f, 0.7f, 0x00400000, 0x00800000, 0x00400040, 0x00800040,
    0xFFFFFFFF
};
LightningTreeConfig D_L21_003D0C40 = {
    32, 56, Block40(), -0.6108653f, 0.6108653f, 0.3f, 0.5f, 1, 2, 3, 3, 0.1f, 0.01f, 0.01f, 0xFFFF9999
};
Handle D_L21_003D0CB8;
Handle D_L21_003D0CC0[1];
Handle D_L21_003D0CC8[1];
unsigned int g_shockRocketShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 4, 0, 0, 1, 1, 1, 1, 7, 0);
unsigned int g_shockRocketShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 3, 7, 0);
Handle D_L21_003D0CD8[1];
LightningTreeConfig D_L21_003D0CE0 = {
    4, 4, Block40(), -0.34906587f, 0.34906587f, 0.25f, 0.75f, 3, 3, 4, 4, 0.2f, 0.2f, 0.2f, 0xFFFF9999
};
WhipEmitterConfig g_fireWhipEmitDefault = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5, 7
};
unsigned int g_spitfireWhipInner = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle D_L21_003D0DC0;
Handle D_L21_003D0DC8;
Handle D_L21_003D0DD0;
AngleConst D_L21_003D0DD8 = {
    cosf(0.6108653f)
};
unsigned int g_walloper_sphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 1, 0, 1, 1, 2, 0);
unsigned int g_walloper_sphereCardMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 0, 0, 1, 1, 6, 0);
Handle D_L21_003D0DE8;
Handle D_L21_003D0DF0[2];
WhipEmitterConfig g_Wrench_spitFireConfig = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5
};
Handle D_L21_003D0E68[2];
Handle D_L21_003D0E78[4];
unsigned int D_L21_003D0E98 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L21_003D0E9C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L21_003D0EA0 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L21_002CC048);
AcidFoodSplashType_ AcidFoodSplashType;
CensorBar D_L21_003D0EB0[14];
CensorBarType_ CensorBarType;
LightningTreeConfig g_ccLTConfig2 = {
    4, 8, Block40(), D_L21_002CC054, 0, 1.5f, 2.0f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
};
ContagiousChargeType_ ContagiousChargeType;
DeathSparkles D_L21_003D1050[31];
DeathSparklesType_ DeathSparklesType;
ElectricEffect g_electric_for_init;
GooSplash D_L21_003D13C8[30];
GooSplashType_ GooSplashType;
LightningTreeType_ LightningTreeType;
MobyBoneGlowType_ MobyBoneGlowType;
MobyColorAndFlashEffect D_L21_003D1F98;
MobyFlameType_ MobyFlameType;
MobyPoisonType_ MobyPoisonType;
MobyShockedType_ MobyShockedType;
SoapSplashType_ SoapSplashType;
Teleport D_L21_003D1FC0;
TeleportType_ TeleportType;
TimeWarp D_L21_003D1FF0[30];
TimeWarpType_ TimeWarpType;
WalloperBurnType_ WalloperBurnType;
unsigned int g_BlasterShared_muzzle_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShared_muzzle_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShared_muzzle_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int D_L21_003D23D0[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L21_003D23F0[8] = {
    0,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
Handle D_L21_003D2410[2];
FlareConfig g_AttentionGetter_flareConfig[3] = {
    {
        13,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
        1.2f, 0, 0.7853982f * (1.0f / 25.0f), 1.0471976f * (1.0f / 25.0f), 0.1f, 0.2f,
        7.853981f * (1.0f / 25.0f), 1.0f, 1.0f, 31.415926f * (1.0f / 25.0f), 0.2f, 0.4f, 0.6f, 0,
        0x00400000, 64, 0x00400040, 0xFFFFFF80, 0, 0, 0, 0, -20.943952f * (1.0f / 25.0f), 1.0f,
        1.0f, 6.2831855f * (1.0f / 25.0f), 0.05f, 0.1f, 0.7f, 0x00400000, 0x00800000, 0x00400040,
        0x00800040, 0x80FFFFFF
    },
    {
        230,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
        1.2f, 0, 0.7853982f * (1.0f / 25.0f), 1.0471976f * (1.0f / 25.0f), 0.1f, 0.2f,
        7.853981f * (1.0f / 25.0f), 1.0f, 1.0f, 31.415926f * (1.0f / 25.0f), 0.2f, 0.4f, 0.6f, 0,
        0x00400000, 64, 0x00400040, 0xFFFFFF80, 0, 0, 0, 0, -20.943952f * (1.0f / 25.0f), 1.0f,
        1.0f, 6.2831855f * (1.0f / 25.0f), 0.05f, 0.1f, 0.7f, 0x00400000, 0x00800000, 0x00400040,
        0x00800040, 0x80FFFFFF
    },
    {
        12,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
        1.2f, 0, 0.7853982f * (1.0f / 25.0f), 1.0471976f * (1.0f / 25.0f), 0.1f, 0.2f,
        7.853981f * (1.0f / 25.0f), 1.0f, 1.0f, 31.415926f * (1.0f / 25.0f), 0.2f, 0.4f, 0.6f, 0,
        0x00400000, 64, 0x00400040, 0xFFFFFF80, 0, 0, 0, 0, -20.943952f * (1.0f / 25.0f), 1.0f,
        1.0f, 6.2831855f * (1.0f / 25.0f), 0.05f, 0.1f, 0.7f, 0x00400000, 0x00800000, 0x00400040,
        0x00800040, 0x80FFFFFF
    }
};
EffectMaterialSet D_L21_003D2600[13] = {
    {
        D_L21_002900B8, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L21_00290210, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L21_00290368, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L21_002904C0, -1, 0, -1, 0, -1, 0, 237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L21_00290618, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L21_002904C0, -1, 0, -1, 0, -1, 0, 238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L21_00290210, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L21_00290770, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L21_002908C8, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L21_00290A20, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L21_00290B78, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L21_00290CD0, 75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 3, 6, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        17,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L21_00290E28, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        88,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(12, 0, 0, 1, 1, 1, 0, 7, 10, 2)
    }
};
