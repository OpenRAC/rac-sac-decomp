/* func_L03_185C48 -- 28360 bytes.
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
 * holds most of the same types and values; the matrix type comes from
 * src/levels/16_lab/func_L16_165C28.cc. The names of the static tables are ours;
 * the compiler orders some address loads by name.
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
extern "C" float expf(float x);
extern "C" const float D_L03_002D8ED8[];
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

union Vec3f {
    struct {
        float x;
        float y;
        float z;
    } p;
    float v[3];
};

struct Config24A {
    Vec3f unk_00;
    int unk_0C;
    float unk_10;
    int unk_14;
    float unk_18;
    int unk_1C;
    float unk_20;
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

extern "C" const char D_L03_00297BE0[];
extern "C" const char D_L03_00297D38[];
extern "C" const char D_L03_00297E90[];
extern "C" const char D_L03_00297FE8[];
extern "C" const char D_L03_00298140[];
extern "C" const char D_L03_00298298[];
extern "C" const char D_L03_002983F0[];
extern "C" const char D_L03_00298548[];
extern "C" const char D_L03_002986A0[];
extern "C" const char D_L03_002987F8[];
extern "C" const char D_L03_00298950[];
extern "C" const char D_L03_002D3F60[];
extern "C" const char D_L03_002D3F78[];
extern "C" const float D_L03_002D3F84;
extern "C" const char D_L03_002D41C8[];
extern "C" const char D_L03_002D41D8[];
extern "C" const char D_L03_002D41E8[];
extern "C" const char D_L03_002D41F8[];
extern "C" const char D_L03_002D4208[];
extern "C" const char D_L03_002D4218[];
extern "C" const char D_L03_002D4228[];
extern "C" const float D_L03_002D4238[];
extern "C" const float D_L03_002D4248[];
extern "C" const float D_L03_002D4258[];
extern "C" const Block30 D_L03_002D4268[];
extern "C" const Block08 D_L03_002D42F8[];
extern "C" const char D_L03_002D4568[];
extern "C" const char D_L03_002D4578[];
extern "C" const char D_L03_002D45A8[];
extern "C" const char D_L03_002D45D8[];
extern "C" const Values30 D_L03_002D4908[];
extern "C" const Block08 D_L03_002D4968[];
extern "C" const char D_L03_002D4978[];
extern "C" const char D_L03_002D4988[];
extern "C" const char D_L03_002D4998[];
extern "C" const char D_L03_002D49A8[];
extern "C" const char D_L03_002D49B8[];
extern "C" const char D_L03_002D49C8[];
extern "C" const float D_L03_002D49D8[];
extern "C" const Values30 D_L03_002D4DD8[];
extern "C" const float D_L03_002D4E38[];
extern "C" const float D_L03_002D4E98[];
extern "C" const Block08 D_L03_002D4F58[];
extern "C" const char D_L03_002D4F98[];
extern "C" const char D_L03_002D4FA8[];
extern "C" const char D_L03_002D4FB8[];
extern "C" const char D_L03_002D4FC8[];
extern "C" const char D_L03_002D4FD8[];
extern "C" const char D_L03_002D5008[];
extern "C" const char D_L03_002D5018[];
extern "C" const char D_L03_002D5028[];
extern "C" const float D_L03_002D5038[];
extern "C" const float D_L03_002D5110[];
extern "C" const Block28 D_L03_002D5188;
extern "C" const float D_L03_002D51B0[];
extern "C" const float D_L03_002D52C8;
extern "C" const float D_L03_002D5340;
extern "C" const Values30 D_L03_002D54F0[];
extern "C" const Block08 D_L03_002D5550[];
extern "C" const char D_L03_002D5560[];
extern "C" const char D_L03_002D5570[];
extern "C" const char D_L03_002D5580[];
extern "C" const char D_L03_002D5590[];
extern "C" const char D_L03_002D55A0[];
extern "C" const float D_L03_002D55B0[];
extern "C" const Values30 D_L03_002D5A00[];
extern "C" const float D_L03_002D5A60[];
extern "C" const Block08 D_L03_002D5AC0[];
extern "C" const char D_L03_002D5AE0[];
extern "C" const char D_L03_002D5AF0[];
extern "C" const char D_L03_002D5B00[];
extern "C" const char D_L03_002D5B10[];
extern "C" const char D_L03_002D5B20[];
extern "C" const char D_L03_002D5B30[];
extern "C" const float D_L03_002D5B40[];
extern "C" const char D_L03_002D5B48[];
extern "C" const char D_L03_002D5B80[];
extern "C" const Values30 D_L03_002D6010[];
extern "C" const float D_L03_002D6070[];
extern "C" const float D_L03_002D60D0[];
extern "C" const Block08 D_L03_002D6100[];
extern "C" const char D_L03_002D6118[];
extern "C" const char D_L03_002D6128[];
extern "C" const char D_L03_002D6148[];
extern "C" const char D_L03_002D6158[];
extern "C" const float D_L03_002D6168[];
extern "C" const Vec3 D_L03_002D65A8;
extern "C" Block18 D_L03_002D6B10[];
extern "C" Block18 D_L03_002D6B58[];
extern "C" Block18 D_L03_002D6BA0[];
extern "C" Block18 D_L03_002D6BE8[];
extern "C" Block18 D_L03_002D6C30[];
extern "C" Block18 D_L03_002D6C78[];
extern "C" Block18 D_L03_002D6CC0[];
extern "C" Block18 D_L03_002D6D08[];
extern "C" const float D_L03_002D7F00;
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
static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("func_L03_185C48");

Vec4 D_L03_003D5AC0(0.0f, 0.0f, 0.0f, 1.0f);
AngleConst D_L03_003D5AD0 = {
    expf(-2.25f * (1.0f / 25.0f))
};
Handle cellblockSounds_L03_3D5AD8[3];
Handle cellBridgeSound_L03_3D5AF0;
Handle cellDoorSound_L03_3D5AF8;
Handle fanSounds_L03_3D5B00[4];
Handle screwlevatorSound_L03_3D5B20;
Config14 D_L03_003D5B28[3] = {
    {
        D_L03_002D41F8, 1.0f, D_L03_002D4258[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L03_002D41F8, 1.25f, D_L03_002D4258[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L03_002D41F8, 3.0f, D_L03_002D4258[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    }
};
Config14 D_L03_003D5B68[3] = {
    {
        D_L03_002D4208, 1.0f, D_L03_002D4258[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L03_002D4208, 1.25f, D_L03_002D4258[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L03_002D4208, 3.0f, D_L03_002D4258[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    }
};
Config14 D_L03_003D5BA8 = {
    D_L03_002D4208, 0, D_L03_002D4258[1],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L03_003D5BC0 = {
    D_L03_002D4228, 0, 0, 0, 1, 0, D_L03_002D41C8, cosf(0.15707964f), &D_L03_002D4268[1]
};
Config18 D_L03_003D5BD8 = {
    g_AnimData_None, 0, 0, 0, 1, 0, D_L03_002D4218, cosf(0.15707964f), &D_L03_002D4268[1]
};
Config3C D_L03_003D5BF0[3] = {
    {
        D_L03_002D41E8, D_L03_002D4238[0], D_L03_002D4248[0], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L03_002D41E8, D_L03_002D4238[1], D_L03_002D4248[1], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L03_002D41E8, D_L03_002D4238[2], D_L03_002D4248[2], 0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        3.0f, 0.9f, 0, 0xC8F5462D
    }
};
Config18A D_L03_003D5CA8[3] = {
    {
        D_L03_002D41D8, 3.0f, 3.5f, (unsigned int)D_L03_002D4258[0], &D_L03_002D4268[0],
        &D_L03_002D42F8[0]
    },
    {
        D_L03_002D41D8, 3.0f, 3.5f, (unsigned int)D_L03_002D4258[1], &D_L03_002D4268[1],
        &D_L03_002D42F8[1]
    },
    {
        D_L03_002D41D8, 4.0f, 5.5f, (unsigned int)D_L03_002D4258[2], &D_L03_002D4268[2],
        &D_L03_002D42F8[2]
    }
};
Config14A D_L03_003D5CF0[3] = {
    {
        D_L03_002D41D8, 5.0f, (unsigned int)D_L03_002D4258[0], &D_L03_002D4268[0],
        &D_L03_002D42F8[0]
    },
    {
        D_L03_002D41D8, 5.0f, (unsigned int)D_L03_002D4258[1], &D_L03_002D4268[1],
        &D_L03_002D42F8[1]
    },
    {
        D_L03_002D41D8, 5.0f, (unsigned int)D_L03_002D4258[2], &D_L03_002D4268[2],
        &D_L03_002D42F8[2]
    }
};
Config20 D_L03_003D5D30[3] = {
    {
        D_L03_002D41D8, D_L03_002D41D8, D_L03_002D41C8, D_L03_002D4258[0], 3.0f, &D_L03_002D4268[0],
        &D_L03_002D42F8[0]
    },
    {
        D_L03_002D41D8, D_L03_002D41D8, D_L03_002D41C8, D_L03_002D4258[1], 3.0f, &D_L03_002D4268[1],
        &D_L03_002D42F8[1]
    },
    {
        D_L03_002D41D8, D_L03_002D41D8, D_L03_002D41C8, D_L03_002D4258[2], 3.0f, &D_L03_002D4268[2],
        &D_L03_002D42F8[2]
    }
};
Config1C D_L03_003D5D90 = {
    D_L03_002D4578, D_L03_002D4578, D_L03_002D4568, 0.4f, cosf(0.2617994f), D_L03_002D45A8,
    D_L03_002D45D8
};
Handle D_L03_003D5DB0[2];
Handle D_L03_003D5DC0[1];
DirectionEntry D_L03_003D5DC8[2] = {
    {
        3, (D_L03_002D4908[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L03_002D4908[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.75f), 0.125f
    }
};
Handle D_L03_003D5DE0[3][12][6];
Config14 D_L03_003D64A0[2] = {
    {
        D_L03_002D49A8, 1.5f, D_L03_002D49D8[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L03_002D49A8, 3.0f, D_L03_002D49D8[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L03_003D64C8[2] = {
    {
        D_L03_002D49B8, 1.5f, D_L03_002D49D8[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L03_002D49B8, 3.0f, D_L03_002D49D8[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L03_003D64F0 = {
    D_L03_002D49C8, 0, D_L03_002D49D8[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L03_003D6508[2] = {
    {
        &D_L03_003D5DC8[0], &D_L03_003D5DC8[0], D_L03_002D4978, 0.5f, 3.0f, &D_L03_002D4908[0],
        &D_L03_002D4968[0], cosf(0.17453294f)
    },
    {
        &D_L03_003D5DC8[1], &D_L03_003D5DC8[0], D_L03_002D4978, 0.5f, 3.0f, &D_L03_002D4908[1],
        &D_L03_002D4968[1], cosf(0.17453294f)
    }
};
Config18 D_L03_003D6548[2] = {
    {
        D_L03_002D4988, 0, 0, 0, 1, 0, &D_L03_003D5DC8[0], cosf(0.15707964f), &D_L03_002D4908[0]
    },
    {
        D_L03_002D4988, 0, 0, 0, 1, 0, &D_L03_003D5DC8[0], cosf(0.15707964f), &D_L03_002D4908[1]
    }
};
Config18 D_L03_003D6578[2] = {
    {
        D_L03_002D4998, 0, 0, 0, 1, 0, &D_L03_003D5DC8[0], cosf(0.15707964f), &D_L03_002D4908[0]
    },
    {
        D_L03_002D4998, 0, 0, 0, 1, 0, &D_L03_003D5DC8[0], cosf(0.15707964f), &D_L03_002D4908[1]
    }
};
Config18A D_L03_003D65A8[2] = {
    {
        &D_L03_003D5DC8[0], 3.0f, 3.5f, (unsigned int)D_L03_002D49D8[0], &D_L03_002D4908[0],
        &D_L03_002D4968[0]
    },
    {
        &D_L03_003D5DC8[1], 3.0f, 3.5f, (unsigned int)D_L03_002D49D8[1], &D_L03_002D4908[1],
        &D_L03_002D4968[1]
    }
};
Config14A D_L03_003D65D8[2] = {
    {
        &D_L03_003D5DC8[0], 5.0f, (unsigned int)D_L03_002D49D8[0], &D_L03_002D4908[0], &D_L03_002D4968[0]
    },
    {
        &D_L03_003D5DC8[1], 5.0f, (unsigned int)D_L03_002D49D8[1], &D_L03_002D4908[1], &D_L03_002D4968[1]
    }
};
Handle D_L03_003D6600[3];
unsigned int g_aLizardThugShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_aLizardThugShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L03_003D6620[1];
Handle D_L03_003D6628[3][12][6];
Handle D_L03_003D6CE8[1];
DirectionEntry D_L03_003D6CF0[2] = {
    {
        17, (D_L03_002D4DD8[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L03_002D4DD8[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L03_003D6D08[2] = {
    {
        17, (D_L03_002D4E98[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L03_002D4E98[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L03_003D6D20[2] = {
    {
        19, (D_L03_002D4E38[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        19, ((D_L03_002D4E38[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
Config58 D_L03_003D6D38 = {
    D_L03_002D5188, 0.2f, 3.0f, 0.25f, 0.1f, 0xFFFFFFFF, 0x00FFFFFF, 0x00111111, 1.0f, 0.1f,
    0xA552C8CB, 0x38A6ED64
};
Config10 D_L03_003D6D90[2] = {
    {
        0, D_L03_002D5110[11], 0.5f, 0.5f
    },
    {
        0, D_L03_002D5110[26], 0.5f, 0.5f
    }
};
Config10 D_L03_003D6DB0[2] = {
    {
        0, D_L03_002D51B0[13], 0.5f, 0.5f
    },
    {
        0, D_L03_002D51B0[29], 0.5f, 0.5f
    }
};
Config10 D_L03_003D6DD0 = {
    D_L03_002D52C8, 8.0f, 0.5f, 0.5f
};
Config10 D_L03_003D6DE0 = {
    D_L03_002D5340, 15.0f, 0.5f, 0.5f
};
Config3CA D_L03_003D6DF0[2] = {
    {
        &D_L03_003D6CF0[1], D_L03_002D4FD8, D_L03_002D5008, D_L03_002D5018, D_L03_002D5028, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L03_002D5038[0], 0.99f, &D_L03_002D4DD8[0],
        &D_L03_002D4F58[0]
    },
    {
        &D_L03_003D6CF0[1], D_L03_002D4FD8, D_L03_002D5008, D_L03_002D5018, D_L03_002D5028, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L03_002D5038[1], 0.99f, &D_L03_002D4DD8[1],
        &D_L03_002D4F58[1]
    }
};
Config14 D_L03_003D6E68 = {
    D_L03_002D4F98, 0, D_L03_002D5038[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config14 D_L03_003D6E80[2] = {
    {
        D_L03_002D4FC8, 3.0f, D_L03_002D5038[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L03_002D4FC8, 5.0f, D_L03_002D5038[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L03_003D6EA8[2] = {
    {
        D_L03_002D4FB8, 1.5f, D_L03_002D5038[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L03_002D4FB8, 3.0f, D_L03_002D5038[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L03_003D6ED0 = {
    D_L03_002D4FA8, 1.5f, D_L03_002D5038[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Handle D_L03_003D6EE8[1];
Handle D_L03_003D6EF0[3][12][6];
Handle D_L03_003D75B0[2];
DirectionEntry D_L03_003D75C0[2] = {
    {
        3, (D_L03_002D54F0[0].unk_00[6] / (10.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L03_002D54F0[1].unk_00[6] / (10.0f * (1.0f / 25.0f))) / 1.6f), 0.125f
    }
};
AngleConst D_L03_003D75D8 = {
    cosf(0.7853982f)
};
Config18 D_L03_003D75E0[2] = {
    {
        D_L03_002D5570, 0, 0, 0, 1, 0, &D_L03_003D75C0[0], cosf(0.15707964f), &D_L03_002D54F0[0]
    },
    {
        D_L03_002D5570, 0, 0, 0, 1, 0, &D_L03_003D75C0[0], cosf(0.15707964f), &D_L03_002D54F0[1]
    }
};
Config18 D_L03_003D7610[2] = {
    {
        D_L03_002D5580, 0, 0, 0, 1, 0, &D_L03_003D75C0[0], cosf(0.15707964f), &D_L03_002D54F0[0]
    },
    {
        D_L03_002D5580, 0, 0, 0, 1, 0, &D_L03_003D75C0[0], cosf(0.15707964f), &D_L03_002D54F0[1]
    }
};
Config20 D_L03_003D7640[2] = {
    {
        &D_L03_003D75C0[0], &D_L03_003D75C0[0], D_L03_002D5560, D_L03_002D55B0[0], 3.0f,
        &D_L03_002D54F0[0], &D_L03_002D5550[0]
    },
    {
        &D_L03_003D75C0[1], &D_L03_003D75C0[0], D_L03_002D5560, D_L03_002D55B0[1], 3.0f,
        &D_L03_002D54F0[1], &D_L03_002D5550[1]
    }
};
Config18A D_L03_003D7680[2] = {
    {
        &D_L03_003D75C0[0], 3.0f, 3.5f, (unsigned int)D_L03_002D55B0[0], &D_L03_002D54F0[0],
        &D_L03_002D5550[0]
    },
    {
        &D_L03_003D75C0[1], 3.0f, 3.5f, (unsigned int)D_L03_002D55B0[1], &D_L03_002D54F0[1],
        &D_L03_002D5550[1]
    }
};
Config14A D_L03_003D76B0[2] = {
    {
        &D_L03_003D75C0[0], 8.0f, (unsigned int)D_L03_002D55B0[0], &D_L03_002D54F0[0],
        &D_L03_002D5550[0]
    },
    {
        &D_L03_003D75C0[1], 10.0f, (unsigned int)D_L03_002D55B0[1], &D_L03_002D54F0[1],
        &D_L03_002D5550[1]
    }
};
Config14 D_L03_003D76D8[2] = {
    {
        D_L03_002D5590, 1.5f, D_L03_002D55B0[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L03_002D5590, 3.0f, D_L03_002D55B0[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L03_003D7700 = {
    D_L03_002D55A0, 0, D_L03_002D55B0[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData
};
Handle D_L03_003D7718[3];
Handle D_L03_003D7730[3][12][6];
Handle D_L03_003D7DF0[4];
DirectionEntry D_L03_003D7E10[2] = {
    {
        3, (D_L03_002D5A00[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.12f
    },
    {
        3, ((D_L03_002D5A00[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.12f
    }
};
DirectionEntry D_L03_003D7E28[2] = {
    {
        8, (D_L03_002D5A60[6] / (4.0f * (1.0f / 25.0f))), 0.12f
    },
    {
        8, ((D_L03_002D5A60[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.12f
    }
};
Config50 g_aSpiderBot_SuperLaser_hitDustEmitter = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, cosf(0.43633232f), 0, 0, D_L03_002D5B48
};
Config50 g_aSpiderBot_SuperLaser_muzzelDustEmitter = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, cosf(0.43633232f), 0, 0, D_L03_002D5B80
};
Config14 D_L03_003D7EE0[2] = {
    {
        D_L03_002D5B10, 1.5f, D_L03_002D5B40[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L03_002D5B10, 3.0f, D_L03_002D5B40[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L03_003D7F08[2] = {
    {
        D_L03_002D5B20, 1.5f, D_L03_002D5B40[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L03_002D5B20, 3.0f, D_L03_002D5B40[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L03_003D7F30 = {
    D_L03_002D5B30, 0, D_L03_002D5B40[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L03_003D7F48[2] = {
    {
        &D_L03_003D7E10[0], &D_L03_003D7E10[0], D_L03_002D5AE0, D_L03_002D5B40[0], 3.0f,
        &D_L03_002D5A00[0], &D_L03_002D5AC0[0]
    },
    {
        &D_L03_003D7E10[1], &D_L03_003D7E10[1], D_L03_002D5AE0, D_L03_002D5B40[1], 3.0f,
        &D_L03_002D5A00[1], &D_L03_002D5AC0[1]
    }
};
Config18 D_L03_003D7F88[2] = {
    {
        D_L03_002D5AF0, 0, 0, 0, 1, 0, &D_L03_003D7E10[0], cosf(0.15707964f), &D_L03_002D5A00[0]
    },
    {
        D_L03_002D5AF0, 0, 0, 0, 1, 0, &D_L03_003D7E10[0], cosf(0.15707964f), &D_L03_002D5A00[1]
    }
};
Config18 D_L03_003D7FB8[2] = {
    {
        D_L03_002D5B00, 0, 0, 0, 1, 0, &D_L03_003D7E10[0], cosf(0.15707964f), &D_L03_002D5A00[0]
    },
    {
        D_L03_002D5B00, 0, 0, 0, 1, 0, &D_L03_003D7E10[0], cosf(0.15707964f), &D_L03_002D5A00[1]
    }
};
Config18A D_L03_003D7FE8[2] = {
    {
        &D_L03_003D7E10[0], 3.0f, 3.5f, (unsigned int)D_L03_002D5B40[0], &D_L03_002D5A00[0],
        &D_L03_002D5AC0[0]
    },
    {
        &D_L03_003D7E10[1], 3.0f, 3.5f, (unsigned int)D_L03_002D5B40[1], &D_L03_002D5A00[1],
        &D_L03_002D5AC0[1]
    }
};
Config14A D_L03_003D8018[2] = {
    {
        &D_L03_003D7E10[0], 5.0f, (unsigned int)D_L03_002D5B40[0], &D_L03_002D5A00[0], &D_L03_002D5AC0[0]
    },
    {
        &D_L03_003D7E10[1], 5.0f, (unsigned int)D_L03_002D5B40[1], &D_L03_002D5A00[1], &D_L03_002D5AC0[1]
    }
};
unsigned int g_ASBShotSmoke_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 4, 10, 0);
unsigned int g_ASBShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_ASBShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L03_003D8050[1];
Handle D_L03_003D8058[3][12][6];
Handle D_L03_003D8718[1];
DirectionEntry D_L03_003D8720[2] = {
    {
        3, (D_L03_002D6010[0].unk_00[6] / (2.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L03_002D6010[1].unk_00[6] / (2.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
DirectionEntry D_L03_003D8738[2] = {
    {
        5, (D_L03_002D6070[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        5, ((D_L03_002D6070[18] / (4.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
const DirectionEntry D_L03_003D8750 = {
    5, (D_L03_002D60D0[6] / (4.0f * (1.0f / 25.0f))), 0.125f
};
Config14 D_L03_003D8760[2] = {
    {
        D_L03_002D6148, 1.5f, D_L03_002D6168[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L03_002D6148, 3.0f, D_L03_002D6168[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L03_003D8788 = {
    D_L03_002D6158, 0, D_L03_002D6168[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L03_003D87A0[2] = {
    {
        D_L03_002D6128, 0, 0, 0, 1, 0, &D_L03_003D8720[0], cosf(0.15707964f), &D_L03_002D6010[0]
    },
    {
        D_L03_002D6128, 0, 0, 0, 1, 0, &D_L03_003D8720[0], cosf(0.15707964f), &D_L03_002D6010[1]
    }
};
Config1C D_L03_003D87D0[2] = {
    {
        &D_L03_003D8720[0], &D_L03_003D8720[0], D_L03_002D6118, D_L03_002D6168[0], cosf(0.2617994f),
        &D_L03_002D6010[0], &D_L03_002D6100[0]
    },
    {
        &D_L03_003D8720[1], &D_L03_003D8720[0], D_L03_002D6118, D_L03_002D6168[1], cosf(0.2617994f),
        &D_L03_002D6010[1], &D_L03_002D6100[1]
    }
};
Handle g_beemine_soundHandles[12];
Config28 D_L03_003D8868 = {
    D_L03_002D65A8, 1.25f, 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 0.8f, 0.7f, 0.99215674f,
    -0.125f, 1
};
Handle D_L03_003D8890;
Handle D_L03_003D8898[1];
unsigned int g_BlasterShot_bullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShot_bullet_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_bullet_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 0, 0, 1, 7, 0);
unsigned int g_BlasterShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
AngleConst D_L03_003D88B4 = {
    sinf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L03_003D88B8 = {
    cosf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L03_003D88BC = {
    sinf(0.9f * (1.0f / 25.0f))
};
AngleConst D_L03_003D88C0 = {
    cosf(0.9f * (1.0f / 25.0f))
};
unsigned int D_L03_003D88C4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int D_L03_003D88C8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
unsigned int D_L03_003D88CC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
AngleConst D_L03_003D88D0 = {
    sinf(3.0f * (1.0f / 25.0f))
};
AngleConst D_L03_003D88D4 = {
    cosf(3.0f * (1.0f / 25.0f))
};
BoltActorGrid g_boltActor;
Handle D_L03_003DA3D8[1];
Handle D_L03_003DA3E0[1];
Config48 D_L03_003DA3E8[8] = {
    {
        D_L03_002D6B10[0], D_L03_002D6B10[1], D_L03_002D6B10[2]
    },
    {
        D_L03_002D6B58[0], D_L03_002D6B58[1], D_L03_002D6B58[2]
    },
    {
        D_L03_002D6BA0[0], D_L03_002D6BA0[1], D_L03_002D6BA0[2]
    },
    {
        D_L03_002D6BE8[0], D_L03_002D6BE8[1], D_L03_002D6BE8[2]
    },
    {
        D_L03_002D6C30[0], D_L03_002D6C30[1], D_L03_002D6C30[2]
    },
    {
        D_L03_002D6C78[0], D_L03_002D6C78[1], D_L03_002D6C78[2]
    },
    {
        D_L03_002D6CC0[0], D_L03_002D6CC0[1], D_L03_002D6CC0[2]
    },
    {
        D_L03_002D6D08[0], D_L03_002D6D08[1], D_L03_002D6D08[2]
    }
};
Handle D_L03_003DA628;
Handle D_L03_003DA630;
unsigned int D_L03_003DA638 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L03_002D3F60);
unsigned int g_explosiveBee_glowMat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 2);
unsigned int g_explosiveBee_glowMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int g_explosiveBee_wingMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 0, 1, 1, 0, 0, 6, 0);
unsigned int D_L03_003DA648[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L03_003DA668[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0)
};
Handle D_L03_003DA688[12];
unsigned int g_mSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L03_003DA6F0[1];
unsigned int g_mlSphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
unsigned int g_mlSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L03_003DA700;
Handle D_L03_003DA708;
Handle D_L03_003DA710;
Handle D_L03_003DA718[1];
Handle D_L03_003DA720[8];
Handle D_L03_003DA760;
Handle D_L03_003DA768[4];
Config54 D_L03_003DA788 = {
    g_porkBombGun_bombGrav, 0.6f, 0.5f, 0.65f, 0.5f, 0.9f, 0.01f * (1.0f / 25.0f), 0.95f, 0.85f,
    0.15f * 25.0f, 2, 3.0f / 30.0f * 25.0f, 0, 0.017f * 25.0f, 5.0f, 100.0f, 2152
};
Handle D_L03_003DA7E0;
unsigned int g_powAmmoGlow1Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_powAmmoGlow2Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 10, 0);
Config48A D_L03_003DA7F0 = {
    0.97f, 0, 0, 0, D_L03_002D7F00, D_L03_002D7F00, 0.6f, 1.0f, 0, 6.2831855f, -0.02f, 0.02f,
    2.0f * 25.0f, 3.0f * 25.0f, 0x60FFFFFF, 0x80FFFFFF, 1, 1
};
Handle D_L03_003DA838[12][6];
Handle D_L03_003DAA78[2];
Handle D_L03_003DAA88[1];
Handle D_L03_003DAA90;
Handle D_L03_003DAA98;
Handle D_L03_003DAAA0;
FlareConfig D_L03_003DAAA8 = {
    11,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
    1.2f, 0, 0.7853982f * (1.0f / 25.0f), 1.0471976f * (1.0f / 25.0f), 0.1f, 0.2f,
    7.853981f * (1.0f / 25.0f), 1.0f, 1.0f, 31.415926f * (1.0f / 25.0f), 0.2f, 0.4f, 0.6f, 0,
    0x00400000, 64, 0x00400040, 0xFFFFFF80, 0, 0, 0, 0, -20.943952f * (1.0f / 25.0f), 1.0f, 1.0f,
    6.2831855f * (1.0f / 25.0f), 0.05f, 0.1f, 0.7f, 0x00400000, 0x00800000, 0x00400040, 0x00800040,
    0xFFFFFFFF
};
LightningTreeConfig D_L03_003DAB48 = {
    32, 56, Block40(), -0.6108653f, 0.6108653f, 0.3f, 0.5f, 1, 2, 3, 3, 0.1f, 0.01f, 0.01f, 0xFFFF9999
};
Handle D_L03_003DABC0;
Handle D_L03_003DABC8[1];
Handle D_L03_003DABD0[1];
unsigned int g_shockRocketShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 4, 0, 0, 1, 1, 1, 1, 7, 0);
unsigned int g_shockRocketShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 3, 7, 0);
Handle D_L03_003DABE0[1];
LightningTreeConfig D_L03_003DABE8 = {
    4, 4, Block40(), -0.34906587f, 0.34906587f, 0.25f, 0.75f, 3, 3, 4, 4, 0.2f, 0.2f, 0.2f, 0xFFFF9999
};
WhipEmitterConfig g_fireWhipEmitDefault = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5, 7
};
unsigned int g_spitfireWhipInner = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle D_L03_003DACC8;
Handle D_L03_003DACD0;
Handle D_L03_003DACD8;
AngleConst D_L03_003DACE0 = {
    cosf(0.6108653f)
};
unsigned int g_walloper_sphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 1, 0, 1, 1, 2, 0);
unsigned int g_walloper_sphereCardMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 0, 0, 1, 1, 6, 0);
Handle D_L03_003DACF0;
Handle D_L03_003DACF8[2];
OrientedState D_L03_003DAD08;
Config24A D_L03_003DAD78 = {
    {{cosf(1.5707964f * (1.0f / 25.0f)), 0.0f, -sinf(1.5707964f * (1.0f / 25.0f))}}, 0, 1.0f, 0,
    sinf(1.5707964f * (1.0f / 25.0f)), 0, cosf(1.5707964f * (1.0f / 25.0f))
};
WhipEmitterConfig g_Wrench_spitFireConfig = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5
};
Handle D_L03_003DAE08[2];
Handle D_L03_003DAE18[4];
unsigned int D_L03_003DAE38 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L03_003DAE3C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L03_003DAE40 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L03_002D3F78);
AcidFoodSplashType_ AcidFoodSplashType;
LightningTreeConfig g_ccLTConfig2 = {
    4, 8, Block40(), D_L03_002D3F84, 0, 1.5f, 2.0f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
};
ContagiousChargeType_ ContagiousChargeType;
DeathSparkles D_L03_003DAED0[31];
DeathSparklesType_ DeathSparklesType;
ElectricEffect g_electric_for_init;
GooSplash D_L03_003DB248[30];
GooSplashType_ GooSplashType;
LightningTreeType_ LightningTreeType;
MobyBoneGlowType_ MobyBoneGlowType;
MobyColorAndFlashEffect D_L03_003DBE18;
MobyFlameType_ MobyFlameType;
MobyPoisonType_ MobyPoisonType;
MobyShockedType_ MobyShockedType;
float D_L03_003DBE38[7] = {
    (1.0f / D_L03_002D8ED8[0]),
    (1.0f / D_L03_002D8ED8[1]),
    (1.0f / D_L03_002D8ED8[2]),
    (1.0f / D_L03_002D8ED8[3]),
    (1.0f / D_L03_002D8ED8[4]),
    (1.0f / D_L03_002D8ED8[5]),
    (1.0f / D_L03_002D8ED8[6])
};
unsigned int g_suckCannonVortexMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 0, 0, 1, 6, 0);
unsigned int g_suckCannonCoronaMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 0, 0, 1, 6, 0);
unsigned int g_suckCannonDustMat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 0, 0, 1, 10, 0);
unsigned int g_suckCannonDustMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 0, 0, 1, 10, 0);
Teleport D_L03_003DBE68;
TeleportType_ TeleportType;
TimeWarp D_L03_003DBE98[30];
TimeWarpType_ TimeWarpType;
WalloperBurnType_ WalloperBurnType;
unsigned int g_BlasterShared_muzzle_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShared_muzzle_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShared_muzzle_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int D_L03_003DC278[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L03_003DC298[8] = {
    0,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
Handle D_L03_003DC2B8[2];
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
EffectMaterialSet D_L03_003DC4A8[13] = {
    {
        D_L03_00297BE0, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L03_00297D38, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L03_00297E90, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L03_00297FE8, -1, 0, -1, 0, -1, 0, 237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L03_00298140, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L03_00297FE8, -1, 0, -1, 0, -1, 0, 238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L03_00297D38, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L03_00298298, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L03_002983F0, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L03_00298548, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L03_002986A0, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L03_002987F8, 75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 3, 6, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        17,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L03_00298950, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        88,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(12, 0, 0, 1, 1, 1, 0, 7, 10, 2)
    }
};
