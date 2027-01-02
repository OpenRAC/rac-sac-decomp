/* func_L25_189C58 -- 28328 bytes.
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
 * holds most of the same types and values; one type comes from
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
struct BeamConfig {
    float tangent;
    float cosine;
    float sine;
    unsigned int mask;
    int unk_10;
    float unk_14;
    float unk_18;
    int unk_1C;
};
struct EffectType {
    int unk_00;
    const void *vtable;

    EffectType();
};
extern "C" float cosf(float x);
extern "C" float sinf(float x);
extern "C" float tanf(float x);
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

extern "C" const float D_L25_0029ABE8[];
extern "C" const char D_L25_0029C8D0[];
extern "C" const char D_L25_0029CA28[];
extern "C" const char D_L25_0029CB80[];
extern "C" const char D_L25_0029CCD8[];
extern "C" const char D_L25_0029CE30[];
extern "C" const char D_L25_0029CF88[];
extern "C" const char D_L25_0029D0E0[];
extern "C" const char D_L25_0029D238[];
extern "C" const char D_L25_0029D390[];
extern "C" const char D_L25_0029D4E8[];
extern "C" const char D_L25_0029D640[];
extern "C" const char D_L25_002D59C8[];
extern "C" const char D_L25_002D59E0[];
extern "C" const float D_L25_002D59EC;
extern "C" const char D_L25_002D5D78[];
extern "C" const char D_L25_002D5D88[];
extern "C" const char D_L25_002D5D98[];
extern "C" const char D_L25_002D5DA8[];
extern "C" const char D_L25_002D5DB8[];
extern "C" const char D_L25_002D5DC8[];
extern "C" const char D_L25_002D5DD8[];
extern "C" const float amoeboidMeleeStartTimes_L25_2D5DE8[];
extern "C" const float amoeboidMeleeEndTimes_L25_2D5DF8[];
extern "C" const float amoeboidSizeRadii_L25_2D5E08[];
extern "C" const Block30 amoeboidNavParams_L25_2D5E18[];
extern "C" const Block08 amoeboidNavSprings_L25_2D5EA8[];
extern "C" const char D_L25_002D6118[];
extern "C" const char D_L25_002D6128[];
extern "C" const char D_L25_002D6158[];
extern "C" const char D_L25_002D6188[];
extern "C" const Values30 D_L25_002D63D0[];
extern "C" const Block08 D_L25_002D6430[];
extern "C" const char D_L25_002D6440[];
extern "C" const char D_L25_002D6450[];
extern "C" const char D_L25_002D6460[];
extern "C" const char D_L25_002D6470[];
extern "C" const char D_L25_002D6480[];
extern "C" const char D_L25_002D6490[];
extern "C" const float D_L25_002D64A0[];
extern "C" const Values30 D_L25_002D68A0[];
extern "C" const float D_L25_002D6900[];
extern "C" const float D_L25_002D6960[];
extern "C" const Block08 D_L25_002D6A20[];
extern "C" const char D_L25_002D6A60[];
extern "C" const char D_L25_002D6A70[];
extern "C" const char D_L25_002D6A80[];
extern "C" const char D_L25_002D6A90[];
extern "C" const char D_L25_002D6AA0[];
extern "C" const char D_L25_002D6AD0[];
extern "C" const char D_L25_002D6AE0[];
extern "C" const char D_L25_002D6AF0[];
extern "C" const float D_L25_002D6B00[];
extern "C" const float D_L25_002D6BD8[];
extern "C" const Block28 D_L25_002D6C50;
extern "C" const float D_L25_002D6C78[];
extern "C" const float D_L25_002D6D90;
extern "C" const float D_L25_002D6E08;
extern "C" const Values30 D_L25_002D6FB8[];
extern "C" const Block08 D_L25_002D7018[];
extern "C" const char D_L25_002D7028[];
extern "C" const char D_L25_002D7038[];
extern "C" const char D_L25_002D7048[];
extern "C" const char D_L25_002D7058[];
extern "C" const char D_L25_002D7068[];
extern "C" const float D_L25_002D7078[];
extern "C" const Values30 D_L25_002D74C8[];
extern "C" const float D_L25_002D7528[];
extern "C" const Block08 D_L25_002D7588[];
extern "C" const char D_L25_002D75A8[];
extern "C" const char D_L25_002D75B8[];
extern "C" const char D_L25_002D75C8[];
extern "C" const char D_L25_002D75D8[];
extern "C" const char D_L25_002D75E8[];
extern "C" const char D_L25_002D75F8[];
extern "C" const float D_L25_002D7608[];
extern "C" const char D_L25_002D7610[];
extern "C" const char D_L25_002D7648[];
extern "C" const Values30 D_L25_002D7AD8[];
extern "C" const float D_L25_002D7B38[];
extern "C" const float D_L25_002D7B98[];
extern "C" const Block08 D_L25_002D7BC8[];
extern "C" const char D_L25_002D7BE0[];
extern "C" const char D_L25_002D7BF0[];
extern "C" const char D_L25_002D7C10[];
extern "C" const char D_L25_002D7C20[];
extern "C" const float D_L25_002D7C30[];
extern "C" const Vec3 D_L25_002D8140;
extern "C" Block18 D_L25_002D86C0[];
extern "C" Block18 D_L25_002D8708[];
extern "C" Block18 D_L25_002D8750[];
extern "C" Block18 D_L25_002D8798[];
extern "C" Block18 D_L25_002D87E0[];
extern "C" Block18 D_L25_002D8828[];
extern "C" Block18 D_L25_002D8870[];
extern "C" Block18 D_L25_002D88B8[];
extern "C" const float D_L25_002D9B60;
extern "C" const char Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData[];
extern "C" const char g_AnimData_None[];
extern "C" const float g_porkBombGun_bombGrav;
extern "C" const char _vt$18AcidFoodSplashType[];
extern "C" const char _vt$15ArenaCartSiphon[];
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
static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("func_L25_189C58");

Vec4 D_L25_003DAE40(0.0f, 0.0f, 0.0f, 1.0f);
Handle dodgeballHitSound_L25_3DAE50;
Handle dodgeballCannonFireSound_L25_3DAE58;
Handle doorBridgeSounds_L25_3DAE60[2];
Handle flippyFloorFlipSound_L25_3DAE70;
Handle sentryMissileExplosionSound_L25_3DAE78;
Handle sentryPoisonCloudLandingSound_L25_3DAE80;
Handle sentryPoisonCloudLaunchSound_L25_3DAE88;
Handle sentryTurretSounds_L25_3DAE90[5];
Handle alertButtonSound_L25_3DAEB8;
BeamConfig D_L25_003DAEC0 = {
    tanf(0.06981317f), cosf(0.06981317f), sinf(0.06981317f), 0x0FFFFFFF, 1, 60.0f, 2.0f
};
Handle spotlightAlertSound_L25_3DAEE0;
Handle spotlightAlertSound_L25_3DAEE8;
Handle spotlightAlertSound_L25_3DAEF0;
Config14 D_L25_003DAEF8[3] = {
    {
        D_L25_002D5DA8, 1.0f, amoeboidSizeRadii_L25_2D5E08[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L25_002D5DA8, 1.25f, amoeboidSizeRadii_L25_2D5E08[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    },
    {
        D_L25_002D5DA8, 3.0f, amoeboidSizeRadii_L25_2D5E08[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.3f
    }
};
Config14 D_L25_003DAF38[3] = {
    {
        D_L25_002D5DB8, 1.0f, amoeboidSizeRadii_L25_2D5E08[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L25_002D5DB8, 1.25f, amoeboidSizeRadii_L25_2D5E08[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    },
    {
        D_L25_002D5DB8, 3.0f, amoeboidSizeRadii_L25_2D5E08[2],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.4f
    }
};
Config14 D_L25_003DAF78 = {
    D_L25_002D5DB8, 0, amoeboidSizeRadii_L25_2D5E08[1],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L25_003DAF90 = {
    D_L25_002D5DD8, 0, 0, 0, 1, 0, D_L25_002D5D78, cosf(0.15707964f),
    &amoeboidNavParams_L25_2D5E18[1]
};
Config18 D_L25_003DAFA8 = {
    g_AnimData_None, 0, 0, 0, 1, 0, D_L25_002D5DC8, cosf(0.15707964f),
    &amoeboidNavParams_L25_2D5E18[1]
};
Config3C D_L25_003DAFC0[3] = {
    {
        D_L25_002D5D98, amoeboidMeleeStartTimes_L25_2D5DE8[0], amoeboidMeleeEndTimes_L25_2D5DF8[0],
        0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L25_002D5D98, amoeboidMeleeStartTimes_L25_2D5DE8[1], amoeboidMeleeEndTimes_L25_2D5DF8[1],
        0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        1.7f, 0.9f, 0, 0xC8F5462D
    },
    {
        D_L25_002D5D98, amoeboidMeleeStartTimes_L25_2D5DE8[2], amoeboidMeleeEndTimes_L25_2D5DF8[2],
        0, 0.5f, 1.8f, 0, 0, 0, -1, 0.8f,
        3.0f, 0.9f, 0, 0xC8F5462D
    }
};
Config18A D_L25_003DB078[3] = {
    {
        D_L25_002D5D88, 3.0f, 3.5f, (unsigned int)amoeboidSizeRadii_L25_2D5E08[0],
        &amoeboidNavParams_L25_2D5E18[0], &amoeboidNavSprings_L25_2D5EA8[0]
    },
    {
        D_L25_002D5D88, 3.0f, 3.5f, (unsigned int)amoeboidSizeRadii_L25_2D5E08[1],
        &amoeboidNavParams_L25_2D5E18[1], &amoeboidNavSprings_L25_2D5EA8[1]
    },
    {
        D_L25_002D5D88, 4.0f, 5.5f, (unsigned int)amoeboidSizeRadii_L25_2D5E08[2],
        &amoeboidNavParams_L25_2D5E18[2], &amoeboidNavSprings_L25_2D5EA8[2]
    }
};
Config14A D_L25_003DB0C0[3] = {
    {
        D_L25_002D5D88, 5.0f, (unsigned int)amoeboidSizeRadii_L25_2D5E08[0],
        &amoeboidNavParams_L25_2D5E18[0], &amoeboidNavSprings_L25_2D5EA8[0]
    },
    {
        D_L25_002D5D88, 5.0f, (unsigned int)amoeboidSizeRadii_L25_2D5E08[1],
        &amoeboidNavParams_L25_2D5E18[1], &amoeboidNavSprings_L25_2D5EA8[1]
    },
    {
        D_L25_002D5D88, 5.0f, (unsigned int)amoeboidSizeRadii_L25_2D5E08[2],
        &amoeboidNavParams_L25_2D5E18[2], &amoeboidNavSprings_L25_2D5EA8[2]
    }
};
Config20 D_L25_003DB100[3] = {
    {
        D_L25_002D5D88, D_L25_002D5D88, D_L25_002D5D78, amoeboidSizeRadii_L25_2D5E08[0], 3.0f,
        &amoeboidNavParams_L25_2D5E18[0], &amoeboidNavSprings_L25_2D5EA8[0]
    },
    {
        D_L25_002D5D88, D_L25_002D5D88, D_L25_002D5D78, amoeboidSizeRadii_L25_2D5E08[1], 3.0f,
        &amoeboidNavParams_L25_2D5E18[1], &amoeboidNavSprings_L25_2D5EA8[1]
    },
    {
        D_L25_002D5D88, D_L25_002D5D88, D_L25_002D5D78, amoeboidSizeRadii_L25_2D5E08[2], 3.0f,
        &amoeboidNavParams_L25_2D5E18[2], &amoeboidNavSprings_L25_2D5EA8[2]
    }
};
Config1C D_L25_003DB160 = {
    D_L25_002D6128, D_L25_002D6128, D_L25_002D6118, 0.4f, cosf(0.2617994f), D_L25_002D6158,
    D_L25_002D6188
};
Handle D_L25_003DB180[1];
DirectionEntry D_L25_003DB188[2] = {
    {
        3, (D_L25_002D63D0[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L25_002D63D0[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.75f), 0.125f
    }
};
Handle D_L25_003DB1A0[3][12][6];
Config14 D_L25_003DB860[2] = {
    {
        D_L25_002D6470, 1.5f, D_L25_002D64A0[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L25_002D6470, 3.0f, D_L25_002D64A0[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L25_003DB888[2] = {
    {
        D_L25_002D6480, 1.5f, D_L25_002D64A0[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L25_002D6480, 3.0f, D_L25_002D64A0[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L25_003DB8B0 = {
    D_L25_002D6490, 0, D_L25_002D64A0[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L25_003DB8C8[2] = {
    {
        &D_L25_003DB188[0], &D_L25_003DB188[0], D_L25_002D6440, 0.5f, 3.0f, &D_L25_002D63D0[0],
        &D_L25_002D6430[0], cosf(0.17453294f)
    },
    {
        &D_L25_003DB188[1], &D_L25_003DB188[0], D_L25_002D6440, 0.5f, 3.0f, &D_L25_002D63D0[1],
        &D_L25_002D6430[1], cosf(0.17453294f)
    }
};
Config18 D_L25_003DB908[2] = {
    {
        D_L25_002D6450, 0, 0, 0, 1, 0, &D_L25_003DB188[0], cosf(0.15707964f), &D_L25_002D63D0[0]
    },
    {
        D_L25_002D6450, 0, 0, 0, 1, 0, &D_L25_003DB188[0], cosf(0.15707964f), &D_L25_002D63D0[1]
    }
};
Config18 D_L25_003DB938[2] = {
    {
        D_L25_002D6460, 0, 0, 0, 1, 0, &D_L25_003DB188[0], cosf(0.15707964f), &D_L25_002D63D0[0]
    },
    {
        D_L25_002D6460, 0, 0, 0, 1, 0, &D_L25_003DB188[0], cosf(0.15707964f), &D_L25_002D63D0[1]
    }
};
Config18A D_L25_003DB968[2] = {
    {
        &D_L25_003DB188[0], 3.0f, 3.5f, (unsigned int)D_L25_002D64A0[0], &D_L25_002D63D0[0],
        &D_L25_002D6430[0]
    },
    {
        &D_L25_003DB188[1], 3.0f, 3.5f, (unsigned int)D_L25_002D64A0[1], &D_L25_002D63D0[1],
        &D_L25_002D6430[1]
    }
};
Config14A D_L25_003DB998[2] = {
    {
        &D_L25_003DB188[0], 5.0f, (unsigned int)D_L25_002D64A0[0], &D_L25_002D63D0[0], &D_L25_002D6430[0]
    },
    {
        &D_L25_003DB188[1], 5.0f, (unsigned int)D_L25_002D64A0[1], &D_L25_002D63D0[1], &D_L25_002D6430[1]
    }
};
Handle D_L25_003DB9C0[3];
unsigned int g_aLizardThugShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_aLizardThugShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L25_003DB9E0[1];
Handle D_L25_003DB9E8[3][12][6];
Handle D_L25_003DC0A8[1];
DirectionEntry D_L25_003DC0B0[2] = {
    {
        17, (D_L25_002D68A0[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L25_002D68A0[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L25_003DC0C8[2] = {
    {
        17, (D_L25_002D6960[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        17, ((D_L25_002D6960[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
DirectionEntry D_L25_003DC0E0[2] = {
    {
        19, (D_L25_002D6900[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        19, ((D_L25_002D6900[18] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.125f
    }
};
Config58 D_L25_003DC0F8 = {
    D_L25_002D6C50, 0.2f, 3.0f, 0.25f, 0.1f, 0xFFFFFFFF, 0x00FFFFFF, 0x00111111, 1.0f, 0.1f,
    0xA552C8CB, 0x38A6ED64
};
Config10 D_L25_003DC150[2] = {
    {
        0, D_L25_002D6BD8[11], 0.5f, 0.5f
    },
    {
        0, D_L25_002D6BD8[26], 0.5f, 0.5f
    }
};
Config10 D_L25_003DC170[2] = {
    {
        0, D_L25_002D6C78[13], 0.5f, 0.5f
    },
    {
        0, D_L25_002D6C78[29], 0.5f, 0.5f
    }
};
Config10 D_L25_003DC190 = {
    D_L25_002D6D90, 8.0f, 0.5f, 0.5f
};
Config10 D_L25_003DC1A0 = {
    D_L25_002D6E08, 15.0f, 0.5f, 0.5f
};
Config3CA D_L25_003DC1B0[2] = {
    {
        &D_L25_003DC0B0[1], D_L25_002D6AA0, D_L25_002D6AD0, D_L25_002D6AE0, D_L25_002D6AF0, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L25_002D6B00[0], 0.99f, &D_L25_002D68A0[0],
        &D_L25_002D6A20[0]
    },
    {
        &D_L25_003DC0B0[1], D_L25_002D6AA0, D_L25_002D6AD0, D_L25_002D6AE0, D_L25_002D6AF0, 0.75f,
        1.25f, 0.05f, 0.25f, 1, 0, 0, 0, 0.25f, D_L25_002D6B00[1], 0.99f, &D_L25_002D68A0[1],
        &D_L25_002D6A20[1]
    }
};
Config14 D_L25_003DC228 = {
    D_L25_002D6A60, 0, D_L25_002D6B00[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config14 D_L25_003DC240[2] = {
    {
        D_L25_002D6A90, 3.0f, D_L25_002D6B00[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L25_002D6A90, 5.0f, D_L25_002D6B00[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L25_003DC268[2] = {
    {
        D_L25_002D6A80, 1.5f, D_L25_002D6B00[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L25_002D6A80, 3.0f, D_L25_002D6B00[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L25_003DC290 = {
    D_L25_002D6A70, 1.5f, D_L25_002D6B00[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Handle D_L25_003DC2A8[1];
Handle D_L25_003DC2B0[3][12][6];
Handle D_L25_003DC970[2];
DirectionEntry D_L25_003DC980[2] = {
    {
        3, (D_L25_002D6FB8[0].unk_00[6] / (10.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L25_002D6FB8[1].unk_00[6] / (10.0f * (1.0f / 25.0f))) / 1.6f), 0.125f
    }
};
AngleConst D_L25_003DC998 = {
    cosf(0.7853982f)
};
Config18 D_L25_003DC9A0[2] = {
    {
        D_L25_002D7038, 0, 0, 0, 1, 0, &D_L25_003DC980[0], cosf(0.15707964f), &D_L25_002D6FB8[0]
    },
    {
        D_L25_002D7038, 0, 0, 0, 1, 0, &D_L25_003DC980[0], cosf(0.15707964f), &D_L25_002D6FB8[1]
    }
};
Config18 D_L25_003DC9D0[2] = {
    {
        D_L25_002D7048, 0, 0, 0, 1, 0, &D_L25_003DC980[0], cosf(0.15707964f), &D_L25_002D6FB8[0]
    },
    {
        D_L25_002D7048, 0, 0, 0, 1, 0, &D_L25_003DC980[0], cosf(0.15707964f), &D_L25_002D6FB8[1]
    }
};
Config20 D_L25_003DCA00[2] = {
    {
        &D_L25_003DC980[0], &D_L25_003DC980[0], D_L25_002D7028, D_L25_002D7078[0], 3.0f,
        &D_L25_002D6FB8[0], &D_L25_002D7018[0]
    },
    {
        &D_L25_003DC980[1], &D_L25_003DC980[0], D_L25_002D7028, D_L25_002D7078[1], 3.0f,
        &D_L25_002D6FB8[1], &D_L25_002D7018[1]
    }
};
Config18A D_L25_003DCA40[2] = {
    {
        &D_L25_003DC980[0], 3.0f, 3.5f, (unsigned int)D_L25_002D7078[0], &D_L25_002D6FB8[0],
        &D_L25_002D7018[0]
    },
    {
        &D_L25_003DC980[1], 3.0f, 3.5f, (unsigned int)D_L25_002D7078[1], &D_L25_002D6FB8[1],
        &D_L25_002D7018[1]
    }
};
Config14A D_L25_003DCA70[2] = {
    {
        &D_L25_003DC980[0], 8.0f, (unsigned int)D_L25_002D7078[0], &D_L25_002D6FB8[0],
        &D_L25_002D7018[0]
    },
    {
        &D_L25_003DC980[1], 10.0f, (unsigned int)D_L25_002D7078[1], &D_L25_002D6FB8[1],
        &D_L25_002D7018[1]
    }
};
Config14 D_L25_003DCA98[2] = {
    {
        D_L25_002D7058, 1.5f, D_L25_002D7078[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L25_002D7058, 3.0f, D_L25_002D7078[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L25_003DCAC0 = {
    D_L25_002D7068, 0, D_L25_002D7078[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData
};
Handle D_L25_003DCAD8[3];
Handle D_L25_003DCAF0[3][12][6];
Handle D_L25_003DD1B0[4];
DirectionEntry D_L25_003DD1D0[2] = {
    {
        3, (D_L25_002D74C8[0].unk_00[6] / (4.0f * (1.0f / 25.0f))), 0.12f
    },
    {
        3, ((D_L25_002D74C8[1].unk_00[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.12f
    }
};
DirectionEntry D_L25_003DD1E8[2] = {
    {
        8, (D_L25_002D7528[6] / (4.0f * (1.0f / 25.0f))), 0.12f
    },
    {
        8, ((D_L25_002D7528[6] / (4.0f * (1.0f / 25.0f))) / 1.5f), 0.12f
    }
};
Config50 g_aSpiderBot_SuperLaser_hitDustEmitter = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, cosf(0.43633232f), 0, 0, D_L25_002D7610
};
Config50 g_aSpiderBot_SuperLaser_muzzelDustEmitter = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, cosf(0.43633232f), 0, 0, D_L25_002D7648
};
Config14 D_L25_003DD2A0[2] = {
    {
        D_L25_002D75D8, 1.5f, D_L25_002D7608[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L25_002D75D8, 3.0f, D_L25_002D7608[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L25_003DD2C8[2] = {
    {
        D_L25_002D75E8, 1.5f, D_L25_002D7608[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L25_002D75E8, 3.0f, D_L25_002D7608[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L25_003DD2F0 = {
    D_L25_002D75F8, 0, D_L25_002D7608[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config20 D_L25_003DD308[2] = {
    {
        &D_L25_003DD1D0[0], &D_L25_003DD1D0[0], D_L25_002D75A8, D_L25_002D7608[0], 3.0f,
        &D_L25_002D74C8[0], &D_L25_002D7588[0]
    },
    {
        &D_L25_003DD1D0[1], &D_L25_003DD1D0[1], D_L25_002D75A8, D_L25_002D7608[1], 3.0f,
        &D_L25_002D74C8[1], &D_L25_002D7588[1]
    }
};
Config18 D_L25_003DD348[2] = {
    {
        D_L25_002D75B8, 0, 0, 0, 1, 0, &D_L25_003DD1D0[0], cosf(0.15707964f), &D_L25_002D74C8[0]
    },
    {
        D_L25_002D75B8, 0, 0, 0, 1, 0, &D_L25_003DD1D0[0], cosf(0.15707964f), &D_L25_002D74C8[1]
    }
};
Config18 D_L25_003DD378[2] = {
    {
        D_L25_002D75C8, 0, 0, 0, 1, 0, &D_L25_003DD1D0[0], cosf(0.15707964f), &D_L25_002D74C8[0]
    },
    {
        D_L25_002D75C8, 0, 0, 0, 1, 0, &D_L25_003DD1D0[0], cosf(0.15707964f), &D_L25_002D74C8[1]
    }
};
Config18A D_L25_003DD3A8[2] = {
    {
        &D_L25_003DD1D0[0], 3.0f, 3.5f, (unsigned int)D_L25_002D7608[0], &D_L25_002D74C8[0],
        &D_L25_002D7588[0]
    },
    {
        &D_L25_003DD1D0[1], 3.0f, 3.5f, (unsigned int)D_L25_002D7608[1], &D_L25_002D74C8[1],
        &D_L25_002D7588[1]
    }
};
Config14A D_L25_003DD3D8[2] = {
    {
        &D_L25_003DD1D0[0], 5.0f, (unsigned int)D_L25_002D7608[0], &D_L25_002D74C8[0], &D_L25_002D7588[0]
    },
    {
        &D_L25_003DD1D0[1], 5.0f, (unsigned int)D_L25_002D7608[1], &D_L25_002D74C8[1], &D_L25_002D7588[1]
    }
};
unsigned int g_ASBShotSmoke_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 4, 10, 0);
unsigned int g_ASBShotBullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_ASBShotCore_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L25_003DD410[1];
Handle D_L25_003DD418[3][12][6];
Handle D_L25_003DDAD8[1];
DirectionEntry D_L25_003DDAE0[2] = {
    {
        3, (D_L25_002D7AD8[0].unk_00[6] / (2.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        3, ((D_L25_002D7AD8[1].unk_00[6] / (2.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
DirectionEntry D_L25_003DDAF8[2] = {
    {
        5, (D_L25_002D7B38[6] / (4.0f * (1.0f / 25.0f))), 0.125f
    },
    {
        5, ((D_L25_002D7B38[18] / (4.0f * (1.0f / 25.0f))) / 1.8f), 0.125f
    }
};
const DirectionEntry D_L25_003DDB10 = {
    5, (D_L25_002D7B98[6] / (4.0f * (1.0f / 25.0f))), 0.125f
};
Config14 D_L25_003DDB20[2] = {
    {
        D_L25_002D7C10, 1.5f, D_L25_002D7C30[0],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    },
    {
        D_L25_002D7C10, 3.0f, D_L25_002D7C30[1],
        Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
    }
};
Config14 D_L25_003DDB48 = {
    D_L25_002D7C20, 0, D_L25_002D7C30[0],
    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData, 0.01f
};
Config18 D_L25_003DDB60[2] = {
    {
        D_L25_002D7BF0, 0, 0, 0, 1, 0, &D_L25_003DDAE0[0], cosf(0.15707964f), &D_L25_002D7AD8[0]
    },
    {
        D_L25_002D7BF0, 0, 0, 0, 1, 0, &D_L25_003DDAE0[0], cosf(0.15707964f), &D_L25_002D7AD8[1]
    }
};
Config1C D_L25_003DDB90[2] = {
    {
        &D_L25_003DDAE0[0], &D_L25_003DDAE0[0], D_L25_002D7BE0, D_L25_002D7C30[0], cosf(0.2617994f),
        &D_L25_002D7AD8[0], &D_L25_002D7BC8[0]
    },
    {
        &D_L25_003DDAE0[1], &D_L25_003DDAE0[0], D_L25_002D7BE0, D_L25_002D7C30[1], cosf(0.2617994f),
        &D_L25_002D7AD8[1], &D_L25_002D7BC8[1]
    }
};
Handle D_L25_003DDBC8;
Handle D_L25_003DDBD0;
Handle D_L25_003DDBD8;
Handle D_L25_003DDBE0;
Handle g_beemine_soundHandles[12];
Config28 D_L25_003DDC48 = {
    D_L25_002D8140, 1.25f, 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 0.8f, 0.7f, 0.99215674f,
    -0.125f, 1
};
Handle D_L25_003DDC70;
Handle D_L25_003DDC78[1];
unsigned int g_BlasterShot_bullet_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShot_bullet_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_bullet_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 0, 0, 1, 7, 0);
unsigned int g_BlasterShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
AngleConst D_L25_003DDC94 = {
    sinf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L25_003DDC98 = {
    cosf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L25_003DDC9C = {
    sinf(0.9f * (1.0f / 25.0f))
};
AngleConst D_L25_003DDCA0 = {
    cosf(0.9f * (1.0f / 25.0f))
};
unsigned int D_L25_003DDCA4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int D_L25_003DDCA8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
unsigned int D_L25_003DDCAC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
AngleConst D_L25_003DDCB0 = {
    sinf(3.0f * (1.0f / 25.0f))
};
AngleConst D_L25_003DDCB4 = {
    cosf(3.0f * (1.0f / 25.0f))
};
BoltActorGrid g_boltActor;
Handle D_L25_003DF7B8[1];
Handle D_L25_003DF7C0[1];
Config48 D_L25_003DF7C8[8] = {
    {
        D_L25_002D86C0[0], D_L25_002D86C0[1], D_L25_002D86C0[2]
    },
    {
        D_L25_002D8708[0], D_L25_002D8708[1], D_L25_002D8708[2]
    },
    {
        D_L25_002D8750[0], D_L25_002D8750[1], D_L25_002D8750[2]
    },
    {
        D_L25_002D8798[0], D_L25_002D8798[1], D_L25_002D8798[2]
    },
    {
        D_L25_002D87E0[0], D_L25_002D87E0[1], D_L25_002D87E0[2]
    },
    {
        D_L25_002D8828[0], D_L25_002D8828[1], D_L25_002D8828[2]
    },
    {
        D_L25_002D8870[0], D_L25_002D8870[1], D_L25_002D8870[2]
    },
    {
        D_L25_002D88B8[0], D_L25_002D88B8[1], D_L25_002D88B8[2]
    }
};
Handle D_L25_003DFA08;
Handle D_L25_003DFA10;
OrientedState g_cutcam_endblend_context;
unsigned int D_L25_003DFA84 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L25_002D59C8);
unsigned int g_explosiveBee_glowMat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 2);
unsigned int g_explosiveBee_glowMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int g_explosiveBee_wingMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 0, 1, 1, 0, 0, 6, 0);
unsigned int D_L25_003DFA98[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L25_003DFAB8[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 0, 0, 0, 3, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, 0, 0, 0, 0, 0, 0, 4, 6, 0)
};
unsigned int D_L25_003DFAD8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
Handle D_L25_003DFAE0[12];
unsigned int g_mSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L25_003DFB48[1];
unsigned int g_mlSphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
unsigned int g_mlSparkDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 0, 0, 3, 5, 0);
Handle D_L25_003DFB58;
Handle D_L25_003DFB60;
Handle D_L25_003DFB68;
Handle D_L25_003DFB70[1];
Handle D_L25_003DFB78[8];
Handle D_L25_003DFBB8;
int g_Shot_Material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 0, 0);
float D_L25_003DFBC4 = (D_L25_0029ABE8[1] * 0.2f);
Handle D_L25_003DFBC8[2];
Handle D_L25_003DFBD8[4];
Config54 D_L25_003DFBF8 = {
    g_porkBombGun_bombGrav, 0.6f, 0.5f, 0.65f, 0.5f, 0.9f, 0.01f * (1.0f / 25.0f), 0.95f, 0.85f,
    0.15f * 25.0f, 2, 3.0f / 30.0f * 25.0f, 0, 0.017f * 25.0f, 5.0f, 100.0f, 2152
};
Handle D_L25_003DFC50;
unsigned int g_powAmmoGlow1Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_powAmmoGlow2Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 10, 0);
Config48A D_L25_003DFC60 = {
    0.97f, 0, 0, 0, D_L25_002D9B60, D_L25_002D9B60, 0.6f, 1.0f, 0, 6.2831855f, -0.02f, 0.02f,
    2.0f * 25.0f, 3.0f * 25.0f, 0x60FFFFFF, 0x80FFFFFF, 1, 1
};
Handle D_L25_003DFCA8[12][6];
Handle D_L25_003DFEE8[2];
Handle D_L25_003DFEF8;
Handle D_L25_003DFF00;
Handle D_L25_003DFF08;
FlareConfig D_L25_003DFF10 = {
    11,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 10, 0),
    1.2f, 0, 0.7853982f * (1.0f / 25.0f), 1.0471976f * (1.0f / 25.0f), 0.1f, 0.2f,
    7.853981f * (1.0f / 25.0f), 1.0f, 1.0f, 31.415926f * (1.0f / 25.0f), 0.2f, 0.4f, 0.6f, 0,
    0x00400000, 64, 0x00400040, 0xFFFFFF80, 0, 0, 0, 0, -20.943952f * (1.0f / 25.0f), 1.0f, 1.0f,
    6.2831855f * (1.0f / 25.0f), 0.05f, 0.1f, 0.7f, 0x00400000, 0x00800000, 0x00400040, 0x00800040,
    0xFFFFFFFF
};
LightningTreeConfig D_L25_003DFFB0 = {
    32, 56, Block40(), -0.6108653f, 0.6108653f, 0.3f, 0.5f, 1, 2, 3, 3, 0.1f, 0.01f, 0.01f, 0xFFFF9999
};
Handle D_L25_003E0028;
Handle D_L25_003E0030[1];
Handle D_L25_003E0038[1];
unsigned int g_shockRocketShot_trail_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 4, 0, 0, 1, 1, 1, 1, 7, 0);
unsigned int g_shockRocketShot_trail_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 3, 7, 0);
Handle D_L25_003E0048[1];
LightningTreeConfig D_L25_003E0050 = {
    4, 4, Block40(), -0.34906587f, 0.34906587f, 0.25f, 0.75f, 3, 3, 4, 4, 0.2f, 0.2f, 0.2f, 0xFFFF9999
};
WhipEmitterConfig g_fireWhipEmitDefault = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5, 7
};
unsigned int g_spitfireWhipInner = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle D_L25_003E0130;
Handle D_L25_003E0138;
Handle D_L25_003E0140;
AngleConst D_L25_003E0148 = {
    cosf(0.6108653f)
};
unsigned int g_walloper_sphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 1, 0, 1, 1, 2, 0);
unsigned int g_walloper_sphereCardMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 0, 0, 0, 1, 1, 6, 0);
Handle D_L25_003E0158;
Handle D_L25_003E0160[2];
WhipEmitterConfig g_Wrench_spitFireConfig = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5
};
Handle D_L25_003E01D8[2];
Handle D_L25_003E01E8[4];
unsigned int D_L25_003E0208 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L25_003E020C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L25_003E0210 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L25_002D59E0);
AcidFoodSplashType_ AcidFoodSplashType;
LightningTreeConfig g_ccLTConfig2 = {
    4, 8, Block40(), D_L25_002D59EC, 0, 1.5f, 2.0f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
};
ContagiousChargeType_ ContagiousChargeType;
DeathSparkles D_L25_003E02A0[31];
DeathSparklesType_ DeathSparklesType;
ElectricEffect g_electric_for_init;
GooSplash D_L25_003E0618[30];
GooSplashType_ GooSplashType;
LightningTreeType_ LightningTreeType;
MobyBoneGlowType_ MobyBoneGlowType;
MobyColorAndFlashEffect D_L25_003E11E8;
MobyFlameType_ MobyFlameType;
MobyPoisonType_ MobyPoisonType;
MobyShockedType_ MobyShockedType;
Teleport D_L25_003E1208;
TeleportType_ TeleportType;
TimeWarp D_L25_003E1238[30];
TimeWarpType_ TimeWarpType;
WalloperBurnType_ WalloperBurnType;
unsigned int g_BlasterShared_muzzle_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 4, 0, 0, 1, 1, 0, 1, 7, 0);
unsigned int g_BlasterShared_muzzle_mat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(17, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int g_BlasterShared_muzzle_mat3 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, 4, 0, 0, 1, 1, 0, 3, 7, 0);
unsigned int D_L25_003E1618[8] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 0, 0, 0, 0, 3, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
unsigned int D_L25_003E1638[8] = {
    0,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 0, 0, 2, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 0, 0, 0, 4, 10, 0)
};
Handle D_L25_003E1658[2];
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
EffectMaterialSet D_L25_003E1848[13] = {
    {
        D_L25_0029C8D0, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L25_0029CA28, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L25_0029CB80, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L25_0029CCD8, -1, 0, -1, 0, -1, 0, 237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L25_0029CE30, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L25_0029CCD8, -1, 0, -1, 0, -1, 0, 238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L25_0029CA28, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L25_0029CF88, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L25_0029D0E0, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L25_0029D238, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L25_0029D390, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L25_0029D4E8, 75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 3, 6, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        17,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L25_0029D640, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        88,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(12, 0, 0, 1, 1, 1, 0, 7, 10, 2)
    }
};
