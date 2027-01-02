/* func_L09_183AE8 -- 28912 bytes.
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

struct Config50 {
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
    float unk_30;
    int unk_34;
    int unk_38;
    const void *unk_3C;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4C;
};

struct Config2C {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    int unk_10;
    float unk_14;
    float unk_18;
    float unk_1C;
    float unk_20;
    float unk_24;
    int unk_28;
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

struct ArenaCartSiphon {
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
    int unk_64;
    int unk_68;
    int unk_6C;
    int unk_70;

    ArenaCartSiphon();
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

extern "C" const char D_L09_002D22B0[];
extern "C" const float D_L09_002D2310[];
extern "C" const char Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData[];
extern "C" const char D_L09_002D22C0[];
extern "C" const char D_L09_002D22E0[];
extern "C" const char D_L09_002D2280[];
extern "C" const Block30 D_L09_002D2320[];
extern "C" const char g_AnimData_None[];
extern "C" const char D_L09_002D22D0[];
extern "C" const char D_L09_002D22A0[];
extern "C" const float D_L09_002D22F0[];
extern "C" const float D_L09_002D2300[];
extern "C" const char D_L09_002D2290[];
extern "C" const Block08 D_L09_002D23B0[];
extern "C" const char D_L09_002D2630[];
extern "C" const char D_L09_002D2620[];
extern "C" const char D_L09_002D2660[];
extern "C" const char D_L09_002D2690[];
extern "C" const float D_L09_002D2848[];
extern "C" const char D_L09_002D28E8[];
extern "C" const float D_L09_002D2918[];
extern "C" const char D_L09_002D28F8[];
extern "C" const char D_L09_002D2908[];
extern "C" const char D_L09_002D28B8[];
extern "C" const char D_L09_002D28A8[];
extern "C" const char D_L09_002D2878[];
extern "C" const char D_L09_002D28B0[];
extern "C" const char D_L09_002D28C8[];
extern "C" const char D_L09_002D28D8[];
extern "C" const Values30 D_L09_002D2D18[];
extern "C" const float D_L09_002D2DD8[];
extern "C" const float D_L09_002D2D78[];
extern "C" const Block28 D_L09_002D30C8;
extern "C" const float D_L09_002D3050[];
extern "C" const float D_L09_002D30F0[];
extern "C" const float D_L09_002D3208;
extern "C" const float D_L09_002D3280;
extern "C" const char D_L09_002D2F18[];
extern "C" const char D_L09_002D2F48[];
extern "C" const char D_L09_002D2F58[];
extern "C" const char D_L09_002D2F68[];
extern "C" const float D_L09_002D2F78[];
extern "C" const Block08 D_L09_002D2E98[];
extern "C" const char D_L09_002D2ED8[];
extern "C" const char D_L09_002D2F08[];
extern "C" const char D_L09_002D2EF8[];
extern "C" const char D_L09_002D2EE8[];
extern "C" const Values30 D_L09_002D3430[];
extern "C" const char D_L09_002D34B0[];
extern "C" const char D_L09_002D34C0[];
extern "C" const char D_L09_002D34A0[];
extern "C" const float D_L09_002D34F0[];
extern "C" const char D_L09_002D3498[];
extern "C" const char D_L09_002D34D0[];
extern "C" const char D_L09_002D34E0[];
extern "C" const float D_L09_002D3940[];
extern "C" const float D_L09_002D39A0[];
extern "C" const char D_L09_002D3A88[];
extern "C" const char D_L09_002D3AC0[];
extern "C" const char D_L09_002D3A50[];
extern "C" const float D_L09_002D3A80[];
extern "C" const char D_L09_002D3A60[];
extern "C" const char D_L09_002D3A70[];
extern "C" const char D_L09_002D3A20[];
extern "C" const char D_L09_002D3A00[];
extern "C" const char D_L09_002D3970[];
extern "C" const char D_L09_002D3A08[];
extern "C" const char D_L09_002D3A30[];
extern "C" const char D_L09_002D3A40[];
extern "C" int D_L09_002933A0[];
extern "C" const Values30 D_L09_002D3F58[];
extern "C" const float D_L09_002D3FB8[];
extern "C" const float D_L09_002D4018[];
extern "C" const char D_L09_002D4090[];
extern "C" const float D_L09_002D40B0[];
extern "C" const char D_L09_002D40A0[];
extern "C" const char D_L09_002D4070[];
extern "C" const char D_L09_002D4060[];
extern "C" const Block08 D_L09_002D4048[];
extern "C" const Vec3 D_L09_002D44F0;
extern "C" Block18 D_L09_002D4A88[];
extern "C" Block18 D_L09_002D4AD0[];
extern "C" Block18 D_L09_002D4B18[];
extern "C" Block18 D_L09_002D4B60[];
extern "C" Block18 D_L09_002D4BA8[];
extern "C" Block18 D_L09_002D4BF0[];
extern "C" Block18 D_L09_002D4C38[];
extern "C" Block18 D_L09_002D4C80[];
extern "C" const char D_L09_002D20B8[];
extern "C" const float g_porkBombGun_bombGrav;
extern "C" const float D_L09_002D5EA0;
extern "C" const char D_L09_002D20D0[];
extern "C" const char _vt$18AcidFoodSplashType[];
extern "C" const char _vt$15ArenaCartSiphon[];
extern "C" int D_L09_00294EF0[];
extern "C" const char _vt$19ArenaCartSiphonType[];
extern "C" const float D_L09_002D20DC;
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
extern "C" const char _vt$8Teleport[];
extern "C" const char _vt$12TeleportType[];
extern "C" const char _vt$8TimeWarp[];
extern "C" const char _vt$12TimeWarpType[];
extern "C" const char _vt$16WalloperBurnType[];
extern "C" const char D_L09_00295DF8[];
extern "C" const char D_L09_00295F50[];
extern "C" const char D_L09_002960A8[];
extern "C" const char D_L09_00296200[];
extern "C" const char D_L09_00296358[];
extern "C" const char D_L09_002964B0[];
extern "C" const char D_L09_00296608[];
extern "C" const char D_L09_00296760[];
extern "C" const char D_L09_002968B8[];
extern "C" const char D_L09_00296A10[];
extern "C" const char D_L09_00296B68[];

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

inline ArenaCartSiphon::ArenaCartSiphon()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = _vt$15ArenaCartSiphon;
    unk_6C = 0;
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

struct ArenaCartSiphonType_ : EffectType {
    ArenaCartSiphonType_() { vtable = _vt$19ArenaCartSiphonType; }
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
static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("func_L09_183AE8");

Vec4 D_L09_003D3748(0.0f, 0.0f, 0.0f, 1.0f);
Handle D_L09_003D3758[3];
Handle D_L09_003D3770[1];
Handle D_L09_003D3778;
Handle D_L09_003D3780;
Config14 D_L09_003D3788[3] = {
    {
        D_L09_002D22B0, 1.0f, D_L09_002D2310[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L09_002D22B0, 1.25f, D_L09_002D2310[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L09_002D22B0, 3.0f, D_L09_002D2310[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    }
};
Config14 D_L09_003D37C8[3] = {
    {
        D_L09_002D22C0, 1.0f, D_L09_002D2310[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L09_002D22C0, 1.25f, D_L09_002D2310[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L09_002D22C0, 3.0f, D_L09_002D2310[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    }
};
Config14 D_L09_003D3808 = {
    D_L09_002D22C0, 0, D_L09_002D2310[1],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L09_003D3820 = {
    D_L09_002D22E0, 0, 0, 0, 1, 0, D_L09_002D2280, cosf(0.15707964f), &D_L09_002D2320[1]
};
Config18 D_L09_003D3838 = {
    g_AnimData_None, 0, 0, 0, 1, 0, D_L09_002D22D0, cosf(0.15707964f), &D_L09_002D2320[1]
};
Config3C D_L09_003D3850[3] = {
    {
        D_L09_002D22A0, D_L09_002D22F0[0], D_L09_002D2300[0], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L09_002D22A0, D_L09_002D22F0[1], D_L09_002D2300[1], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L09_002D22A0, D_L09_002D22F0[2], D_L09_002D2300[2], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        3.0f, 0.9f, 0, 0xC8F5462D
    }
};
Config18A D_L09_003D3908[3] = {
    {
        D_L09_002D2290, 3.0f, 3.5f, (unsigned int)D_L09_002D2310[0], &D_L09_002D2320[0],
        &D_L09_002D23B0[0]
    },
    {
        D_L09_002D2290, 3.0f, 3.5f, (unsigned int)D_L09_002D2310[1], &D_L09_002D2320[1],
        &D_L09_002D23B0[1]
    },
    {
        D_L09_002D2290, 4.0f, 5.5f, (unsigned int)D_L09_002D2310[2], &D_L09_002D2320[2],
        &D_L09_002D23B0[2]
    }
};
Config14A D_L09_003D3950[3] = {
    {
        D_L09_002D2290, 5.0f, (unsigned int)D_L09_002D2310[0], &D_L09_002D2320[0],
        &D_L09_002D23B0[0]
    },
    {
        D_L09_002D2290, 5.0f, (unsigned int)D_L09_002D2310[1], &D_L09_002D2320[1],
        &D_L09_002D23B0[1]
    },
    {
        D_L09_002D2290, 5.0f, (unsigned int)D_L09_002D2310[2], &D_L09_002D2320[2],
        &D_L09_002D23B0[2]
    }
};
Config20 D_L09_003D3990[3] = {
    {
        D_L09_002D2290, D_L09_002D2290, D_L09_002D2280, D_L09_002D2310[0], 3.0f, &D_L09_002D2320[0],
        &D_L09_002D23B0[0]
    },
    {
        D_L09_002D2290, D_L09_002D2290, D_L09_002D2280, D_L09_002D2310[1], 3.0f, &D_L09_002D2320[1],
        &D_L09_002D23B0[1]
    },
    {
        D_L09_002D2290, D_L09_002D2290, D_L09_002D2280, D_L09_002D2310[2], 3.0f, &D_L09_002D2320[2],
        &D_L09_002D23B0[2]
    }
};
Config1C D_L09_003D39F0 = {
    D_L09_002D2630, D_L09_002D2630, D_L09_002D2620, 0.4f, cosf(0.2617994f), D_L09_002D2660,
    D_L09_002D2690
};
DirectionEntry D_L09_003D3A10[2] = {
    {
        3, (D_L09_002D2848[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L09_002D2848[18] / (4.0f * (1.0f / 25.0f))) / 1.75f), 0.125f
    }
};
Handle D_L09_003D3A28[3][12][6];
Config14 D_L09_003D40E8[2] = {
    {
        D_L09_002D28E8, 1.5f, D_L09_002D2918[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L09_002D28E8, 3.0f, D_L09_002D2918[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L09_003D4110[2] = {
    {
        D_L09_002D28F8, 1.5f, D_L09_002D2918[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L09_002D28F8, 3.0f, D_L09_002D2918[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L09_003D4138 = {
    D_L09_002D2908, 0, D_L09_002D2918[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L09_003D4150[2] = {
    {
        &D_L09_003D3A10[0], &D_L09_003D3A10[0], D_L09_002D28B8, 0.5f, 3.0f, D_L09_002D2848,
        D_L09_002D28A8, cosf(0.17453294f)
    },
    {
        &D_L09_003D3A10[1], &D_L09_003D3A10[0], D_L09_002D28B8, 0.5f, 3.0f, D_L09_002D2878,
        D_L09_002D28B0, cosf(0.17453294f)
    }
};
Config18 D_L09_003D4190[2] = {
    {
        D_L09_002D28C8, 0, 0, 0, 1, 0, &D_L09_003D3A10[0], cosf(0.15707964f), D_L09_002D2848
    },
    {
        D_L09_002D28C8, 0, 0, 0, 1, 0, &D_L09_003D3A10[0], cosf(0.15707964f), D_L09_002D2878
    }
};
Config18 D_L09_003D41C0[2] = {
    {
        D_L09_002D28D8, 0, 0, 0, 1, 0, &D_L09_003D3A10[0], cosf(0.15707964f), D_L09_002D2848
    },
    {
        D_L09_002D28D8, 0, 0, 0, 1, 0, &D_L09_003D3A10[0], cosf(0.15707964f), D_L09_002D2878
    }
};
Config18A D_L09_003D41F0[2] = {
    {
        &D_L09_003D3A10[0], 3.0f, 3.5f, (unsigned int)D_L09_002D2918[0], D_L09_002D2848,
        D_L09_002D28A8
    },
    {
        &D_L09_003D3A10[1], 3.0f, 3.5f, (unsigned int)D_L09_002D2918[1], D_L09_002D2878,
        D_L09_002D28B0
    }
};
Config14A D_L09_003D4220[2] = {
    {
        &D_L09_003D3A10[0], 5.0f, (unsigned int)D_L09_002D2918[0], D_L09_002D2848, D_L09_002D28A8
    },
    {
        &D_L09_003D3A10[1], 5.0f, (unsigned int)D_L09_002D2918[1], D_L09_002D2878, D_L09_002D28B0
    }
};
Handle D_L09_003D4248[3];
unsigned int g_aLizardThugShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_aLizardThugShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L09_003D4268[1];
Handle D_L09_003D4270[3][12][6];
Handle D_L09_003D4930[1];
DirectionEntry D_L09_003D4938[2] = {
    {
        17, (D_L09_002D2D18[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L09_002D2D18[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L09_003D4950[2] = {
    {
        17, (D_L09_002D2DD8[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L09_002D2DD8[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L09_003D4968[2] = {
    {
        19, (D_L09_002D2D78[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        19, ((D_L09_002D2D78[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
Config58 D_L09_003D4980 = {
    D_L09_002D30C8, 0.2f, 3.0f, 0.25f, 0.1f, 0xFFFFFFFF, 0x00FFFFFF, 0x00111111, 1.0f, 0.1f,
    0xA552C8CB, 0x38A6ED64
};
Config10 D_L09_003D49D8[2] = {
    {
        0, D_L09_002D3050[11], 0.5f, 0.5f
    },
    {
        0, D_L09_002D3050[26], 0.5f, 0.5f
    }
};
Config10 D_L09_003D49F8[2] = {
    {
        0, D_L09_002D30F0[13], 0.5f, 0.5f
    },
    {
        0, D_L09_002D30F0[29], 0.5f, 0.5f
    }
};
Config10 D_L09_003D4A18 = {
    D_L09_002D3208, 8.0f, 0.5f, 0.5f
};
Config10 D_L09_003D4A28 = {
    D_L09_002D3280, 15.0f, 0.5f, 0.5f
};
Config3CA D_L09_003D4A38[2] = {
    {
        &D_L09_003D4938[1], D_L09_002D2F18, D_L09_002D2F48, D_L09_002D2F58, D_L09_002D2F68, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L09_002D2F78[0], 0.99f, &D_L09_002D2D18[0],
        &D_L09_002D2E98[0]
    },
    {
        &D_L09_003D4938[1], D_L09_002D2F18, D_L09_002D2F48, D_L09_002D2F58, D_L09_002D2F68, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L09_002D2F78[1], 0.99f, &D_L09_002D2D18[1],
        &D_L09_002D2E98[1]
    }
};
Config14 D_L09_003D4AB0 = {
    D_L09_002D2ED8, 0, D_L09_002D2F78[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config14 D_L09_003D4AC8[2] = {
    {
        D_L09_002D2F08, 3.0f, D_L09_002D2F78[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L09_002D2F08, 5.0f, D_L09_002D2F78[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L09_003D4AF0[2] = {
    {
        D_L09_002D2EF8, 1.5f, D_L09_002D2F78[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L09_002D2EF8, 3.0f, D_L09_002D2F78[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L09_003D4B18 = {
    D_L09_002D2EE8, 1.5f, D_L09_002D2F78[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Handle D_L09_003D4B30[1];
Handle D_L09_003D4B38[3][12][6];
Handle D_L09_003D51F8[2];
DirectionEntry D_L09_003D5208[2] = {
    {
        3, (D_L09_002D3430[0].unk_00[6] / (10.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L09_002D3430[1].unk_00[6] / (10.0f * (1.0f / 25.0f))) / 1.6f), 0.125f
    }
};
AngleConst D_L09_003D5220 = {
    cosf(0.7853982f)
};
Config18 D_L09_003D5228[2] = {
    {
        D_L09_002D34B0, 0, 0, 0, 1, 0, &D_L09_003D5208[0], cosf(0.15707964f), &D_L09_002D3430[0]
    },
    {
        D_L09_002D34B0, 0, 0, 0, 1, 0, &D_L09_003D5208[0], cosf(0.15707964f), &D_L09_002D3430[1]
    }
};
Config18 D_L09_003D5258[2] = {
    {
        D_L09_002D34C0, 0, 0, 0, 1, 0, &D_L09_003D5208[0], cosf(0.15707964f), &D_L09_002D3430[0]
    },
    {
        D_L09_002D34C0, 0, 0, 0, 1, 0, &D_L09_003D5208[0], cosf(0.15707964f), &D_L09_002D3430[1]
    }
};
Config20 D_L09_003D5288[2] = {
    {
        &D_L09_003D5208[0], &D_L09_003D5208[0], D_L09_002D34A0, D_L09_002D34F0[0], 3.0f,
        &D_L09_002D3430[0], &D_L09_002D3430[2]
    },
    {
        &D_L09_003D5208[1], &D_L09_003D5208[0], D_L09_002D34A0, D_L09_002D34F0[1], 3.0f,
        &D_L09_002D3430[1], D_L09_002D3498
    }
};
Config18A D_L09_003D52C8[2] = {
    {
        &D_L09_003D5208[0], 3.0f, 3.5f, (unsigned int)D_L09_002D34F0[0], &D_L09_002D3430[0],
        &D_L09_002D3430[2]
    },
    {
        &D_L09_003D5208[1], 3.0f, 3.5f, (unsigned int)D_L09_002D34F0[1], &D_L09_002D3430[1],
        D_L09_002D3498
    }
};
Config14A D_L09_003D52F8[2] = {
    {
        &D_L09_003D5208[0], 8.0f, (unsigned int)D_L09_002D34F0[0], &D_L09_002D3430[0],
        &D_L09_002D3430[2]
    },
    {
        &D_L09_003D5208[1], 10.0f, (unsigned int)D_L09_002D34F0[1], &D_L09_002D3430[1],
        D_L09_002D3498
    }
};
Config14 D_L09_003D5320[2] = {
    {
        D_L09_002D34D0, 1.5f, D_L09_002D34F0[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L09_002D34D0, 3.0f, D_L09_002D34F0[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L09_003D5348 = {
    D_L09_002D34E0, 0, D_L09_002D34F0[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData
};
Handle D_L09_003D5360[3];
Handle D_L09_003D5378[3][12][6];
Handle D_L09_003D5A38[4];
DirectionEntry D_L09_003D5A58[2] = {
    {
        3, (D_L09_002D3940[6] / (4.0f * (1.0f / 25.0f))), 0.12f
    },
    {
        3, ((D_L09_002D3940[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.12f
    }
};
DirectionEntry D_L09_003D5A70[2] = {
    {
        8, (D_L09_002D39A0[6] / (4.0f * (1.0f / 25.0f))), 0.12f
    },
    {
        8, ((D_L09_002D39A0[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.12f
    }
};
Config50 g_aSpiderBot_SuperLaser_hitDustEmitter = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, cosf(0.43633232f), 0, 0, D_L09_002D3A88
};
Config50 g_aSpiderBot_SuperLaser_muzzelDustEmitter = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, cosf(0.43633232f), 0, 0, D_L09_002D3AC0
};
Config14 D_L09_003D5B28[2] = {
    {
        D_L09_002D3A50, 1.5f, D_L09_002D3A80[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L09_002D3A50, 3.0f, D_L09_002D3A80[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L09_003D5B50[2] = {
    {
        D_L09_002D3A60, 1.5f, D_L09_002D3A80[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L09_002D3A60, 3.0f, D_L09_002D3A80[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L09_003D5B78 = {
    D_L09_002D3A70, 0, D_L09_002D3A80[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L09_003D5B90[2] = {
    {
        &D_L09_003D5A58[0], &D_L09_003D5A58[0], D_L09_002D3A20, D_L09_002D3A80[0], 3.0f,
        D_L09_002D3940, D_L09_002D3A00
    },
    {
        &D_L09_003D5A58[1], &D_L09_003D5A58[1], D_L09_002D3A20, D_L09_002D3A80[1], 3.0f,
        D_L09_002D3970, D_L09_002D3A08
    }
};
Config18 D_L09_003D5BD0[2] = {
    {
        D_L09_002D3A30, 0, 0, 0, 1, 0, &D_L09_003D5A58[0], cosf(0.15707964f), D_L09_002D3940
    },
    {
        D_L09_002D3A30, 0, 0, 0, 1, 0, &D_L09_003D5A58[0], cosf(0.15707964f), D_L09_002D3970
    }
};
Config18 D_L09_003D5C00[2] = {
    {
        D_L09_002D3A40, 0, 0, 0, 1, 0, &D_L09_003D5A58[0], cosf(0.15707964f), D_L09_002D3940
    },
    {
        D_L09_002D3A40, 0, 0, 0, 1, 0, &D_L09_003D5A58[0], cosf(0.15707964f), D_L09_002D3970
    }
};
Config18A D_L09_003D5C30[2] = {
    {
        &D_L09_003D5A58[0], 3.0f, 3.5f, (unsigned int)D_L09_002D3A80[0], D_L09_002D3940,
        D_L09_002D3A00
    },
    {
        &D_L09_003D5A58[1], 3.0f, 3.5f, (unsigned int)D_L09_002D3A80[1], D_L09_002D3970,
        D_L09_002D3A08
    }
};
Config14A D_L09_003D5C60[2] = {
    {
        &D_L09_003D5A58[0], 5.0f, (unsigned int)D_L09_002D3A80[0], D_L09_002D3940, D_L09_002D3A00
    },
    {
        &D_L09_003D5A58[1], 5.0f, (unsigned int)D_L09_002D3A80[1], D_L09_002D3970, D_L09_002D3A08
    }
};
unsigned int g_ASBShotSmoke_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 4, 10, 0);
unsigned int g_ASBShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_ASBShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L09_003D5C98[1];
Config2C D_L09_003D5CA0[3] = {
    {
        0.025f, 0.05f, 83.0f, 83.0f, 0, 0.6f * (1.0f / 25.0f), 1.0f, 1.0f,
        6.75f * (1.0f / 25.0f) * (1.0f / 25.0f), 10.0f, D_L09_002933A0[0]
    },
    {
        0.025f, 0.05f, 83.0f, 83.0f, 0, 0.6f * (1.0f / 25.0f), 1.0f, 1.0f,
        6.75f * (1.0f / 25.0f) * (1.0f / 25.0f), 10.0f, D_L09_002933A0[1]
    },
    {
        0.025f, 0.05f, 83.0f, 83.0f, 0, 0.6f * (1.0f / 25.0f), 1.0f, 1.0f,
        6.75f * (1.0f / 25.0f) * (1.0f / 25.0f), 10.0f, D_L09_002933A0[2]
    }
};
Handle D_L09_003D5D28[2];
Handle D_L09_003D5D38[3][12][6];
Handle D_L09_003D63F8[1];
DirectionEntry D_L09_003D6400[2] = {
    {
        3, (D_L09_002D3F58[0].unk_00[6] / (2.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L09_002D3F58[1].unk_00[6] / (2.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
DirectionEntry D_L09_003D6418[2] = {
    {
        5, (D_L09_002D3FB8[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        5, ((D_L09_002D3FB8[18] / (4.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
const DirectionEntry D_L09_003D6430 = {
    5, (D_L09_002D4018[6] / (4.0f * (1.0f / 25.0f))), 0.125f
};
Config14 D_L09_003D6440[2] = {
    {
        D_L09_002D4090, 1.5f, D_L09_002D40B0[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L09_002D4090, 3.0f, D_L09_002D40B0[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L09_003D6468 = {
    D_L09_002D40A0, 0, D_L09_002D40B0[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L09_003D6480[2] = {
    {
        D_L09_002D4070, 0, 0, 0, 1, 0, &D_L09_003D6400[0], cosf(0.15707964f), &D_L09_002D3F58[0]
    },
    {
        D_L09_002D4070, 0, 0, 0, 1, 0, &D_L09_003D6400[0], cosf(0.15707964f), &D_L09_002D3F58[1]
    }
};
Config1C D_L09_003D64B0[2] = {
    {
        &D_L09_003D6400[0], &D_L09_003D6400[0], D_L09_002D4060, D_L09_002D40B0[0], cosf(0.2617994f),
        &D_L09_002D3F58[0], &D_L09_002D4048[0]
    },
    {
        &D_L09_003D6400[1], &D_L09_003D6400[0], D_L09_002D4060, D_L09_002D40B0[1], cosf(0.2617994f),
        &D_L09_002D3F58[1], &D_L09_002D4048[1]
    }
};
Handle g_beemine_soundHandles[12];
Config28 D_L09_003D6548 = {
    D_L09_002D44F0, 1.25f, 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 0.8f, 0.7f, 0.99215674f,
    -0.125f, 1
};
Handle D_L09_003D6570;
Handle D_L09_003D6578[1];
unsigned int g_BlasterShot_bullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShot_bullet_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_bullet_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 0, 0, 1, 7, 0);
unsigned int g_BlasterShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
AngleConst D_L09_003D6594 = {
    sinf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L09_003D6598 = {
    cosf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L09_003D659C = {
    sinf(0.9f * (1.0f / 25.0f))
};
AngleConst D_L09_003D65A0 = {
    cosf(0.9f * (1.0f / 25.0f))
};
unsigned int D_L09_003D65A4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int D_L09_003D65A8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
unsigned int D_L09_003D65AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
AngleConst D_L09_003D65B0 = {
    sinf(3.0f * (1.0f / 25.0f))
};
AngleConst D_L09_003D65B4 = {
    cosf(3.0f * (1.0f / 25.0f))
};
BoltActorGrid g_boltActor;
Handle D_L09_003D80B8[1];
Handle D_L09_003D80C0[1];
Config48 D_L09_003D80C8[8] = {
    {
        D_L09_002D4A88[0], D_L09_002D4A88[1], D_L09_002D4A88[2]
    },
    {
        D_L09_002D4AD0[0], D_L09_002D4AD0[1], D_L09_002D4AD0[2]
    },
    {
        D_L09_002D4B18[0], D_L09_002D4B18[1], D_L09_002D4B18[2]
    },
    {
        D_L09_002D4B60[0], D_L09_002D4B60[1], D_L09_002D4B60[2]
    },
    {
        D_L09_002D4BA8[0], D_L09_002D4BA8[1], D_L09_002D4BA8[2]
    },
    {
        D_L09_002D4BF0[0], D_L09_002D4BF0[1], D_L09_002D4BF0[2]
    },
    {
        D_L09_002D4C38[0], D_L09_002D4C38[1], D_L09_002D4C38[2]
    },
    {
        D_L09_002D4C80[0], D_L09_002D4C80[1], D_L09_002D4C80[2]
    }
};
Handle D_L09_003D8308;
Handle D_L09_003D8310;
unsigned int D_L09_003D8318 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L09_002D20B8);
unsigned int g_explosiveBee_glowMat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 2);
unsigned int g_explosiveBee_glowMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int g_explosiveBee_wingMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 0, 1, 1, 0, 0, 6, 0);
unsigned int D_L09_003D8328[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L09_003D8348[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0)
};
unsigned int D_L09_003D8368 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
Handle D_L09_003D8370[12];
unsigned int g_mSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L09_003D83D8[1];
unsigned int g_mlSphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
unsigned int g_mlSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L09_003D83E8;
Handle D_L09_003D83F0;
Handle D_L09_003D83F8;
Handle D_L09_003D8400[1];
Handle D_L09_003D8408[8];
Handle D_L09_003D8448;
Handle D_L09_003D8450[4];
Config54 D_L09_003D8470 = {
    g_porkBombGun_bombGrav, 0.6f, 0.5f, 0.65f, 0.5f, 0.9f, 0.01f * (1.0f / 25.0f), 0.95f, 0.85f,
    0.15f * 25.0f, 2, 3.0f / 30.0f * 25.0f, 0, 0.017f * 25.0f, 5.0f, 100.0f, 2152
};
Handle D_L09_003D84C8;
unsigned int g_powAmmoGlow1Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_powAmmoGlow2Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 10, 0);
Config48A D_L09_003D84D8 = {
    0.97f, 0, 0, 0, D_L09_002D5EA0, D_L09_002D5EA0, 0.6f, 1.0f, 0, 6.2831855f, -0.02f, 0.02f,
    2.0f * 25.0f, 3.0f * 25.0f, 0x60FFFFFF, 0x80FFFFFF, 1, 1
};
Handle D_L09_003D8520[12][6];
Handle D_L09_003D8760[2];
Handle D_L09_003D8770;
Handle D_L09_003D8778;
Handle D_L09_003D8780;
FlareConfig D_L09_003D8788 = {
    11,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
    1.2f, 0, 0.7853982f * (1.0f / 25.0f), 1.0471976f * (1.0f / 25.0f), 0.1f, 0.2f,
    7.853981f * (1.0f / 25.0f), 1.0f, 1.0f, 31.415926f * (1.0f / 25.0f), 0.2f, 0.4f, 0.6f, 0,
    0x00400000, 64, 0x00400040, 0xFFFFFF80, 0, 0, 0, 0, -20.943952f * (1.0f / 25.0f), 1.0f, 1.0f,
    6.2831855f * (1.0f / 25.0f), 0.05f, 0.1f, 0.7f, 0x00400000, 0x00800000, 0x00400040, 0x00800040,
    0xFFFFFFFF
};
LightningTreeConfig D_L09_003D8828 = {
    32, 56, Block40(), -0.6108653f, 0.6108653f, 0.3f, 0.5f, 1, 2, 3, 3, 0.1f, 0.01f, 0.01f, 0xFFFF9999
};
Handle D_L09_003D88A0;
Handle D_L09_003D88A8[1];
Handle D_L09_003D88B0[1];
unsigned int g_shockRocketShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 4, 0, 0, 1, 1, 1, 1, 7, 0);
unsigned int g_shockRocketShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 3, 7, 0);
Handle D_L09_003D88C0[1];
LightningTreeConfig D_L09_003D88C8 = {
    4, 4, Block40(), -0.34906587f, 0.34906587f, 0.25f, 0.75f, 3, 3, 4, 4, 0.2f, 0.2f, 0.2f, 0xFFFF9999
};
WhipEmitterConfig g_fireWhipEmitDefault = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5, 7
};
unsigned int g_spitfireWhipInner = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle D_L09_003D89A8;
Handle D_L09_003D89B0;
Handle D_L09_003D89B8;
AngleConst D_L09_003D89C0 = {
    cosf(0.6108653f)
};
unsigned int g_walloper_sphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 1, 0, 1, 1, 2, 0);
unsigned int g_walloper_sphereCardMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 0, 0, 1, 1, 6, 0);
Handle D_L09_003D89D0;
Handle D_L09_003D89D8[2];
WhipEmitterConfig g_Wrench_spitFireConfig = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5
};
Handle D_L09_003D8A50[2];
Handle D_L09_003D8A60[4];
unsigned int D_L09_003D8A80 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L09_003D8A84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L09_003D8A88 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L09_002D20D0);
AcidFoodSplashType_ AcidFoodSplashType;
ArenaCartSiphon D_L09_003D8A98[7];
Config2C D_L09_003D8DC8[3] = {
    {
        0.025f, 0.05f, 200.0f, 200.0f, 0, 0.6f * (1.0f / 25.0f), 1.0f, 1.0f,
        -6.75f * (1.0f / 25.0f) * (1.0f / 25.0f), 10.0f, D_L09_00294EF0[0]
    },
    {
        0.025f, 0.05f, 200.0f, 200.0f, 0, 0.6f * (1.0f / 25.0f), 1.0f, 1.0f,
        -6.75f * (1.0f / 25.0f) * (1.0f / 25.0f), 10.0f, D_L09_00294EF0[1]
    },
    {
        0.025f, 0.05f, 200.0f, 200.0f, 0, 0.6f * (1.0f / 25.0f), 1.0f, 1.0f,
        -6.75f * (1.0f / 25.0f) * (1.0f / 25.0f), 10.0f, D_L09_00294EF0[2]
    }
};
ArenaCartSiphonType_ ArenaCartSiphonType;
LightningTreeConfig g_ccLTConfig2 = {
    4, 8, Block40(), D_L09_002D20DC, 0, 1.5f, 2.0f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
};
ContagiousChargeType_ ContagiousChargeType;
DeathSparkles D_L09_003D8ED8[31];
DeathSparklesType_ DeathSparklesType;
ElectricEffect g_electric_for_init;
GooSplash D_L09_003D9250[30];
GooSplashType_ GooSplashType;
LightningTreeType_ LightningTreeType;
MobyBoneGlowType_ MobyBoneGlowType;
MobyColorAndFlashEffect D_L09_003D9E20;
MobyFlameType_ MobyFlameType;
MobyPoisonType_ MobyPoisonType;
MobyShockedType_ MobyShockedType;
Teleport D_L09_003D9E40;
TeleportType_ TeleportType;
TimeWarp D_L09_003D9E70[30];
TimeWarpType_ TimeWarpType;
WalloperBurnType_ WalloperBurnType;
unsigned int g_BlasterShared_muzzle_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShared_muzzle_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShared_muzzle_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int D_L09_003DA250[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L09_003DA270[8] = {
    0,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
Handle D_L09_003DA290[2];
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
EffectMaterialSet D_L09_003DA480[13] = {
    {
        D_L09_00295DF8, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L09_00295F50, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L09_002960A8, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L09_00296200, -1, 0, -1, 0, -1, 0, 237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L09_00296358, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L09_00296200, -1, 0, -1, 0, -1, 0, 238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L09_00295F50, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L09_002964B0, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L09_00296608, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L09_00296760, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L09_002968B8, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L09_00296A10, 75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 3, 6, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        17,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L09_00296B68, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        88,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(12, 0, 0, 1, 1, 1, 0, 7, 10, 2)
    }
};
