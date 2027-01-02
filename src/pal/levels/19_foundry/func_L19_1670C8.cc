/* func_L19_1670C8 -- 28988 bytes.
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
 * Adapted from rac-sac-decomp src/levels/16_lab/func_L16_165C28.cc, which holds
 * most of the same types and values. The names of the static tables are ours; the
 * compiler orders some address loads by name.
 */

struct Handle {
    void *object;
    unsigned int id;

    Handle();
};
struct AngleConst { float value; };
struct Vec4 {
    float x, y, z, w;

    Vec4(float x, float y, float z, float w);
};
struct ApeArrayFlags {
    unsigned int pool : 8;
    unsigned int options : 24;
};

struct ApeArrayBase {
    void *unk_00;
    short unk_04;
    short unk_06;
    ApeArrayFlags unk_08;
    short unk_0C;
    int unk_10;

    ApeArrayBase(int elementSize, unsigned int count);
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
extern "C" void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int count, void *allocator, int flag);
extern "C" int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);

struct Block18 {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
};

union Vec2f {
    struct {
        float x;
        float y;
    } p;
    float v[2];
};

union Vec3f {
    struct {
        float x;
        float y;
        float z;
    } p;
    float v[3];
};

struct Config18 {
    const void *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    float unk_10;
    char unk_14;
    char unk_15;
    char unk_16;
    char unk_17;
};

struct Config1C {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    char unk_10;
    char unk_11;
    char unk_12;
    char unk_13;
    float unk_14;
    int unk_18;
};

struct Config24 {
    float unk_00;
    float unk_04;
    float unk_08;
    int unk_0C;
    int unk_10;
    Vec2f unk_14;
    const void *unk_1C;
    char unk_20;
    char unk_21;
    char unk_22;
    char unk_23;
};

struct Config48 {
    Block18 unk_00;
    Block18 unk_18;
    Block18 unk_30;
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

struct CharacterAnimConfig {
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
    Vec3f unk_50;
    int unk_5C;
    int unk_60;
    int unk_64;
    char unk_68;
    char unk_69;
    char unk_6A;
    char unk_6B;
    char unk_6C;
    char unk_6D;
    char unk_6E;
    char unk_6F;
    int unk_70;
    Vec3f unk_74;
    int unk_80;
    int unk_84;
    int unk_88;
    char unk_8C;
    char unk_8D;
    char unk_8E;
    char unk_8F;
    char unk_90;
    char unk_91;
    char unk_92;
    char unk_93;
    int unk_94;
    Vec3f unk_98;
    int unk_A4;
    int unk_A8;
    int unk_AC;
    char unk_B0;
    char unk_B1;
    char unk_B2;
    char unk_B3;
    char unk_B4;
    char unk_B5;
    char unk_B6;
    char unk_B7;
    int unk_B8;
    Vec3f unk_BC;
    int unk_C8;
    int unk_CC;
    int unk_D0;
    char unk_D4;
    char unk_D5;
    char unk_D6;
    char unk_D7;
    char unk_D8;
    char unk_D9;
    char unk_DA;
    char unk_DB;
    int unk_DC;
    Vec3f unk_E0;
    int unk_EC;
    int unk_F0;
    int unk_F4;
    char unk_F8;
    char unk_F9;
    char unk_FA;
    char unk_FB;
    char unk_FC;
    char unk_FD;
    char unk_FE;
    char unk_FF;
    int unk_100;
    Vec3f unk_104;
    int unk_110;
    int unk_114;
    int unk_118;
    char unk_11C;
    char unk_11D;
    char unk_11E;
    char unk_11F;
    char unk_120;
    char unk_121;
    char unk_122;
    char unk_123;
    int unk_124;
    Vec3f unk_128;
    int unk_134;
    int unk_138;
    int unk_13C;
    char unk_140;
    char unk_141;
    char unk_142;
    char unk_143;
    char unk_144;
    char unk_145;
    char unk_146;
    char unk_147;
    int unk_148;
    Vec3f unk_14C;
    int unk_158;
    int unk_15C;
    int unk_160;
    char unk_164;
    char unk_165;
    char unk_166;
    char unk_167;
    char unk_168;
    char unk_169;
    char unk_16A;
    char unk_16B;
    int unk_16C;
    int unk_170;
    int unk_174;
    int unk_178;
    int unk_17C;
};

struct AngleTrigConfig {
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

struct DirectionEntry {
    int unk_00;
    float unk_04;
    float unk_08;
};

struct GlowRingConfig {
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
};

struct Config18A {
    ApeArrayBase unk_00;
    int unk_14;

    Config18A();
};

struct MobyGlow {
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

    MobyGlow();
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

struct Config1CA {
    int unk_00;
    int unk_04;
    float unk_08;
    float unk_0C;
    float unk_10;
    float unk_14;
    int unk_18;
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

extern "C" const char D_L19_002B9238[];
extern "C" Block18 D_L19_002BA068[];
extern "C" Block18 D_L19_002BA0B0[];
extern "C" Block18 D_L19_002BA0F8[];
extern "C" Block18 D_L19_002BA140[];
extern "C" Block18 D_L19_002BA188[];
extern "C" Block18 D_L19_002BA1D0[];
extern "C" Block18 D_L19_002BA218[];
extern "C" Block18 D_L19_002BA260[];
extern "C" const float D_L19_002B8F28;
extern "C" int D_L19_002787C0[];
extern "C" const char D_L19_002B8F10[];
extern "C" const float D_L19_002BC448[];
extern "C" const char _vt$20ContagiousChargeType[];
extern "C" const char _vt$14ElectricEffect[];
extern "C" const char _vt$14FistStreakType[];
extern "C" const char _vt$15FloatUpTextType[];
extern "C" const char _vt$18LightningStormType[];
extern "C" const char _vt$17LightningTreeType[];
extern "C" const char _vt$23MobyColorAndFlashEffect[];
extern "C" const char _vt$13MobyFlameType[];
extern "C" const char _vt$12MobyGlowType[];
extern "C" const char _vt$8MobyGlow[];
extern "C" const char _vt$15MobyShockedType[];
extern "C" const char _vt$9PunchCard[];
extern "C" const char _vt$15StaticTrailType[];
extern "C" const char _vt$16TangleGrowthType[];
extern "C" const char _vt$8Teleport[];
extern "C" const char _vt$12TeleportType[];
extern "C" const char D_L19_00279428[];
extern "C" const char D_L19_00279580[];
extern "C" const char D_L19_002796D8[];
extern "C" const char D_L19_00279830[];
extern "C" const char D_L19_00279988[];
extern "C" const char D_L19_00279AE0[];
extern "C" const char D_L19_00279C38[];
extern "C" const char D_L19_00279D90[];
extern "C" const char D_L19_00279EE8[];
extern "C" const char D_L19_0027A040[];
extern "C" const char D_L19_0027A198[];

struct Float {
    float value;

    Float(float value_) { value = value_; }
};

inline Handle::Handle()
{
    object = 0;
    id = -1;
}

inline ApeArrayBase::ApeArrayBase(int elementSize, unsigned int count)
{
    ApeArrayFlags flags;

    flags.pool = 0;
    flags.options = 0;
    unk_00 = 0;
    unk_0C = elementSize;
    unk_04 = 0;
    unk_06 = 0;
    unk_08 = flags;
    unk_10 = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(this, count, 0, 0);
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

inline OrientedState::OrientedState() : unk_5C(0.0f, 0.0f, 0.0f, 1.0f)
{
}

inline Config18A::Config18A() : unk_00(4, 4)
{
}

inline MobyGlow::MobyGlow()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = _vt$8MobyGlow;
    unk_18 = 0;
    unk_1C = 0;
}

inline Teleport::Teleport()
{
    unk_00 = 0;
    unk_04 = 0;
    unk_08 = _vt$8Teleport;
    unk_1C = 0;
}

struct ContagiousChargeType_ : EffectType {
    ContagiousChargeType_() { vtable = _vt$20ContagiousChargeType; }
};

struct ElectricEffect : EffectType {
    ElectricEffect() { vtable = _vt$14ElectricEffect; }
};

struct FistStreakType_ : EffectType {
    FistStreakType_() { vtable = _vt$14FistStreakType; }
};

struct FloatUpTextType_ : EffectType {
    FloatUpTextType_() { vtable = _vt$15FloatUpTextType; }
};

struct LightningStormType_ : EffectType {
    LightningStormType_() { vtable = _vt$18LightningStormType; }
};

struct LightningTreeType_ : EffectType {
    LightningTreeType_() { vtable = _vt$17LightningTreeType; }
};

struct MobyColorAndFlashEffect : EffectType {
    MobyColorAndFlashEffect() { vtable = _vt$23MobyColorAndFlashEffect; }
};

struct MobyFlameType_ : EffectType {
    MobyFlameType_() { vtable = _vt$13MobyFlameType; }
};

struct MobyGlowType : EffectType {
    MobyGlowType() { vtable = _vt$12MobyGlowType; }
};

struct MobyShockedType_ : EffectType {
    MobyShockedType_() { vtable = _vt$15MobyShockedType; }
};

struct PunchCard : EffectType {
    int unk_08[3];
    float unk_14[3];
    int unk_20;
    float unk_24;
    float unk_28;
    int unk_2C;

    PunchCard() { vtable = _vt$9PunchCard; }
};

struct StaticTrailType_ : EffectType {
    StaticTrailType_() { vtable = _vt$15StaticTrailType; }
};

struct TangleGrowthType_ : EffectType {
    TangleGrowthType_() { vtable = _vt$16TangleGrowthType; }
};

struct TeleportType_ : EffectType {
    TeleportType_() { vtable = _vt$12TeleportType; }
};

/* The compiler generates this function for the static objects below; the label
   gives it the name of the unit.  */
static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("func_L19_1670C8");

Vec4 D_L19_003B9430(0.0f, 0.0f, 0.0f, 1.0f);
AngleConst D_L19_003B9440 = {
    sinf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L19_003B9444 = {
    cosf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L19_003B9448 = {
    sinf(0.9f * (1.0f / 25.0f))
};
AngleConst D_L19_003B944C = {
    cosf(0.9f * (1.0f / 25.0f))
};
unsigned int D_L19_003B9450 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int D_L19_003B9454 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
unsigned int D_L19_003B9458 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
AngleConst D_L19_003B945C = {
    sinf(3.0f * (1.0f / 25.0f))
};
AngleConst D_L19_003B9460 = {
    cosf(3.0f * (1.0f / 25.0f))
};
BoltActorGrid g_boltActor;
AngleConst D_L19_003BAF64 = {
    cosf(0.08726647f)
};
AngleConst D_L19_003BAF68 = {
    cosf(0.2617994f)
};
Config18 D_L19_003BAF70 = {
    D_L19_002B9238, 2, 3, 0, cosf(0.15707964f), 0, 0, 1
};
const Config1C D_L19_003BAF88 = {
    2.0f, 10.0f, 15.0f, 5.0f, 1, 1, 1, 1, cosf(0.15707964f)
};
Config24 D_L19_003BAFA8 = {
    (D_L19_003BAF88.unk_08 - 2.0f), 5.0f, (D_L19_003BAF88.unk_14 * 0.5f), 11, 0, {{0.3f}},
    D_L19_002B9238, 1
};
unsigned int g_boltThief_antennaGlow = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 0, 0);
unsigned int g_boltThief_hatchGlow = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 2, 0, 0);
Handle thiefExplosionSound_L19_3BAFD8[1];
Handle thiefExplosionSound_L19_3BAFE0[1];
AngleConst D_L19_003BAFE8 = {
    cosf(0.7853982f)
};
Handle thiefBombSound_L19_3BAFF0;
Handle thiefBulletSound_L19_3BAFF8;
Handle clankFootstepSounds_L19_3BB000[12][6];
Handle clankSounds_L19_3BB240[3];
unsigned int g_Clank_GlowMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle clankShipSounds_L19_3BB260[3];
Handle crateBreakSound_L19_3BB278[1];
Handle ammoCrateBreakSound_L19_3BB280[1];
Handle healthCrateBreakSound_L19_3BB288[1];
Config48 D_L19_003BB290[8] = {
    {
        D_L19_002BA068[0], D_L19_002BA068[1], D_L19_002BA068[2]
    },
    {
        D_L19_002BA0B0[0], D_L19_002BA0B0[1], D_L19_002BA0B0[2]
    },
    {
        D_L19_002BA0F8[0], D_L19_002BA0F8[1], D_L19_002BA0F8[2]
    },
    {
        D_L19_002BA140[0], D_L19_002BA140[1], D_L19_002BA140[2]
    },
    {
        D_L19_002BA188[0], D_L19_002BA188[1], D_L19_002BA188[2]
    },
    {
        D_L19_002BA1D0[0], D_L19_002BA1D0[1], D_L19_002BA1D0[2]
    },
    {
        D_L19_002BA218[0], D_L19_002BA218[1], D_L19_002BA218[2]
    },
    {
        D_L19_002BA260[0], D_L19_002BA260[1], D_L19_002BA260[2]
    }
};
Handle D_L19_003BB4D0[4];
Handle D_L19_003BB4F0;
AngleConst D_L19_003BB4F8 = {
    cosf(0.08726647f)
};
AngleConst D_L19_003BB4FC = {
    cosf(0.34906587f)
};
Handle D_L19_003BB500[1];
AngleConst D_L19_003BB508 = {
    cosf(0.17453294f)
};
Handle D_L19_003BB510[2];
unsigned int D_L19_003BB520[2] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 0, 1, 0, 1, 10, 2),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 0, 1, 0, 1, 10, 2)
};
Handle D_L19_003BB528[1];
unsigned int D_L19_003BB530 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L19_002B8F10);
WhipEmitterConfig D_L19_003BB538 = {
    0.15f, 0.2f, 0.4f, 0.025f, 0.5f, 1.0f, -0.3f, 0.05f, 0.05f, 0.25f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x9BC3A26B, 0x97FF872F, 0, 0x5514DCB3, 3
};
Handle D_L19_003BB5A0;
Handle D_L19_003BB5A8;
Handle D_L19_003BB5B0;
Handle D_L19_003BB5B8;
unsigned int D_L19_003BB5C0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
Handle D_L19_003BB5C8;
Handle G_fountainPenSoundHandle[3];
unsigned int D_L19_003BB5E8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(13, 0, 0, 0, 0, 1, 0, 1, 10, 2);
unsigned int g_holoDisguise_scanline = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
unsigned int g_holoDisguise_groundLight = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
Handle D_L19_003BB5F8[1];
Handle D_L19_003BB600[4];
Handle D_L19_003BB620;
Handle D_L19_003BB628[2];
CharacterAnimConfig D_L19_003BB638[32] = {
    {
        0xECB2A677, 0xECB2A677, 0x1A3F3720, 0x1A3F3720, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.18f,
        cosf(2.3561945f), 0, 3, 5, 0, 0, 7, { {0} }, -1, -1, 7124, 0, 0, 0, 0, 0, 0, 0, 0, 15,
        { {0} }, -1, -1, 7125, 0, 0, 0, 0, 0, 0, 0, 0, 3, { {0} }, -1, 0, 7126, 0, 0, 0, 0, 0, 0,
        0, 0, 3, { {0} }, -1, 2, 7127, 0, 0, 0, 0, 0, 0, 0, 0, 3, { {0} }, -1, 3, 7128, 0, 0, 0,
        0, 0, 0, 0, 0, 3, { {0} }, -1, 1, 7129, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7115, 7122, 7113, 7114,
        7123
    },
    {
        0xB150C270, 0x59E3B0B2, 0xB150C270, 0xFBB8D654, 0xECB2A677, 0x59E3B0B2, 0x1A3F3720,
        0x59E3B0B2, 0, 0, 0, 1, 6, 0.18f, cosf(2.3561945f), 0, 3, 5, 0, 0, 39, { {0} }, -1, -1,
        7141, 0, 0, 0, 0, 0, 0, 0, 0, 3, { {0} }, -1, -1, 7142, 0, 0, 0, 0, 0, 0, 0, 0, 10,
        { {0} }, -1, -1, 7143, 0, 0, 0, 0, 0, 0, 0, 0, 16, { {0} }, -1, -1, 7144, 0, 0, 0, 0, 0,
        0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 7132, 7139, 7130, 7131, 7140
    },
    {
        0x6132FFE8, 0x6132FFE8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 0.12f, cosf(2.3561945f), 6, 13,
        11, 0, 0, 4, { {0} }, -1, -1, 7098, 0, 0, 0, 0, 0, 0, 0, 0, 8, { {0} }, -1, -1, 7099, 0,
        0, 0, 0, 0, 0, 0, 0, 12, { {0} }, -1, -1, 7100, 0, 0, 0, 0, 0, 0, 0, 0, 35, { {0} }, -1,
        -1, 7101, 0, 0, 0, 0, 0, 0, 0, 0, 21, { {0} }, -1, -1, 7102, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7089, 7096, 7087, 7088, 7097
    },
    {
        0xCD7FBFA1, 0xCD7FBFA1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0.12f, cosf(2.3561945f), 8, 11,
        12, 0, 0, 33, { {0} }, -1, -1, 7111, 0, 0, 0, 0, 0, 0, 0, 0, 2, { {0} }, -1, -1, 7109, 0,
        0, 0, 0, 0, 0, 0, 0, 5, { {0} }, -1, -1, 7110, 0, 0, 0, 0, 0, 0, 0, 0, 28, { {0} }, -1,
        -1, 7112, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7105, 7107, 7103, 7104, 7108
    },
    {
        0xDFFC9975, 0xDFFC9975, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 7, 0.12f, cosf(2.3561945f), 5, 6, 6,
        0, 7, 27, { {0} }, 5, -1, 7353, 0, 0, 0, 0, 0, 0, 0, 0, 38, { {0} }, 5, -1, 7354, 0, 0, 0,
        0, 0, 0, 0, 0, 22, { {0} }, 5, -1, 7355, 0, 0, 0, 0, 0, 0, 0, 0, 13, { {0} }, 5, -1, 7356,
        0, 0, 0, 0, 0, 0, 0, 0, 16, { {0} }, 5, -1, 7357, 0, 0, 0, 0, 0, 0, 0, 0, 7, { {0} }, 5,
        -1, 7358, 0, 0, 0, 0, 0, 0, 0, 0, 7, { {0} }, 2, -1, 7359, 0, 0, 0, 0, 0, 0, 0, 0, 38,
        { {0} }, 2, -1, 7360, 0, 0, 0, 0, 0, 0, 0, 0, 7344, 7351, 7342, 7343, 7352
    },
    {
        0xC1455728, 0xC1455728, 0x9B68AAB9, 0x9B68AAB9, 0, 0, 0, 0, 0, 0, 0, 0, 14, 0.12f,
        cosf(2.3561945f), 0, 1, 27, 0, 0, 17, { {0} }, 5, -1, 7164, 0, 0, 0, 0, 0, 0, 0, 0, 2,
        { {0} }, 6, -1, 7165, 0, 0, 0, 0, 0, 0, 0, 0, 20, { {0} }, 1, -1, 7166, 0, 0, 0, 0, 0, 0,
        0, 0, 14, { {0} }, 4, -1, 7167, 0, 0, 0, 0, 0, 0, 0, 0, 17, { {0} }, 3, -1, 7168, 0, 0, 0,
        0, 0, 0, 0, 0, 15, { {0} }, -1, -1, 7169, 0, 0, 0, 0, 0, 0, 0, 0, 16, { {0} }, -1, -1,
        7170, 0, 0, 0, 0, 0, 0, 0, 0, 3, { {0} }, 8, -1, 7171, 0, 0, 0, 0, 0, 0, 0, 0, 7148, 7162,
        7145, 7147, 7163
    },
    {
        0x195FB77F, 0xD3429D42, 0xA5ECBCBA, 0xD3429D42, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.22f,
        cosf(2.3561945f), 0, 12, 8, 0, 0, 1, { {0} }, -1, -1, 7040, 0, 0, 0, 0, 0, 0, 0, 0, 14,
        { {0} }, -1, -1, 7041, 0, 0, 0, 0, 0, 0, 0, 0, 18, { {0} }, -1, -1, 7042, 0, 0, 0, 0, 0,
        0, 0, 0, 10, { {0} }, -1, -1, 7043, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7031, 7038, 7029, 7030, 7039
    },
    {
        0xECB512FB, 0xECB512FB, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 7, 0.2f, cosf(2.3561945f), 0, 11, 8,
        0, 0, 2, { {0} }, -1, -1, 7068, 0, 0, 0, 0, 0, 0, 0, 0, 21, { {0} }, -1, -1, 7069, 0, 0,
        0, 0, 0, 0, 0, 0, 7, { {0} }, -1, -1, 7070, 0, 0, 0, 0, 0, 0, 0, 0, 20, { {0} }, -1, -1,
        7071, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7059, 7066, 7057, 7058, 7067
    },
    {
        0xECB512FB, 0xB2BE971B, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 7, 0.2f, cosf(2.3561945f), 0, 11, 8,
        0, 0, 2, { {0} }, -1, -1, 7083, 0, 0, 0, 0, 0, 0, 0, 0, 21, { {0} }, -1, -1, 7084, 0, 0,
        0, 0, 0, 0, 0, 0, 7, { {0} }, -1, -1, 7085, 0, 0, 0, 0, 0, 0, 0, 0, 20, { {0} }, -1, -1,
        7086, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7074, 7081, 7072, 7073, 7082
    },
    {
        0x0CAD4AF1, 0x0CAD4AF1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.3f, cosf(2.3561945f), 0, 3, 11,
        0, 0, 1, { {0} }, -1, -1, 7336, 0, 0, 0, 0, 0, 0, 0, 0, 21, { {0} }, -1, -1, 7337, 0, 0,
        0, 0, 0, 0, 0, 0, 22, { {0} }, -1, -1, 7338, 0, 0, 0, 0, 0, 0, 0, 0, 6, { {0} }, -1, -1,
        7339, 0, 0, 0, 0, 0, 0, 0, 0, 7, { {0} }, -1, -1, 7340, 0, 0, 0, 0, 0, 0, 0, 0, 20,
        { {0} }, -1, -1, 7341, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7327, 7334, 7325, 7326, 7335
    },
    {
        0x0CAD4AF1, 0x574B54EE, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.3f, cosf(2.3561945f), 0, 3, 11,
        0, 0, 1, { {0} }, -1, -1, 7319, 0, 0, 0, 0, 0, 0, 0, 0, 21, { {0} }, -1, -1, 7320, 0, 0,
        0, 0, 0, 0, 0, 0, 22, { {0} }, -1, -1, 7321, 0, 0, 0, 0, 0, 0, 0, 0, 6, { {0} }, -1, -1,
        7322, 0, 0, 0, 0, 0, 0, 0, 0, 7, { {0} }, -1, -1, 7323, 0, 0, 0, 0, 0, 0, 0, 0, 20,
        { {0} }, -1, -1, 7324, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7310, 7317, 7308, 7309, 7318
    },
    {
        0xFB530059, 0xC82368F0, 0, 0, 0, 0, 0, 0, 0, 0, 0.2f, 1, 3, 0.3f, cosf(1.5707964f), 0, 1,
        1, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 7221, 7228, 7219, 7220, 7229
    },
    {
        0xFB530059, 0x3541918A, 0, 0, 0, 0, 0, 0, 0, 0, 0.2f, 1, 3, 0.3f, cosf(1.5707964f), 0, 1,
        1, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 7232, 7239, 7230, 7231, 7240
    },
    {
        0x49D8EF0F, 0x49D8EF0F, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 0.2f, cosf(2.3561945f), 3, 12,
        8, 0, 0, 2, { {0} }, -1, -1, 7215, 0, 0, 0, 0, 0, 0, 0, 0, 16, { {0} }, -1, -1, 7216, 0,
        0, 0, 0, 0, 0, 0, 0, 9, { {0} }, -1, -1, 7217, 0, 0, 0, 0, 0, 0, 0, 0, 25, { {0} }, -1,
        -1, 7218, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7205, 7212, 7203, 7204, 7214
    },
    {
        0x5C069615, 0x5C069615, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.22f, cosf(2.3561945f), 0, 14,
        8, 0, 0, 1, { {0} }, -1, -1, 7183, 0, 0, 0, 0, 0, 0, 0, 0, 14, { {0} }, -1, -1, 7184, 0,
        0, 0, 0, 0, 0, 0, 0, 18, { {0} }, -1, -1, 7185, 0, 0, 0, 0, 0, 0, 0, 0, 10, { {0} }, -1,
        -1, 7186, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7174, 7181, 7172, 7173, 7182
    },
    {
        0x5C069615, 0x027194C1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.22f, cosf(2.3561945f), 0, 14,
        8, 0, 0, 1, { {0} }, -1, -1, 7199, 0, 0, 0, 0, 0, 0, 0, 0, 14, { {0} }, -1, -1, 7200, 0,
        0, 0, 0, 0, 0, 0, 0, 18, { {0} }, -1, -1, 7201, 0, 0, 0, 0, 0, 0, 0, 0, 10, { {0} }, -1,
        -1, 7202, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7189, 7197, 7187, 7188, 7198
    },
    {
        0x9FBB73F4, 0x7DEB7190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 22, { {0} },
        -1, -1, 7388, 0, 0, 0, 0, 0, 0, 0, 0, 31, { {0} }, -1, -1, 7389, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, -1, -1, 7390, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 7386, 7386, 7384, 7385, 7387
    },
    {
        0xF29C4C65, 0xF29C4C65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 18, 0.15f, cosf(2.3561945f), 0, 2,
        6, 0, 0, 10, { {0} }, -1, -1, 7025, 0, 0, 0, 0, 0, 0, 0, 0, 3, { {0} }, -1, -1, 7027, 0,
        0, 0, 0, 0, 0, 0, 0, 28, { {0} }, -1, -1, 7026, 0, 0, 0, 0, 0, 0, 0, 0, 17, { {0} }, -1,
        -1, 7028, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} },
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7015, 7023, 7013, 7014, 7024
    },
    {
        0xCE54959E, 0xCE54959E, 0x88D45F7B, 0x88D45F7B, 0, 0, 0, 0, 0, 0, 0, 1, 19, 0.15f,
        cosf(2.3561945f), 0, 2, 3, 0, 0, 29, { {0} }, -1, -1, 7365, 0, 0, 0, 0, 0, 0, 0, 0, 21,
        { {0.1f, 0, 0} }, -1, -1, 7366, 0, 0, 0, 0, 0, 0, 0, 0, 19, { {0} }, -1, -1, 7367, 0, 0,
        0, 0, 0, 0, 0, 0, 14, { {0} }, -1, -1, 7368, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7363, 7363, 7361,
        7362, 7364
    },
    {
        0x24446D92, 0x09E658AD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 19, 0.22f, cosf(2.3561945f), 0, 3,
        3, 0, 0, 21, { {0} }, -1, -1, 7380, 0, 0, 0, 0, 0, 0, 0, 0, 25, { {0} }, -1, -1, 7381, 0,
        0, 0, 0, 0, 0, 0, 0, 7, { {0} }, -1, -1, 7382, 0, 0, 0, 0, 0, 0, 0, 0, 6, { {0} }, -1, -1,
        7383, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7371, 7378, 7369, 7370, 7379
    },
    {
        0xD1054DAD, 0xD1054DAD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, { {0} },
        -1, -1, 7293, 0, 0, 0, 0, 0, 0, 0, 0, 5, { {0} }, -1, -1, 7294, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7284, 7291, 7282, 7283, 7292
    },
    {
        0xFD30C5D1, 0xFD30C5D1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, { {0} },
        -1, -1, 7267, 0, 0, 0, 0, 0, 0, 0, 0, 5, { {0} }, -1, -1, 7268, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7258, 7265, 7256, 7257, 7266
    },
    {
        0x01E87BBD, 0x01E87BBD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, { {0} },
        -1, -1, 7055, 0, 0, 0, 0, 0, 0, 0, 0, 13, { {0} }, -1, -1, 7056, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7046, 7053, 7044, 7045, 7054
    },
    {
        0x19DFD3D4, 0x19DFD3D4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, { {0} },
        -1, -1, 7252, 0, 0, 0, 0, 0, 0, 0, 0, 6, { {0} }, -1, -1, 7253, 0, 0, 0, 0, 0, 0, 0, 0, 3,
        { {0} }, -1, -1, 7254, 0, 0, 0, 0, 0, 0, 0, 0, 5, { {0} }, -1, -1, 7255, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 7243, 7250, 7241, 7242, 7251
    },
    {
        0x9EEF046C, 0x9EEF046C, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 21, { {0} },
        -1, -1, 7440, 0, 0, 0, 0, 0, 0, 0, 0, 33, { {0} }, -1, -1, 7441, 0, 0, 0, 0, 0, 0, 0, 0,
        2, { {0} }, -1, -1, 7442, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 7438, 7438, 7436, 7437, 7439
    },
    {
        0x6857DB98, 0x6857DB98, 0xD3BB32C0, 0xD3BB32C0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 7434, 7434, 7432, 7433, 7435
    },
    {
        0x87610D90, 0x87610D90, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, { {0} },
        -1, -1, 7422, 0, 0, 0, 0, 0, 0, 0, 0, 12, { {0} }, -1, -1, 7423, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7425, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 7420, 7420, 7418, 7419, 7421
    },
    {
        0x6FE027BD, 0x6FE027BD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, { {0} },
        -1, -1, 7430, 0, 0, 0, 0, 0, 0, 0, 0, 9, { {0} }, -1, -1, 7431, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7428, 7428, 7426, 7427, 7429
    },
    {
        0xDD406F08, 0xDD406F08, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11, { {0} },
        -1, -1, 7413, 0, 0, 0, 0, 0, 0, 0, 0, 24, { {0} }, -1, -1, 7414, 0, 0, 0, 0, 0, 0, 0, 0,
        4, { {0} }, -1, -1, 7415, 0, 0, 0, 0, 0, 0, 0, 0, 35, { {0} }, -1, -1, 7416, 0, 0, 0, 0,
        0, 0, 0, 0, 53, { {0} }, -1, -1, 7417, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 7411, 7411, 7409, 7410, 7412
    },
    {
        0x8FC03FBE, 0x8FC03FBE, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 25, { {0} },
        -1, -1, 7404, 0, 0, 0, 0, 0, 0, 0, 0, 38, { {0} }, -1, -1, 7406, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7407, 0, 0, 0, 0, 0, 0, 0, 0, 16, { {0} }, -1, -1, 7408, 0, 0, 0, 0,
        0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 7402, 7402, 7400, 7401, 7403
    },
    {
        0x985C7186, 0x985C7186, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, { {0} },
        -1, -1, 7395, 0, 0, 0, 0, 0, 0, 0, 0, 17, { {-1.0f, 0.0f, -0.2f} }, -1, -1, 7396, 0, 0, 0,
        0, 0, 0, 0, 0, 14, { {0} }, -1, -1, 7398, 0, 0, 0, 0, 0, 0, 0, 0, 3, { {0} }, -1, -1,
        7399, 0, 0, 0, 0, 0, 0, 0, 0, 31, { {0} }, -1, -1, 7397, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7393, 7393, 7391, 7392, 7394
    },
    {
        0xAC04CC3A, 0xAC04CC3A, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, { {0} },
        -1, -1, 7447, 0, 0, 0, 0, 0, 0, 0, 0, 8, { {0} }, -1, -1, 7448, 0, 0, 0, 0, 0, 0, 0, 0,
        12, { {0} }, -1, -1, 7449, 0, 0, 0, 0, 0, 0, 0, 0, 35, { {0} }, -1, -1, 7450, 0, 0, 0, 0,
        0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, { {0} }, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 7445, 7445, 7443, 7444, 7446
    }
};
Handle D_L19_003BE638[6];
AngleConst D_L19_003BE668 = {
    cosf(2.3561945f)
};
unsigned int g_holoMonocle_reticleMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_holoMonocleMark_material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 1, 1, 0, 1, 10, 0);
Handle D_L19_003BE678;
Handle D_L19_003BE680;
AngleTrigConfig D_L19_003BE688 = {
    sinf(0.34906587f), cosf(0.34906587f), sinf(0.17453294f), cosf(0.17453294f), 0.1f, 1, 0, 1, 1, 1
};
LightningTreeConfig D_L19_003BE6A8[8] = {
    {
        6, 11, Block40(), -0.6108653f, 0.6108653f, 0.05f, 0.05f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
        0xFFFF9999
    },
    {
        6, 11, Block40(), -0.6108653f, 0.6108653f, 0.075f, 0.075f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
        0xFFFF9999
    },
    {
        6, 11, Block40(), -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
        0xFFFF9999
    },
    {
        6, 11, Block40(), -0.6108653f, 0.6108653f, 0.075f, 0.2f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
        0xFFFF5599
    },
    {
        6, 11, Block40(), -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
        0xFFFF9999
    },
    {
        6, 11, Block40(), -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
        0xFFFF9999
    },
    {
        6, 11, Block40(), -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
        0xFFFF9999
    },
    {
        6, 11, Block40(), -0.6108653f, 0.6108653f, 0.075f, 0.1f, 2, 3, 4, 4, 0.04f, 0.01f, 0.01f,
        0xFFFF9999
    }
};
LightningTreeConfig D_L19_003BEA68[8] = {
    {
        1, 3, Block40(), D_L19_002B8F28, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L19_002B8F28, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L19_002B8F28, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L19_002B8F28, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFF5599FF
    },
    {
        1, 3, Block40(), D_L19_002B8F28, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L19_002B8F28, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L19_002B8F28, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L19_002B8F28, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    }
};
LightningTreeConfig D_L19_003BEE28 = {
    1, 1, Block40(), -0.2617994f, 0.2617994f, 1.25f, 1.5f, 3, 3, 4, 4, 0.1f, 0.02f, 0.02f, 0xFFFF9999
};
DirectionEntry D_L19_003BEEA0[6] = {
    {
        0, cosf(1.0471976f), sinf(1.0471976f)
    },
    {
        0, cosf(2.0943952f), sinf(2.0943952f)
    },
    {
        0, cosf(3.1415927f), sinf(3.1415927f)
    },
    {
        0, cosf(4.1887903f), sinf(4.1887903f)
    },
    {
        0, cosf(5.235988f), sinf(5.235988f)
    },
    {
        0, cosf(0.0f), sinf(0.0f)
    }
};
Handle g_lightningUmbrella_SoundHandles[4];
Handle D_L19_003BEF08;
OrientedState D_L19_003BEF10;
Handle D_L19_003BEF80[2];
AngleConst D_L19_003BEF90 = {
    cosf(0.08726647f)
};
Handle g_Lvl07Camera_soundHandle[4];
unsigned int g_Lvl07Camera_GlowMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int g_Lvl07Camera_shadowBottom = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int g_Lvl07Camera_shadowTop = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 1, 10, 2);
Handle D_L19_003BEFC8[1];
Handle D_L19_003BEFD0[1];
OrientedState D_L19_003BEFD8;
Handle D_L19_003BF048[3];
Handle D_L19_003BF060[4];
OrientedState D_L19_003BF080;
Handle D_L19_003BF0F0[1];
OrientedState D_L19_003BF0F8;
unsigned int g_lvl07Pipe_shotSmoke_mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 1, 10, 0);
Handle D_L19_003BF168[1];
Handle D_L19_003BF170[2];
Handle D_L19_003BF180[1];
Handle D_L19_003BF188[1];
Handle D_L19_003BF190[1];
Handle D_L19_003BF198[1];
AngleConst D_L19_003BF1A0 = {
    cosf(1.134464f)
};
GlowRingConfig D_L19_003BF1A8[3] = {
    {
        15.0f, 2.6f, 0.01f, ((D_L19_002787C0[0] & 0xFFFFFF) | 0x66000000),
        (D_L19_002787C0[0] & 0xFFFFFF), 0, 1.25f
    },
    {
        12.0f, 2.4f, 0.01f, ((D_L19_002787C0[1] & 0xFFFFFF) | 0x66000000),
        (D_L19_002787C0[1] & 0xFFFFFF), 0, 1.25f
    },
    {
        9.0f, 2.2f, 0.01f, ((D_L19_002787C0[2] & 0xFFFFFF) | 0x66000000),
        (D_L19_002787C0[2] & 0xFFFFFF), 0, 1.25f
    }
};
Handle D_L19_003BF280[3];
Handle D_L19_003BF298;
Handle D_L19_003BF2A0[11];
unsigned int D_L19_003BF2F8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int D_L19_003BF2FC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(27, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int D_L19_003BF300 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(28, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int D_L19_003BF304 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int D_L19_003BF308 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 1, 1, 0, 1, 10, 2);
Handle D_L19_003BF310[2];
AngleConst D_L19_003BF320 = {
    cosf(0.7853982f)
};
unsigned int g_powAmmoGlow1Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_powAmmoGlow2Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 10, 0);
Handle D_L19_003BF330[1];
Handle D_L19_003BF338;
Handle D_L19_003BF340;
WhipEmitterConfig g_fireWhipEmitDefault = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5, 7
};
unsigned int g_spitfireWhipInner = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle D_L19_003BF3B0[1];
AngleConst D_L19_003BF3B8 = {
    cosf(0.08726647f)
};
Config1CA D_L19_003BF3C0 = {
    2, 9, 0.1f, D_L19_002BC448[6], 4.0f, 4.0f
};
Handle D_L19_003BF3E0[2];
Handle D_L19_003BF3F0[2];
Handle D_L19_003BF400;
Handle D_L19_003BF408[7];
unsigned int D_L19_003BF440 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 0, 0, 0, 1, 10, 2);
Config18A s_pThermOpticObjectsForRender;
unsigned int D_L19_003BF460[6] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0)
};
Float D_L19_003BF478(1.0f);
Handle D_L19_003BF480[6];
unsigned int g_throwTieTether_throwTieIcon = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(13, 0, 0, 0, 0, 1, 0, 1, 10, 2);
unsigned int D_L19_003BF4B8[2] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 0, 1, 0, 1, 10, 2),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 1, 0, 3, 10, 2)
};
Handle D_L19_003BF4C0[1];
unsigned int D_L19_003BF4C8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L19_003BF4CC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
Handle D_L19_003BF4D0;
unsigned int D_L19_003BF4D8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 1, 1, 0, 1, 10, 2);
LightningTreeConfig g_ccLTConfig2 = {
    4, 8, Block40(), D_L19_002B8F28, 0, 1.5f, 2.0f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
};
ContagiousChargeType_ ContagiousChargeType;
ElectricEffect g_electric_for_init;
FistStreakType_ FistStreakType;
FloatUpTextType_ FloatUpTextType;
Handle g_lightningStorm_SoundHandles[2];
LightningTreeConfig g_lsLTConfig2 = {
    4, 8, Block40(), -0.017453292f, 0.017453292f, 3.5f, 4.5f, 3, 3, 3, 4, 0.1f, 0.35f, 0.36f, 0xFFFF9999
};
LightningStormType_ LightningStormType;
LightningTreeType_ LightningTreeType;
MobyColorAndFlashEffect D_L19_003BF610;
MobyFlameType_ MobyFlameType;
MobyGlowType mobyGlowType;
MobyGlow D_L19_003BF628[16];
unsigned int D_L19_003BF828 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 0);
MobyShockedType_ MobyShockedType;
PunchCard D_L19_003BF838;
StaticTrailType_ StaticTrailType;
TangleGrowthType_ TangleGrowthType;
Teleport D_L19_003BF878;
TeleportType_ TeleportType;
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
EffectMaterialSet D_L19_003BFA88[13] = {
    {
        D_L19_00279428, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L19_00279580, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L19_002796D8, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L19_00279830, -1, 0, -1, 0, -1, 0, 237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L19_00279988, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L19_00279830, -1, 0, -1, 0, -1, 0, 238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L19_00279580, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L19_00279AE0, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L19_00279C38, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L19_00279D90, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L19_00279EE8, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L19_0027A040, 75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 3, 6, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        17,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L19_0027A198, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        88,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(12, 0, 0, 1, 1, 1, 0, 7, 10, 2)
    }
};
