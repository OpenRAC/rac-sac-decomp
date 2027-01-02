/* func_L14_1855D8 -- 27944 bytes.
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
 *
 * Adapted from rac-sac-decomp src/levels/09_cafeteria/func_L09_183AE8.cc, which
 * holds most of the same types and values. The names of the static tables are
 * ours; the compiler orders some address loads by name.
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

struct OrientedState {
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
    Vec4 unk_5C;

    OrientedState();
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

extern "C" const float D_L14_00295E58[];
extern "C" const char D_L14_00297B30[];
extern "C" const char D_L14_00297C88[];
extern "C" const char D_L14_00297DE0[];
extern "C" const char D_L14_00297F38[];
extern "C" const char D_L14_00298090[];
extern "C" const char D_L14_002981E8[];
extern "C" const char D_L14_00298340[];
extern "C" const char D_L14_00298498[];
extern "C" const char D_L14_002985F0[];
extern "C" const char D_L14_00298748[];
extern "C" const char D_L14_002988A0[];
extern "C" const char D_L14_002D3D78[];
extern "C" const char D_L14_002D3D90[];
extern "C" const float D_L14_002D3D9C;
extern "C" const char D_L14_002D4080[];
extern "C" const char D_L14_002D4090[];
extern "C" const char D_L14_002D40A0[];
extern "C" const char D_L14_002D40B0[];
extern "C" const char D_L14_002D40C0[];
extern "C" const char D_L14_002D40D0[];
extern "C" const char D_L14_002D40E0[];
extern "C" const float D_L14_002D40F0[];
extern "C" const float D_L14_002D4100[];
extern "C" const float D_L14_002D4110[];
extern "C" const Block30 D_L14_002D4120[];
extern "C" const Block08 D_L14_002D41B0[];
extern "C" const char D_L14_002D4420[];
extern "C" const char D_L14_002D4430[];
extern "C" const char D_L14_002D4460[];
extern "C" const char D_L14_002D4490[];
extern "C" const Values30 D_L14_002D46B8[];
extern "C" const Block08 D_L14_002D4718[];
extern "C" const char D_L14_002D4728[];
extern "C" const char D_L14_002D4738[];
extern "C" const char D_L14_002D4748[];
extern "C" const char D_L14_002D4758[];
extern "C" const char D_L14_002D4768[];
extern "C" const char D_L14_002D4778[];
extern "C" const float D_L14_002D4788[];
extern "C" const Values30 D_L14_002D4B88[];
extern "C" const float D_L14_002D4BE8[];
extern "C" const float D_L14_002D4C48[];
extern "C" const Block08 D_L14_002D4D08[];
extern "C" const char D_L14_002D4D48[];
extern "C" const char D_L14_002D4D58[];
extern "C" const char D_L14_002D4D68[];
extern "C" const char D_L14_002D4D78[];
extern "C" const char D_L14_002D4D88[];
extern "C" const char D_L14_002D4DB8[];
extern "C" const char D_L14_002D4DC8[];
extern "C" const char D_L14_002D4DD8[];
extern "C" const float D_L14_002D4DE8[];
extern "C" const float D_L14_002D4EC0[];
extern "C" const Block28 D_L14_002D4F38;
extern "C" const float D_L14_002D4F60[];
extern "C" const float D_L14_002D5078;
extern "C" const float D_L14_002D50F0;
extern "C" const Values30 D_L14_002D52A0[];
extern "C" const Block08 D_L14_002D5300[];
extern "C" const char D_L14_002D5310[];
extern "C" const char D_L14_002D5320[];
extern "C" const char D_L14_002D5330[];
extern "C" const char D_L14_002D5340[];
extern "C" const char D_L14_002D5350[];
extern "C" const float D_L14_002D5360[];
extern "C" const Values30 D_L14_002D57B0[];
extern "C" const float D_L14_002D5810[];
extern "C" const Block08 D_L14_002D5870[];
extern "C" const char D_L14_002D5890[];
extern "C" const char D_L14_002D58A0[];
extern "C" const char D_L14_002D58B0[];
extern "C" const char D_L14_002D58C0[];
extern "C" const char D_L14_002D58D0[];
extern "C" const char D_L14_002D58E0[];
extern "C" const float D_L14_002D58F0[];
extern "C" const char D_L14_002D58F8[];
extern "C" const char D_L14_002D5930[];
extern "C" const Values30 D_L14_002D5DC0[];
extern "C" const float D_L14_002D5E20[];
extern "C" const float D_L14_002D5E80[];
extern "C" const Block08 D_L14_002D5EB0[];
extern "C" const char D_L14_002D5EC8[];
extern "C" const char D_L14_002D5ED8[];
extern "C" const char D_L14_002D5EF8[];
extern "C" const char D_L14_002D5F08[];
extern "C" const float D_L14_002D5F18[];
extern "C" const Vec3 D_L14_002D6428;
extern "C" Block18 D_L14_002D69A8[];
extern "C" Block18 D_L14_002D69F0[];
extern "C" Block18 D_L14_002D6A38[];
extern "C" Block18 D_L14_002D6A80[];
extern "C" Block18 D_L14_002D6AC8[];
extern "C" Block18 D_L14_002D6B10[];
extern "C" Block18 D_L14_002D6B58[];
extern "C" Block18 D_L14_002D6BA0[];
extern "C" const float D_L14_002D7E38;
extern "C" const char Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData[];
extern "C" const char g_AnimData_None[];
extern "C" const float g_porkBombGun_bombGrav;
extern "C" const char _vt$18AcidFoodSplashType[];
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

inline OrientedState::OrientedState() : unk_5C(0.0f, 0.0f, 0.0f, 1.0f)
{

}

/* The compiler generates this function for the static objects below; the label
   gives it the name of the unit.  */
static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("func_L14_1855D8");

Vec4 D_L14_003D5840(0.0f, 0.0f, 0.0f, 1.0f);
Handle dodgeballHitSound_L14_3D5850;
Handle dodgeballCannonFireSound_L14_3D5858;
Handle doorBridgeSounds_L14_3D5860[2];
Handle flippyFloorFlipSound_L14_3D5870;
Handle sentryMissileExplosionSound_L14_3D5878;
Handle sentryTurretSounds_L14_3D5880[5];
Config14 D_L14_003D58A8[3] = {
    {
        D_L14_002D40B0, 1.0f, D_L14_002D4110[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L14_002D40B0, 1.25f, D_L14_002D4110[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L14_002D40B0, 3.0f, D_L14_002D4110[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    }
};
Config14 D_L14_003D58E8[3] = {
    {
        D_L14_002D40C0, 1.0f, D_L14_002D4110[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L14_002D40C0, 1.25f, D_L14_002D4110[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L14_002D40C0, 3.0f, D_L14_002D4110[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    }
};
Config14 D_L14_003D5928 = {
    D_L14_002D40C0, 0, D_L14_002D4110[1],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L14_003D5940 = {
    D_L14_002D40E0, 0, 0, 0, 1, 0, D_L14_002D4080, cosf(0.15707964f), &D_L14_002D4120[1]
};
Config18 D_L14_003D5958 = {
    g_AnimData_None, 0, 0, 0, 1, 0, D_L14_002D40D0, cosf(0.15707964f), &D_L14_002D4120[1]
};
Config3C D_L14_003D5970[3] = {
    {
        D_L14_002D40A0, D_L14_002D40F0[0], D_L14_002D4100[0], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L14_002D40A0, D_L14_002D40F0[1], D_L14_002D4100[1], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L14_002D40A0, D_L14_002D40F0[2], D_L14_002D4100[2], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        3.0f, 0.9f, 0, 0xC8F5462D
    }
};
Config18A D_L14_003D5A28[3] = {
    {
        D_L14_002D4090, 3.0f, 3.5f, (unsigned int)D_L14_002D4110[0], &D_L14_002D4120[0],
        &D_L14_002D41B0[0]
    },
    {
        D_L14_002D4090, 3.0f, 3.5f, (unsigned int)D_L14_002D4110[1], &D_L14_002D4120[1],
        &D_L14_002D41B0[1]
    },
    {
        D_L14_002D4090, 4.0f, 5.5f, (unsigned int)D_L14_002D4110[2], &D_L14_002D4120[2],
        &D_L14_002D41B0[2]
    }
};
Config14A D_L14_003D5A70[3] = {
    {
        D_L14_002D4090, 5.0f, (unsigned int)D_L14_002D4110[0], &D_L14_002D4120[0],
        &D_L14_002D41B0[0]
    },
    {
        D_L14_002D4090, 5.0f, (unsigned int)D_L14_002D4110[1], &D_L14_002D4120[1],
        &D_L14_002D41B0[1]
    },
    {
        D_L14_002D4090, 5.0f, (unsigned int)D_L14_002D4110[2], &D_L14_002D4120[2],
        &D_L14_002D41B0[2]
    }
};
Config20 D_L14_003D5AB0[3] = {
    {
        D_L14_002D4090, D_L14_002D4090, D_L14_002D4080, D_L14_002D4110[0], 3.0f, &D_L14_002D4120[0],
        &D_L14_002D41B0[0]
    },
    {
        D_L14_002D4090, D_L14_002D4090, D_L14_002D4080, D_L14_002D4110[1], 3.0f, &D_L14_002D4120[1],
        &D_L14_002D41B0[1]
    },
    {
        D_L14_002D4090, D_L14_002D4090, D_L14_002D4080, D_L14_002D4110[2], 3.0f, &D_L14_002D4120[2],
        &D_L14_002D41B0[2]
    }
};
Config1C D_L14_003D5B10 = {
    D_L14_002D4430, D_L14_002D4430, D_L14_002D4420, 0.4f, cosf(0.2617994f), D_L14_002D4460,
    D_L14_002D4490
};
Handle D_L14_003D5B30[1];
DirectionEntry D_L14_003D5B38[2] = {
    {
        3, (D_L14_002D46B8[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L14_002D46B8[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.75f), 0.125f
    }
};
Handle D_L14_003D5B50[3][12][6];
Config14 D_L14_003D6210[2] = {
    {
        D_L14_002D4758, 1.5f, D_L14_002D4788[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L14_002D4758, 3.0f, D_L14_002D4788[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L14_003D6238[2] = {
    {
        D_L14_002D4768, 1.5f, D_L14_002D4788[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L14_002D4768, 3.0f, D_L14_002D4788[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L14_003D6260 = {
    D_L14_002D4778, 0, D_L14_002D4788[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L14_003D6278[2] = {
    {
        &D_L14_003D5B38[0], &D_L14_003D5B38[0], D_L14_002D4728, 0.5f, 3.0f, &D_L14_002D46B8[0],
        &D_L14_002D4718[0], cosf(0.17453294f)
    },
    {
        &D_L14_003D5B38[1], &D_L14_003D5B38[0], D_L14_002D4728, 0.5f, 3.0f, &D_L14_002D46B8[1],
        &D_L14_002D4718[1], cosf(0.17453294f)
    }
};
Config18 D_L14_003D62B8[2] = {
    {
        D_L14_002D4738, 0, 0, 0, 1, 0, &D_L14_003D5B38[0], cosf(0.15707964f), &D_L14_002D46B8[0]
    },
    {
        D_L14_002D4738, 0, 0, 0, 1, 0, &D_L14_003D5B38[0], cosf(0.15707964f), &D_L14_002D46B8[1]
    }
};
Config18 D_L14_003D62E8[2] = {
    {
        D_L14_002D4748, 0, 0, 0, 1, 0, &D_L14_003D5B38[0], cosf(0.15707964f), &D_L14_002D46B8[0]
    },
    {
        D_L14_002D4748, 0, 0, 0, 1, 0, &D_L14_003D5B38[0], cosf(0.15707964f), &D_L14_002D46B8[1]
    }
};
Config18A D_L14_003D6318[2] = {
    {
        &D_L14_003D5B38[0], 3.0f, 3.5f, (unsigned int)D_L14_002D4788[0], &D_L14_002D46B8[0],
        &D_L14_002D4718[0]
    },
    {
        &D_L14_003D5B38[1], 3.0f, 3.5f, (unsigned int)D_L14_002D4788[1], &D_L14_002D46B8[1],
        &D_L14_002D4718[1]
    }
};
Config14A D_L14_003D6348[2] = {
    {
        &D_L14_003D5B38[0], 5.0f, (unsigned int)D_L14_002D4788[0], &D_L14_002D46B8[0], &D_L14_002D4718[0]
    },
    {
        &D_L14_003D5B38[1], 5.0f, (unsigned int)D_L14_002D4788[1], &D_L14_002D46B8[1], &D_L14_002D4718[1]
    }
};
Handle D_L14_003D6370[3];
unsigned int g_aLizardThugShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_aLizardThugShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L14_003D6390[1];
Handle D_L14_003D6398[3][12][6];
Handle D_L14_003D6A58[1];
DirectionEntry D_L14_003D6A60[2] = {
    {
        17, (D_L14_002D4B88[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L14_002D4B88[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L14_003D6A78[2] = {
    {
        17, (D_L14_002D4C48[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L14_002D4C48[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L14_003D6A90[2] = {
    {
        19, (D_L14_002D4BE8[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        19, ((D_L14_002D4BE8[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
Config58 D_L14_003D6AA8 = {
    D_L14_002D4F38, 0.2f, 3.0f, 0.25f, 0.1f, 0xFFFFFFFF, 0x00FFFFFF, 0x00111111, 1.0f, 0.1f,
    0xA552C8CB, 0x38A6ED64
};
Config10 D_L14_003D6B00[2] = {
    {
        0, D_L14_002D4EC0[11], 0.5f, 0.5f
    },
    {
        0, D_L14_002D4EC0[26], 0.5f, 0.5f
    }
};
Config10 D_L14_003D6B20[2] = {
    {
        0, D_L14_002D4F60[13], 0.5f, 0.5f
    },
    {
        0, D_L14_002D4F60[29], 0.5f, 0.5f
    }
};
Config10 D_L14_003D6B40 = {
    D_L14_002D5078, 8.0f, 0.5f, 0.5f
};
Config10 D_L14_003D6B50 = {
    D_L14_002D50F0, 15.0f, 0.5f, 0.5f
};
Config3CA D_L14_003D6B60[2] = {
    {
        &D_L14_003D6A60[1], D_L14_002D4D88, D_L14_002D4DB8, D_L14_002D4DC8, D_L14_002D4DD8, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L14_002D4DE8[0], 0.99f, &D_L14_002D4B88[0],
        &D_L14_002D4D08[0]
    },
    {
        &D_L14_003D6A60[1], D_L14_002D4D88, D_L14_002D4DB8, D_L14_002D4DC8, D_L14_002D4DD8, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L14_002D4DE8[1], 0.99f, &D_L14_002D4B88[1],
        &D_L14_002D4D08[1]
    }
};
Config14 D_L14_003D6BD8 = {
    D_L14_002D4D48, 0, D_L14_002D4DE8[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config14 D_L14_003D6BF0[2] = {
    {
        D_L14_002D4D78, 3.0f, D_L14_002D4DE8[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L14_002D4D78, 5.0f, D_L14_002D4DE8[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L14_003D6C18[2] = {
    {
        D_L14_002D4D68, 1.5f, D_L14_002D4DE8[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L14_002D4D68, 3.0f, D_L14_002D4DE8[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L14_003D6C40 = {
    D_L14_002D4D58, 1.5f, D_L14_002D4DE8[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Handle D_L14_003D6C58[1];
Handle D_L14_003D6C60[3][12][6];
Handle D_L14_003D7320[2];
DirectionEntry D_L14_003D7330[2] = {
    {
        3, (D_L14_002D52A0[0].unk_00[6] / (10.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L14_002D52A0[1].unk_00[6] / (10.0f * (1.0f / 25.0f))) / 1.6f), 0.125f
    }
};
AngleConst D_L14_003D7348 = {
    cosf(0.7853982f)
};
Config18 D_L14_003D7350[2] = {
    {
        D_L14_002D5320, 0, 0, 0, 1, 0, &D_L14_003D7330[0], cosf(0.15707964f), &D_L14_002D52A0[0]
    },
    {
        D_L14_002D5320, 0, 0, 0, 1, 0, &D_L14_003D7330[0], cosf(0.15707964f), &D_L14_002D52A0[1]
    }
};
Config18 D_L14_003D7380[2] = {
    {
        D_L14_002D5330, 0, 0, 0, 1, 0, &D_L14_003D7330[0], cosf(0.15707964f), &D_L14_002D52A0[0]
    },
    {
        D_L14_002D5330, 0, 0, 0, 1, 0, &D_L14_003D7330[0], cosf(0.15707964f), &D_L14_002D52A0[1]
    }
};
Config20 D_L14_003D73B0[2] = {
    {
        &D_L14_003D7330[0], &D_L14_003D7330[0], D_L14_002D5310, D_L14_002D5360[0], 3.0f,
        &D_L14_002D52A0[0], &D_L14_002D5300[0]
    },
    {
        &D_L14_003D7330[1], &D_L14_003D7330[0], D_L14_002D5310, D_L14_002D5360[1], 3.0f,
        &D_L14_002D52A0[1], &D_L14_002D5300[1]
    }
};
Config18A D_L14_003D73F0[2] = {
    {
        &D_L14_003D7330[0], 3.0f, 3.5f, (unsigned int)D_L14_002D5360[0], &D_L14_002D52A0[0],
        &D_L14_002D5300[0]
    },
    {
        &D_L14_003D7330[1], 3.0f, 3.5f, (unsigned int)D_L14_002D5360[1], &D_L14_002D52A0[1],
        &D_L14_002D5300[1]
    }
};
Config14A D_L14_003D7420[2] = {
    {
        &D_L14_003D7330[0], 8.0f, (unsigned int)D_L14_002D5360[0], &D_L14_002D52A0[0],
        &D_L14_002D5300[0]
    },
    {
        &D_L14_003D7330[1], 10.0f, (unsigned int)D_L14_002D5360[1], &D_L14_002D52A0[1],
        &D_L14_002D5300[1]
    }
};
Config14 D_L14_003D7448[2] = {
    {
        D_L14_002D5340, 1.5f, D_L14_002D5360[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L14_002D5340, 3.0f, D_L14_002D5360[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L14_003D7470 = {
    D_L14_002D5350, 0, D_L14_002D5360[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData
};
Handle D_L14_003D7488[3];
Handle D_L14_003D74A0[3][12][6];
Handle D_L14_003D7B60[4];
DirectionEntry D_L14_003D7B80[2] = {
    {
        3, (D_L14_002D57B0[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.12f
    },
    {
        3, ((D_L14_002D57B0[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.12f
    }
};
DirectionEntry D_L14_003D7B98[2] = {
    {
        8, (D_L14_002D5810[6] / (4.0f * (1.0f / 25.0f))), 0.12f
    },
    {
        8, ((D_L14_002D5810[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.12f
    }
};
Config50 g_aSpiderBot_SuperLaser_hitDustEmitter = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, cosf(0.43633232f), 0, 0, D_L14_002D58F8
};
Config50 g_aSpiderBot_SuperLaser_muzzelDustEmitter = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, cosf(0.43633232f), 0, 0, D_L14_002D5930
};
Config14 D_L14_003D7C50[2] = {
    {
        D_L14_002D58C0, 1.5f, D_L14_002D58F0[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L14_002D58C0, 3.0f, D_L14_002D58F0[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L14_003D7C78[2] = {
    {
        D_L14_002D58D0, 1.5f, D_L14_002D58F0[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L14_002D58D0, 3.0f, D_L14_002D58F0[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L14_003D7CA0 = {
    D_L14_002D58E0, 0, D_L14_002D58F0[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L14_003D7CB8[2] = {
    {
        &D_L14_003D7B80[0], &D_L14_003D7B80[0], D_L14_002D5890, D_L14_002D58F0[0], 3.0f,
        &D_L14_002D57B0[0], &D_L14_002D5870[0]
    },
    {
        &D_L14_003D7B80[1], &D_L14_003D7B80[1], D_L14_002D5890, D_L14_002D58F0[1], 3.0f,
        &D_L14_002D57B0[1], &D_L14_002D5870[1]
    }
};
Config18 D_L14_003D7CF8[2] = {
    {
        D_L14_002D58A0, 0, 0, 0, 1, 0, &D_L14_003D7B80[0], cosf(0.15707964f), &D_L14_002D57B0[0]
    },
    {
        D_L14_002D58A0, 0, 0, 0, 1, 0, &D_L14_003D7B80[0], cosf(0.15707964f), &D_L14_002D57B0[1]
    }
};
Config18 D_L14_003D7D28[2] = {
    {
        D_L14_002D58B0, 0, 0, 0, 1, 0, &D_L14_003D7B80[0], cosf(0.15707964f), &D_L14_002D57B0[0]
    },
    {
        D_L14_002D58B0, 0, 0, 0, 1, 0, &D_L14_003D7B80[0], cosf(0.15707964f), &D_L14_002D57B0[1]
    }
};
Config18A D_L14_003D7D58[2] = {
    {
        &D_L14_003D7B80[0], 3.0f, 3.5f, (unsigned int)D_L14_002D58F0[0], &D_L14_002D57B0[0],
        &D_L14_002D5870[0]
    },
    {
        &D_L14_003D7B80[1], 3.0f, 3.5f, (unsigned int)D_L14_002D58F0[1], &D_L14_002D57B0[1],
        &D_L14_002D5870[1]
    }
};
Config14A D_L14_003D7D88[2] = {
    {
        &D_L14_003D7B80[0], 5.0f, (unsigned int)D_L14_002D58F0[0], &D_L14_002D57B0[0], &D_L14_002D5870[0]
    },
    {
        &D_L14_003D7B80[1], 5.0f, (unsigned int)D_L14_002D58F0[1], &D_L14_002D57B0[1], &D_L14_002D5870[1]
    }
};
unsigned int g_ASBShotSmoke_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 4, 10, 0);
unsigned int g_ASBShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_ASBShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L14_003D7DC0[1];
Handle D_L14_003D7DC8[3][12][6];
Handle D_L14_003D8488[1];
DirectionEntry D_L14_003D8490[2] = {
    {
        3, (D_L14_002D5DC0[0].unk_00[6] / (2.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L14_002D5DC0[1].unk_00[6] / (2.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
DirectionEntry D_L14_003D84A8[2] = {
    {
        5, (D_L14_002D5E20[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        5, ((D_L14_002D5E20[18] / (4.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
const DirectionEntry D_L14_003D84C0 = {
    5, (D_L14_002D5E80[6] / (4.0f * (1.0f / 25.0f))), 0.125f
};
Config14 D_L14_003D84D0[2] = {
    {
        D_L14_002D5EF8, 1.5f, D_L14_002D5F18[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L14_002D5EF8, 3.0f, D_L14_002D5F18[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L14_003D84F8 = {
    D_L14_002D5F08, 0, D_L14_002D5F18[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L14_003D8510[2] = {
    {
        D_L14_002D5ED8, 0, 0, 0, 1, 0, &D_L14_003D8490[0], cosf(0.15707964f), &D_L14_002D5DC0[0]
    },
    {
        D_L14_002D5ED8, 0, 0, 0, 1, 0, &D_L14_003D8490[0], cosf(0.15707964f), &D_L14_002D5DC0[1]
    }
};
Config1C D_L14_003D8540[2] = {
    {
        &D_L14_003D8490[0], &D_L14_003D8490[0], D_L14_002D5EC8, D_L14_002D5F18[0], cosf(0.2617994f),
        &D_L14_002D5DC0[0], &D_L14_002D5EB0[0]
    },
    {
        &D_L14_003D8490[1], &D_L14_003D8490[0], D_L14_002D5EC8, D_L14_002D5F18[1], cosf(0.2617994f),
        &D_L14_002D5DC0[1], &D_L14_002D5EB0[1]
    }
};
Handle D_L14_003D8578;
Handle D_L14_003D8580;
Handle D_L14_003D8588;
Handle D_L14_003D8590;
Handle g_beemine_soundHandles[12];
Config28 D_L14_003D85F8 = {
    D_L14_002D6428, 1.25f, 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 0.8f, 0.7f, 0.99215674f,
    -0.125f, 1
};
Handle D_L14_003D8620;
Handle D_L14_003D8628[1];
unsigned int g_BlasterShot_bullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShot_bullet_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_bullet_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 0, 0, 1, 7, 0);
unsigned int g_BlasterShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
AngleConst D_L14_003D8644 = {
    sinf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L14_003D8648 = {
    cosf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L14_003D864C = {
    sinf(0.9f * (1.0f / 25.0f))
};
AngleConst D_L14_003D8650 = {
    cosf(0.9f * (1.0f / 25.0f))
};
unsigned int D_L14_003D8654 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int D_L14_003D8658 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
unsigned int D_L14_003D865C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
AngleConst D_L14_003D8660 = {
    sinf(3.0f * (1.0f / 25.0f))
};
AngleConst D_L14_003D8664 = {
    cosf(3.0f * (1.0f / 25.0f))
};
BoltActorGrid g_boltActor;
Handle D_L14_003DA168[1];
Handle D_L14_003DA170[1];
Config48 D_L14_003DA178[8] = {
    {
        D_L14_002D69A8[0], D_L14_002D69A8[1], D_L14_002D69A8[2]
    },
    {
        D_L14_002D69F0[0], D_L14_002D69F0[1], D_L14_002D69F0[2]
    },
    {
        D_L14_002D6A38[0], D_L14_002D6A38[1], D_L14_002D6A38[2]
    },
    {
        D_L14_002D6A80[0], D_L14_002D6A80[1], D_L14_002D6A80[2]
    },
    {
        D_L14_002D6AC8[0], D_L14_002D6AC8[1], D_L14_002D6AC8[2]
    },
    {
        D_L14_002D6B10[0], D_L14_002D6B10[1], D_L14_002D6B10[2]
    },
    {
        D_L14_002D6B58[0], D_L14_002D6B58[1], D_L14_002D6B58[2]
    },
    {
        D_L14_002D6BA0[0], D_L14_002D6BA0[1], D_L14_002D6BA0[2]
    }
};
Handle D_L14_003DA3B8;
Handle D_L14_003DA3C0;
OrientedState g_cutcam_endblend_context;
unsigned int D_L14_003DA434 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L14_002D3D78);
unsigned int g_explosiveBee_glowMat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 2);
unsigned int g_explosiveBee_glowMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int g_explosiveBee_wingMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 0, 1, 1, 0, 0, 6, 0);
unsigned int D_L14_003DA448[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L14_003DA468[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0)
};
Handle D_L14_003DA488[12];
unsigned int g_mSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L14_003DA4F0[1];
unsigned int g_mlSphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
unsigned int g_mlSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L14_003DA500;
Handle D_L14_003DA508;
Handle D_L14_003DA510;
Handle D_L14_003DA518[1];
Handle D_L14_003DA520[8];
Handle D_L14_003DA560;
int g_Shot_Material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 0, 0);
float D_L14_003DA56C = (D_L14_00295E58[1] * 0.2f);
Handle D_L14_003DA570[2];
Handle D_L14_003DA580[4];
Config54 D_L14_003DA5A0 = {
    g_porkBombGun_bombGrav, 0.6f, 0.5f, 0.65f, 0.5f, 0.9f, 0.01f * (1.0f / 25.0f), 0.95f, 0.85f,
    0.15f * 25.0f, 2, 3.0f / 30.0f * 25.0f, 0, 0.017f * 25.0f, 5.0f, 100.0f, 2152
};
Handle D_L14_003DA5F8;
unsigned int g_powAmmoGlow1Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_powAmmoGlow2Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 10, 0);
Config48A D_L14_003DA608 = {
    0.97f, 0, 0, 0, D_L14_002D7E38, D_L14_002D7E38, 0.6f, 1.0f, 0, 6.2831855f, -0.02f, 0.02f,
    2.0f * 25.0f, 3.0f * 25.0f, 0x60FFFFFF, 0x80FFFFFF, 1, 1
};
Handle D_L14_003DA650[12][6];
Handle D_L14_003DA890[2];
Handle D_L14_003DA8A0;
Handle D_L14_003DA8A8;
Handle D_L14_003DA8B0;
FlareConfig D_L14_003DA8B8 = {
    11,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
    1.2f, 0, 0.7853982f * (1.0f / 25.0f), 1.0471976f * (1.0f / 25.0f), 0.1f, 0.2f,
    7.853981f * (1.0f / 25.0f), 1.0f, 1.0f, 31.415926f * (1.0f / 25.0f), 0.2f, 0.4f, 0.6f, 0,
    0x00400000, 64, 0x00400040, 0xFFFFFF80, 0, 0, 0, 0, -20.943952f * (1.0f / 25.0f), 1.0f, 1.0f,
    6.2831855f * (1.0f / 25.0f), 0.05f, 0.1f, 0.7f, 0x00400000, 0x00800000, 0x00400040, 0x00800040,
    0xFFFFFFFF
};
LightningTreeConfig D_L14_003DA958 = {
    32, 56, Block40(), -0.6108653f, 0.6108653f, 0.3f, 0.5f, 1, 2, 3, 3, 0.1f, 0.01f, 0.01f, 0xFFFF9999
};
Handle D_L14_003DA9D0;
Handle D_L14_003DA9D8[1];
Handle D_L14_003DA9E0[1];
unsigned int g_shockRocketShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 4, 0, 0, 1, 1, 1, 1, 7, 0);
unsigned int g_shockRocketShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 3, 7, 0);
Handle D_L14_003DA9F0[1];
LightningTreeConfig D_L14_003DA9F8 = {
    4, 4, Block40(), -0.34906587f, 0.34906587f, 0.25f, 0.75f, 3, 3, 4, 4, 0.2f, 0.2f, 0.2f, 0xFFFF9999
};
WhipEmitterConfig g_fireWhipEmitDefault = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5, 7
};
unsigned int g_spitfireWhipInner = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle D_L14_003DAAD8;
Handle D_L14_003DAAE0;
Handle D_L14_003DAAE8;
AngleConst D_L14_003DAAF0 = {
    cosf(0.6108653f)
};
unsigned int g_walloper_sphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 1, 0, 1, 1, 2, 0);
unsigned int g_walloper_sphereCardMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 0, 0, 1, 1, 6, 0);
Handle D_L14_003DAB00;
Handle D_L14_003DAB08[2];
WhipEmitterConfig g_Wrench_spitFireConfig = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5
};
Handle D_L14_003DAB80[2];
Handle D_L14_003DAB90[4];
unsigned int D_L14_003DABB0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L14_003DABB4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L14_003DABB8 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L14_002D3D90);
AcidFoodSplashType_ AcidFoodSplashType;
LightningTreeConfig g_ccLTConfig2 = {
    4, 8, Block40(), D_L14_002D3D9C, 0, 1.5f, 2.0f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
};
ContagiousChargeType_ ContagiousChargeType;
DeathSparkles D_L14_003DAC48[31];
DeathSparklesType_ DeathSparklesType;
ElectricEffect g_electric_for_init;
GooSplash D_L14_003DAFC0[30];
GooSplashType_ GooSplashType;
LightningTreeType_ LightningTreeType;
MobyBoneGlowType_ MobyBoneGlowType;
MobyColorAndFlashEffect D_L14_003DBB90;
MobyFlameType_ MobyFlameType;
MobyPoisonType_ MobyPoisonType;
MobyShockedType_ MobyShockedType;
Teleport D_L14_003DBBB0;
TeleportType_ TeleportType;
TimeWarp D_L14_003DBBE0[30];
TimeWarpType_ TimeWarpType;
WalloperBurnType_ WalloperBurnType;
unsigned int g_BlasterShared_muzzle_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShared_muzzle_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShared_muzzle_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int D_L14_003DBFC0[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L14_003DBFE0[8] = {
    0,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
Handle D_L14_003DC000[2];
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
EffectMaterialSet D_L14_003DC1F0[13] = {
    {
        D_L14_00297B30, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L14_00297C88, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L14_00297DE0, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L14_00297F38, -1, 0, -1, 0, -1, 0, 237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L14_00298090, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L14_00297F38, -1, 0, -1, 0, -1, 0, 238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L14_00297C88, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L14_002981E8, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L14_00298340, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L14_00298498, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L14_002985F0, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L14_00298748, 75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 3, 6, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        17,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L14_002988A0, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        88,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(12, 0, 0, 1, 1, 1, 0, 7, 10, 2)
    }
};
