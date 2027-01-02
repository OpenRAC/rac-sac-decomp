/* func_L11_171528 -- 40220 bytes.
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
struct Vec4 {
    float x, y, z, w;

    Vec4(float x, float y, float z, float w);
};
struct ApeArrayFlags { unsigned int pool : 8; unsigned int options : 24; };
struct ApeArrayBase {
    void *unk_00;
    short unk_04;
    short unk_06;
    ApeArrayFlags flags;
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
struct ConfigValues {
    int unk_00;
    int unk_04;
};
extern "C" void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int count, void *allocator, int flag);
extern "C" const ConfigValues *HenchbotShared_GetNavToConfigHop__Fv(void);
extern "C" const ConfigValues *HenchbotShared_GetNavToConfigWalk__Fv(void);
extern "C" int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);

struct Block18 {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
};

struct Config48 {
    Block18 unk_00;
    Block18 unk_18;
    Block18 unk_30;
};

struct SoundHandle {
    Handle handle;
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

struct Config0C {
    int unk_00;
    int unk_04;
    float unk_08;
};

struct Config10 {
    const void *unk_00;
    const void *unk_04;
    int unk_08;
    int unk_0C;
};

union Vec3f {
    struct {
        float x;
        float y;
        float z;
    } p;
    float v[3];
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

/* No constructor of its own: the compiler makes one behind the initializer. */
struct ConfigB0 {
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
    SoundHandle unk_44;
    int unk_4C;
    int unk_50;
    SoundHandle unk_54;
    int unk_5C;
    int unk_60;
    int unk_64;
    int unk_68;
    int unk_6C;
    int unk_70;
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

struct Config1A0 {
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
};

struct Config18 {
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
};

struct Config48A {
    Config18 unk_00;
    Config18 unk_18;
    Config18 unk_30;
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

struct ConfigF0 {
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
    SoundHandle unk_44;
    int unk_4C;
    int unk_50;
    SoundHandle unk_54;
    int unk_5C;
    int unk_60;
    int unk_64;
    int unk_68;
    int unk_6C;
    int unk_70;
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

struct Config18A {
    ApeArrayBase unk_00;
    int unk_14;

    Config18A();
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

struct Config0CA {
    int unk_00;
    const void *unk_04;
    float unk_08;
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

extern "C" Block18 D_L11_002C4C38[];
extern "C" Block18 D_L11_002C4C80[];
extern "C" Block18 D_L11_002C4CC8[];
extern "C" Block18 D_L11_002C4D10[];
extern "C" Block18 D_L11_002C4D58[];
extern "C" Block18 D_L11_002C4DA0[];
extern "C" Block18 D_L11_002C4DE8[];
extern "C" Block18 D_L11_002C4E30[];
extern "C" const char D_L11_002C3F48[];
extern "C" const float G_yClampDist;
extern "C" const float D_L11_002C3F60;
extern "C" unsigned short D_L11_00285380;
extern "C" int D_L11_002853E8[];
extern "C" const char D_L11_00285580[];
extern "C" const char D_L11_002C6BB8[];
extern "C" const char D_L11_002855B0[];
extern "C" const char _vt$20ContagiousChargeType[];
extern "C" const char _vt$14FistStreakType[];
extern "C" const char _vt$15FloatUpTextType[];
extern "C" const char _vt$18LightningStormType[];
extern "C" const char _vt$17LightningTreeType[];
extern "C" const char _vt$23MobyColorAndFlashEffect[];
extern "C" const char _vt$13MobyFlameType[];
extern "C" const char _vt$15MobyShockedType[];
extern "C" const char _vt$16TangleGrowthType[];
extern "C" const char _vt$12TeleportType[];
extern "C" const char _vt$9PunchCard[];
extern "C" const float D_L11_002C7C70[];
extern "C" const char _vt$8Teleport[];
extern "C" const char D_L11_002C7D50[];
extern "C" const char D_L11_002C7D80[];
extern "C" const char D_L11_002C8040[];
extern "C" const char D_L11_00285F48[];
extern "C" const char D_L11_00285FE0[];
extern "C" const char D_L11_00286138[];
extern "C" const char D_L11_00286290[];
extern "C" const char D_L11_002863E8[];
extern "C" const char D_L11_00286540[];
extern "C" const char D_L11_00286698[];
extern "C" const char D_L11_002867F0[];
extern "C" const char D_L11_00286948[];
extern "C" const char D_L11_00286AA0[];
extern "C" const char D_L11_00286BF8[];
extern "C" const char D_L11_00286D50[];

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
    this->flags = flags;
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

struct TangleGrowthType_ : EffectType {
    TangleGrowthType_() { vtable = _vt$16TangleGrowthType; }
};

struct TeleportType_ : EffectType {
    TeleportType_() { vtable = _vt$12TeleportType; }
};

/* The compiler generates this function for the static objects below; the label
   gives it the name of the unit.  */
static void __static_initialization_and_destruction_0(int initialize, int priority) __asm__("func_L11_171528");

Vec4 D_L11_003C4130(0.0f, 0.0f, 0.0f, 1.0f);
AngleConst D_L11_003C4140 = {
    sinf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L11_003C4144 = {
    cosf(0.01f * 30.0f * (1.0f / 25.0f))
};
AngleConst D_L11_003C4148 = {
    sinf(0.9f * (1.0f / 25.0f))
};
AngleConst D_L11_003C414C = {
    cosf(0.9f * (1.0f / 25.0f))
};
unsigned int D_L11_003C4150 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 1, 1, 1, 0, 3, 10, 2);
unsigned int D_L11_003C4154 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 9, 2);
unsigned int D_L11_003C4158 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(18, -1, 0, 0, 0, 1, 0, 3, 10, 2);
AngleConst D_L11_003C415C = {
    sinf(3.0f * (1.0f / 25.0f))
};
AngleConst D_L11_003C4160 = {
    cosf(3.0f * (1.0f / 25.0f))
};
BoltActorGrid g_boltActor;
Handle D_L11_003C5C68[12][6];
Handle D_L11_003C5EA8[3];
unsigned int g_Clank_GlowMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle D_L11_003C5EC8[1];
Handle D_L11_003C5ED0[1];
Config48 D_L11_003C5ED8[8] = {
    {
        D_L11_002C4C38[0], D_L11_002C4C38[1], D_L11_002C4C38[2]
    },
    {
        D_L11_002C4C80[0], D_L11_002C4C80[1], D_L11_002C4C80[2]
    },
    {
        D_L11_002C4CC8[0], D_L11_002C4CC8[1], D_L11_002C4CC8[2]
    },
    {
        D_L11_002C4D10[0], D_L11_002C4D10[1], D_L11_002C4D10[2]
    },
    {
        D_L11_002C4D58[0], D_L11_002C4D58[1], D_L11_002C4D58[2]
    },
    {
        D_L11_002C4DA0[0], D_L11_002C4DA0[1], D_L11_002C4DA0[2]
    },
    {
        D_L11_002C4DE8[0], D_L11_002C4DE8[1], D_L11_002C4DE8[2]
    },
    {
        D_L11_002C4E30[0], D_L11_002C4E30[1], D_L11_002C4E30[2]
    }
};
Handle D_L11_003C6118[4];
Handle D_L11_003C6138;
unsigned int D_L11_003C6140 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L11_002C3F48);
WhipEmitterConfig D_L11_003C6148 = {
    0.15f, 0.2f, 0.4f, 0.025f, 0.5f, 1.0f, -0.3f, 0.05f, 0.05f, 0.25f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x9BC3A26B, 0x97FF872F, 0, 0x5514DCB3, 3
};
Handle D_L11_003C61B0;
Handle D_L11_003C61B8;
Handle D_L11_003C61C0;
Handle D_L11_003C61C8;
unsigned int D_L11_003C61D0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
Handle D_L11_003C61D8;
Handle G_fountainPenSoundHandle[3];
unsigned int D_L11_003C61F8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(13, 0, 0, 0, 0, 1, 0, 1, 10, 2);
AngleConst D_L11_003C61FC = {
    cosf(0.7853982f)
};
Handle g_hellaCarrier_soundHandles[1];
Handle D_L11_003C6208[1];
Handle D_L11_003C6210[2];
Config0C D_L11_003C6220 = {
    4, HenchbotShared_GetNavToConfigHop__Fv()->unk_04, G_yClampDist
};
Config10 D_L11_003C6230 = {
    HenchbotShared_GetNavToConfigWalk__Fv(), &D_L11_003C6220
};
Handle D_L11_003C6240[4];
Handle D_L11_003C6260;
CharacterAnimConfig D_L11_003C6268[32] = {
    {
        0xECB2A677, 0xECB2A677, 0x1A3F3720, 0x1A3F3720, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.18f, cosf(2.3561945f), 0, 3, 5, 0, 0,
        7, { {0} }, -1, -1, 7124, 0, 0, 0, 0, 0, 0, 0, 0,
        15, { {0} }, -1, -1, 7125, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, -1, 0, 7126, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, -1, 2, 7127, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, -1, 3, 7128, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, -1, 1, 7129, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7115, 7122, 7113, 7114, 7123
    },
    {
        0xB150C270, 0x59E3B0B2, 0xB150C270, 0xFBB8D654, 0xECB2A677, 0x59E3B0B2, 0x1A3F3720, 0x59E3B0B2, 0, 0, 0, 1, 6, 0.18f, cosf(2.3561945f), 0, 3, 5, 0, 0,
        39, { {0} }, -1, -1, 7141, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, -1, -1, 7142, 0, 0, 0, 0, 0, 0, 0, 0,
        10, { {0} }, -1, -1, 7143, 0, 0, 0, 0, 0, 0, 0, 0,
        16, { {0} }, -1, -1, 7144, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7132, 7139, 7130, 7131, 7140
    },
    {
        0x6132FFE8, 0x6132FFE8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 0.12f, cosf(2.3561945f), 6, 13, 11, 0, 0,
        4, { {0} }, -1, -1, 7098, 0, 0, 0, 0, 0, 0, 0, 0,
        8, { {0} }, -1, -1, 7099, 0, 0, 0, 0, 0, 0, 0, 0,
        12, { {0} }, -1, -1, 7100, 0, 0, 0, 0, 0, 0, 0, 0,
        35, { {0} }, -1, -1, 7101, 0, 0, 0, 0, 0, 0, 0, 0,
        21, { {0} }, -1, -1, 7102, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7089, 7096, 7087, 7088, 7097
    },
    {
        0xCD7FBFA1, 0xCD7FBFA1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0.12f, cosf(2.3561945f), 8, 11, 12, 0, 0,
        33, { {0} }, -1, -1, 7111, 0, 0, 0, 0, 0, 0, 0, 0,
        2, { {0} }, -1, -1, 7109, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7110, 0, 0, 0, 0, 0, 0, 0, 0,
        28, { {0} }, -1, -1, 7112, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7105, 7107, 7103, 7104, 7108
    },
    {
        0xDFFC9975, 0xDFFC9975, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 7, 0.12f, cosf(2.3561945f), 5, 6, 6, 0, 7,
        27, { {0} }, 5, -1, 7353, 0, 0, 0, 0, 0, 0, 0, 0,
        38, { {0} }, 5, -1, 7354, 0, 0, 0, 0, 0, 0, 0, 0,
        22, { {0} }, 5, -1, 7355, 0, 0, 0, 0, 0, 0, 0, 0,
        13, { {0} }, 5, -1, 7356, 0, 0, 0, 0, 0, 0, 0, 0,
        16, { {0} }, 5, -1, 7357, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, 5, -1, 7358, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, 2, -1, 7359, 0, 0, 0, 0, 0, 0, 0, 0,
        38, { {0} }, 2, -1, 7360, 0, 0, 0, 0, 0, 0, 0, 0,
        7344, 7351, 7342, 7343, 7352
    },
    {
        0xC1455728, 0xC1455728, 0x9B68AAB9, 0x9B68AAB9, 0, 0, 0, 0, 0, 0, 0, 0, 14, 0.12f, cosf(2.3561945f), 0, 1, 27, 0, 0,
        17, { {0} }, 5, -1, 7164, 0, 0, 0, 0, 0, 0, 0, 0,
        2, { {0} }, 6, -1, 7165, 0, 0, 0, 0, 0, 0, 0, 0,
        20, { {0} }, 1, -1, 7166, 0, 0, 0, 0, 0, 0, 0, 0,
        14, { {0} }, 4, -1, 7167, 0, 0, 0, 0, 0, 0, 0, 0,
        17, { {0} }, 3, -1, 7168, 0, 0, 0, 0, 0, 0, 0, 0,
        15, { {0} }, -1, -1, 7169, 0, 0, 0, 0, 0, 0, 0, 0,
        16, { {0} }, -1, -1, 7170, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, 8, -1, 7171, 0, 0, 0, 0, 0, 0, 0, 0,
        7148, 7162, 7145, 7147, 7163
    },
    {
        0x195FB77F, 0xD3429D42, 0xA5ECBCBA, 0xD3429D42, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.22f, cosf(2.3561945f), 0, 12, 8, 0, 0,
        1, { {0} }, -1, -1, 7040, 0, 0, 0, 0, 0, 0, 0, 0,
        14, { {0} }, -1, -1, 7041, 0, 0, 0, 0, 0, 0, 0, 0,
        18, { {0} }, -1, -1, 7042, 0, 0, 0, 0, 0, 0, 0, 0,
        10, { {0} }, -1, -1, 7043, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7031, 7038, 7029, 7030, 7039
    },
    {
        0xECB512FB, 0xECB512FB, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 7, 0.2f, cosf(2.3561945f), 0, 11, 8, 0, 0,
        2, { {0} }, -1, -1, 7068, 0, 0, 0, 0, 0, 0, 0, 0,
        21, { {0} }, -1, -1, 7069, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, -1, -1, 7070, 0, 0, 0, 0, 0, 0, 0, 0,
        20, { {0} }, -1, -1, 7071, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7059, 7066, 7057, 7058, 7067
    },
    {
        0xECB512FB, 0xB2BE971B, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 7, 0.2f, cosf(2.3561945f), 0, 11, 8, 0, 0,
        2, { {0} }, -1, -1, 7083, 0, 0, 0, 0, 0, 0, 0, 0,
        21, { {0} }, -1, -1, 7084, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, -1, -1, 7085, 0, 0, 0, 0, 0, 0, 0, 0,
        20, { {0} }, -1, -1, 7086, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7074, 7081, 7072, 7073, 7082
    },
    {
        0x0CAD4AF1, 0x0CAD4AF1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.3f, cosf(2.3561945f), 0, 3, 11, 0, 0,
        1, { {0} }, -1, -1, 7336, 0, 0, 0, 0, 0, 0, 0, 0,
        21, { {0} }, -1, -1, 7337, 0, 0, 0, 0, 0, 0, 0, 0,
        22, { {0} }, -1, -1, 7338, 0, 0, 0, 0, 0, 0, 0, 0,
        6, { {0} }, -1, -1, 7339, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, -1, -1, 7340, 0, 0, 0, 0, 0, 0, 0, 0,
        20, { {0} }, -1, -1, 7341, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7327, 7334, 7325, 7326, 7335
    },
    {
        0x0CAD4AF1, 0x574B54EE, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.3f, cosf(2.3561945f), 0, 3, 11, 0, 0,
        1, { {0} }, -1, -1, 7319, 0, 0, 0, 0, 0, 0, 0, 0,
        21, { {0} }, -1, -1, 7320, 0, 0, 0, 0, 0, 0, 0, 0,
        22, { {0} }, -1, -1, 7321, 0, 0, 0, 0, 0, 0, 0, 0,
        6, { {0} }, -1, -1, 7322, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, -1, -1, 7323, 0, 0, 0, 0, 0, 0, 0, 0,
        20, { {0} }, -1, -1, 7324, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7310, 7317, 7308, 7309, 7318
    },
    {
        0xFB530059, 0xC82368F0, 0, 0, 0, 0, 0, 0, 0, 0, 0.2f, 1, 3, 0.3f, cosf(1.5707964f), 0, 1, 1, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7221, 7228, 7219, 7220, 7229
    },
    {
        0xFB530059, 0x3541918A, 0, 0, 0, 0, 0, 0, 0, 0, 0.2f, 1, 3, 0.3f, cosf(1.5707964f), 0, 1, 1, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7232, 7239, 7230, 7231, 7240
    },
    {
        0x49D8EF0F, 0x49D8EF0F, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 0.2f, cosf(2.3561945f), 3, 12, 8, 0, 0,
        2, { {0} }, -1, -1, 7215, 0, 0, 0, 0, 0, 0, 0, 0,
        16, { {0} }, -1, -1, 7216, 0, 0, 0, 0, 0, 0, 0, 0,
        9, { {0} }, -1, -1, 7217, 0, 0, 0, 0, 0, 0, 0, 0,
        25, { {0} }, -1, -1, 7218, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7205, 7212, 7203, 7204, 7214
    },
    {
        0x5C069615, 0x5C069615, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.22f, cosf(2.3561945f), 0, 14, 8, 0, 0,
        1, { {0} }, -1, -1, 7183, 0, 0, 0, 0, 0, 0, 0, 0,
        14, { {0} }, -1, -1, 7184, 0, 0, 0, 0, 0, 0, 0, 0,
        18, { {0} }, -1, -1, 7185, 0, 0, 0, 0, 0, 0, 0, 0,
        10, { {0} }, -1, -1, 7186, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7174, 7181, 7172, 7173, 7182
    },
    {
        0x5C069615, 0x027194C1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 0.22f, cosf(2.3561945f), 0, 14, 8, 0, 0,
        1, { {0} }, -1, -1, 7199, 0, 0, 0, 0, 0, 0, 0, 0,
        14, { {0} }, -1, -1, 7200, 0, 0, 0, 0, 0, 0, 0, 0,
        18, { {0} }, -1, -1, 7201, 0, 0, 0, 0, 0, 0, 0, 0,
        10, { {0} }, -1, -1, 7202, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7189, 7197, 7187, 7188, 7198
    },
    {
        0x9FBB73F4, 0x7DEB7190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        22, { {0} }, -1, -1, 7388, 0, 0, 0, 0, 0, 0, 0, 0,
        31, { {0} }, -1, -1, 7389, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, -1, -1, 7390, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7386, 7386, 7384, 7385, 7387
    },
    {
        0xF29C4C65, 0xF29C4C65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 18, 0.15f, cosf(2.3561945f), 0, 2, 6, 0, 0,
        10, { {0} }, -1, -1, 7025, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, -1, -1, 7027, 0, 0, 0, 0, 0, 0, 0, 0,
        28, { {0} }, -1, -1, 7026, 0, 0, 0, 0, 0, 0, 0, 0,
        17, { {0} }, -1, -1, 7028, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7015, 7023, 7013, 7014, 7024
    },
    {
        0xCE54959E, 0xCE54959E, 0x88D45F7B, 0x88D45F7B, 0, 0, 0, 0, 0, 0, 0, 1, 19, 0.15f, cosf(2.3561945f), 0, 2, 3, 0, 0,
        29, { {0} }, -1, -1, 7365, 0, 0, 0, 0, 0, 0, 0, 0,
        21, { {0.1f, 0, 0} }, -1, -1, 7366, 0, 0, 0, 0, 0, 0, 0, 0,
        19, { {0} }, -1, -1, 7367, 0, 0, 0, 0, 0, 0, 0, 0,
        14, { {0} }, -1, -1, 7368, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7363, 7363, 7361, 7362, 7364
    },
    {
        0x24446D92, 0x09E658AD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 19, 0.22f, cosf(2.3561945f), 0, 3, 3, 0, 0,
        21, { {0} }, -1, -1, 7380, 0, 0, 0, 0, 0, 0, 0, 0,
        25, { {0} }, -1, -1, 7381, 0, 0, 0, 0, 0, 0, 0, 0,
        7, { {0} }, -1, -1, 7382, 0, 0, 0, 0, 0, 0, 0, 0,
        6, { {0} }, -1, -1, 7383, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7371, 7378, 7369, 7370, 7379
    },
    {
        0xD1054DAD, 0xD1054DAD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        2, { {0} }, -1, -1, 7293, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7294, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7284, 7291, 7282, 7283, 7292
    },
    {
        0xFD30C5D1, 0xFD30C5D1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        2, { {0} }, -1, -1, 7267, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7268, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7258, 7265, 7256, 7257, 7266
    },
    {
        0x01E87BBD, 0x01E87BBD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        16, { {0} }, -1, -1, 7055, 0, 0, 0, 0, 0, 0, 0, 0,
        13, { {0} }, -1, -1, 7056, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7046, 7053, 7044, 7045, 7054
    },
    {
        0x19DFD3D4, 0x19DFD3D4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        1, { {0} }, -1, -1, 7252, 0, 0, 0, 0, 0, 0, 0, 0,
        6, { {0} }, -1, -1, 7253, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, -1, -1, 7254, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7255, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7243, 7250, 7241, 7242, 7251
    },
    {
        0x9EEF046C, 0x9EEF046C, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        21, { {0} }, -1, -1, 7440, 0, 0, 0, 0, 0, 0, 0, 0,
        33, { {0} }, -1, -1, 7441, 0, 0, 0, 0, 0, 0, 0, 0,
        2, { {0} }, -1, -1, 7442, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7438, 7438, 7436, 7437, 7439
    },
    {
        0x6857DB98, 0x6857DB98, 0xD3BB32C0, 0xD3BB32C0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7434, 7434, 7432, 7433, 7435
    },
    {
        0x87610D90, 0x87610D90, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        8, { {0} }, -1, -1, 7422, 0, 0, 0, 0, 0, 0, 0, 0,
        12, { {0} }, -1, -1, 7423, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7425, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7420, 7420, 7418, 7419, 7421
    },
    {
        0x6FE027BD, 0x6FE027BD, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        1, { {0} }, -1, -1, 7430, 0, 0, 0, 0, 0, 0, 0, 0,
        9, { {0} }, -1, -1, 7431, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7428, 7428, 7426, 7427, 7429
    },
    {
        0xDD406F08, 0xDD406F08, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        11, { {0} }, -1, -1, 7413, 0, 0, 0, 0, 0, 0, 0, 0,
        24, { {0} }, -1, -1, 7414, 0, 0, 0, 0, 0, 0, 0, 0,
        4, { {0} }, -1, -1, 7415, 0, 0, 0, 0, 0, 0, 0, 0,
        35, { {0} }, -1, -1, 7416, 0, 0, 0, 0, 0, 0, 0, 0,
        53, { {0} }, -1, -1, 7417, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7411, 7411, 7409, 7410, 7412
    },
    {
        0x8FC03FBE, 0x8FC03FBE, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        25, { {0} }, -1, -1, 7404, 0, 0, 0, 0, 0, 0, 0, 0,
        38, { {0} }, -1, -1, 7406, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7407, 0, 0, 0, 0, 0, 0, 0, 0,
        16, { {0} }, -1, -1, 7408, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7402, 7402, 7400, 7401, 7403
    },
    {
        0x985C7186, 0x985C7186, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        5, { {0} }, -1, -1, 7395, 0, 0, 0, 0, 0, 0, 0, 0,
        17, { {-1.0f, 0, -0.2f} }, -1, -1, 7396, 0, 0, 0, 0, 0, 0, 0, 0,
        14, { {0} }, -1, -1, 7398, 0, 0, 0, 0, 0, 0, 0, 0,
        3, { {0} }, -1, -1, 7399, 0, 0, 0, 0, 0, 0, 0, 0,
        31, { {0} }, -1, -1, 7397, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7393, 7393, 7391, 7392, 7394
    },
    {
        0xAC04CC3A, 0xAC04CC3A, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        4, { {0} }, -1, -1, 7447, 0, 0, 0, 0, 0, 0, 0, 0,
        8, { {0} }, -1, -1, 7448, 0, 0, 0, 0, 0, 0, 0, 0,
        12, { {0} }, -1, -1, 7449, 0, 0, 0, 0, 0, 0, 0, 0,
        35, { {0} }, -1, -1, 7450, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, { {0} }, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        7445, 7445, 7443, 7444, 7446
    }
};
Handle D_L11_003C9268[6];
AngleConst D_L11_003C9298 = {
    cosf(2.3561945f)
};
unsigned int g_holoMonocle_reticleMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_holoMonocleMark_material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 1, 1, 1, 0, 1, 10, 0);
Handle D_L11_003C92A8[3];
unsigned int g_jcMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 1, 6, 0);
Handle D_L11_003C92C8[3];
Handle D_L11_003C92E0[3];
Handle D_L11_003C92F8[2];
ConfigB0 D_L11_003C9308 = {
    60.0f * (1.0f / 25.0f), 150.0f, 2.5f, 4, 7.6f, 4, 1, 1, 16488, 0, 1, 6.0f, 12.0f, 0, 0, 0, 0,
    SoundHandle(), 0, 0, SoundHandle(), 0, 0, 0, 0, 0, 0, 19, 0, 0, 298,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 5, 10, 2),
    0xFFFFFFFF, 0.8f, 100, 256,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 2, 6, 0),
    0.15f, 0.8f, 0.8f, 0xFFFFFFFF
};
AngleTrigConfig D_L11_003C93B8 = {
    sinf(0.34906587f), cosf(0.34906587f), sinf(0.17453294f), cosf(0.17453294f), 0.1f, 1, 0, 1, 1, 1
};
LightningTreeConfig D_L11_003C93D8[8] = {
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
LightningTreeConfig D_L11_003C9798[8] = {
    {
        1, 3, Block40(), D_L11_002C3F60, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L11_002C3F60, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L11_002C3F60, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L11_002C3F60, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFF5599FF
    },
    {
        1, 3, Block40(), D_L11_002C3F60, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L11_002C3F60, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L11_002C3F60, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    },
    {
        1, 3, Block40(), D_L11_002C3F60, 0, 3.5f, 4.5f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
    }
};
LightningTreeConfig D_L11_003C9B58 = {
    1, 1, Block40(), -0.2617994f, 0.2617994f, 1.25f, 1.5f, 3, 3, 4, 4, 0.1f, 0.02f, 0.02f, 0xFFFF9999
};
DirectionEntry D_L11_003C9BD0[6] = {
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
Handle D_L11_003C9C38;
Config1A0 D_L11_003C9C40[3] = {
    {
        268,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 3, 6, 0),
        0.2f, 0, 0.7f, 0, 1.5707964f * (1.0f / 25.0f), 2.0943952f * (1.0f / 25.0f), 0.05f, 0.1f,
        8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 25.132742f * (1.0f / 25.0f), 0.1f, 0.2f, 0.75f,
        0x40000000, 0x80000000, 0x40008000, 0x80008000, 0x00FFFFFF, 0, 0, 0, 0,
        -8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 12.566371f * (1.0f / 25.0f), 0.2f, 0.4f, 0.75f, 0,
        0x40000000, 32768, 0x40008000, 0x00FF8080, 0, 0, 0, 0, 296,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 3, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.5f, 0.6f, 3.0f / 30.0f * 25.0f, 4.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.8f, 0.9f, 0x66FFFFFF, 0, 0, 289,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.3f, 0.5f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.4f, 0.9f, 0x66667744
    },
    {
        268,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
        0.2f, 0, 0.7f, 0, 1.5707964f * (1.0f / 25.0f), 2.0943952f * (1.0f / 25.0f), 0.05f, 0.1f,
        8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 25.132742f * (1.0f / 25.0f), 0.1f, 0.2f, 0.75f,
        0x40000000, 0x80000000, 0x40008000, 0x80008000, 0x00FFFFFF, 0, 0, 0, 0,
        -8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 12.566371f * (1.0f / 25.0f), 0.2f, 0.4f, 0.75f, 0,
        0x40000000, 32768, 0x40008000, 0x00FF8080, 0, 0, 0, 0, 296,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 3, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.7f, 0.8f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.8f, 0.9f, 0x66FFFFFF, 0, 0, 289,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.5f, 0.6f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.4f, 0.9f, 0x66667744
    },
    {
        268,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
        0.2f, 0, 0.7f, 0, 1.5707964f * (1.0f / 25.0f), 2.0943952f * (1.0f / 25.0f), 0.05f, 0.1f,
        8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 25.132742f * (1.0f / 25.0f), 0.1f, 0.2f, 0.75f,
        0x40000000, 0x80000000, 0x40008000, 0x80008000, 0x00FFFFFF, 0, 0, 0, 0,
        -8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 12.566371f * (1.0f / 25.0f), 0.2f, 0.4f, 0.75f, 0,
        0x40000000, 32768, 0x40008000, 0x00FF8080, 0, 0, 0, 0, 43,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 2, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.8f, 1.0f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.8f, 0.9f, 0x66FFFFFF, 0, 0, 289,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.8f, 1.0f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.4f, 0.9f, 0x66667744
    }
};
Handle D_L11_003CA120[4];
Config1A0 D_L11_003CA140[3] = {
    {
        268,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 3, 6, 0),
        0.2f, 0, 0.7f, 0, 1.5707964f * (1.0f / 25.0f), 2.0943952f * (1.0f / 25.0f), 0.05f, 0.1f,
        8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 25.132742f * (1.0f / 25.0f), 0.1f, 0.2f, 0.75f,
        0x40000000, 0x80000000, 0x40008000, 0x80008000, 0x00FFFFFF, 0, 0, 0, 0,
        -8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 12.566371f * (1.0f / 25.0f), 0.2f, 0.4f, 0.75f, 0,
        0x40000000, 32768, 0x40008000, 0x00FF8080, 0, 0, 0, 0, 296,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 3, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.5f, 0.6f, 3.0f / 30.0f * 25.0f, 4.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.8f, 0.9f, 0x66FFFFFF, 0, 0, 289,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.3f, 0.5f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.4f, 0.9f, 0x66667744
    },
    {
        268,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
        0.2f, 0, 0.7f, 0, 1.5707964f * (1.0f / 25.0f), 2.0943952f * (1.0f / 25.0f), 0.05f, 0.1f,
        8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 25.132742f * (1.0f / 25.0f), 0.1f, 0.2f, 0.75f,
        0x40000000, 0x80000000, 0x40008000, 0x80008000, 0x00FFFFFF, 0, 0, 0, 0,
        -8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 12.566371f * (1.0f / 25.0f), 0.2f, 0.4f, 0.75f, 0,
        0x40000000, 32768, 0x40008000, 0x00FF8080, 0, 0, 0, 0, 296,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 3, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.7f, 0.8f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.8f, 0.9f, 0x66FFFFFF, 0, 0, 289,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.5f, 0.6f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.4f, 0.9f, 0x66667744
    },
    {
        268,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
        0.2f, 0, 0.7f, 0, 1.5707964f * (1.0f / 25.0f), 2.0943952f * (1.0f / 25.0f), 0.05f, 0.1f,
        8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 25.132742f * (1.0f / 25.0f), 0.1f, 0.2f, 0.75f,
        0x40000000, 0x80000000, 0x40008000, 0x80008000, 0x00FFFFFF, 0, 0, 0, 0,
        -8.3775810f * (1.0f / 25.0f), 1.0f, 1.0f, 12.566371f * (1.0f / 25.0f), 0.2f, 0.4f, 0.75f, 0,
        0x40000000, 32768, 0x40008000, 0x00FF8080, 0, 0, 0, 0, 43,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 2, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.8f, 1.0f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.8f, 0.9f, 0x66FFFFFF, 0, 0, 289,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
        22.5f * (1.0f / 25.0f), 90.0f * (1.0f / 25.0f), 0.01f, 0.075f, 0.1f, 4.0f / 30.0f * 25.0f,
        5.0f / 30.0f * 25.0f, 0.04f * 30.0f * (1.0f / 25.0f), 1.5f * (1.0f / 25.0f), 0, 0, 0, 0,
        0.05f, 0.8f, 1.0f, 5.0f / 30.0f * 25.0f, 6.0f / 30.0f * 25.0f, 12.0f * (1.0f / 25.0f),
        18.0f * (1.0f / 25.0f), 0, 0, 0, 0, 0.4f, 0.9f, 0x66667744
    }
};
Handle D_L11_003CA620[4];
Handle D_L11_003CA640[4];
Config18 D_L11_003CA660[8] = {
    {
        0, D_L11_00285380, 0, 0, -1, 0, 0, 0, 17.003f, -6.91571f, -11.27948f
    },
    {
        0, D_L11_00285380, 0, 0, -1, 0, 0, 0, 17.002f, 0.31188f, -10.45498f
    },
    {
        0, D_L11_00285380, 0, 0, -1, 0, 0, 0, 4.88797f, 0.3122f, -10.45374f
    },
    {
        0, D_L11_00285380, 0, 0, -1, 0, 0, 0, 4.88816f, -6.91556f, -11.27934f
    },
    {
        0, D_L11_00285380, 0, 0, -1, 0, 0, 0, 17.003f, -6.91571f, 11.27948f
    },
    {
        0, D_L11_00285380, 0, 0, -1, 0, 0, 0, 17.002f, 0.31188f, 10.45498f
    },
    {
        0, D_L11_00285380, 0, 0, -1, 0, 0, 0, 4.88797f, 0.3122f, 10.45374f
    },
    {
        0, D_L11_00285380, 0, 0, -1, 0, 0, 0, 4.88816f, -6.91556f, 11.27934f
    }
};
Config48A D_L11_003CA720[4] = {
    {
        *(D_L11_003CA660 + 0), *(D_L11_003CA660 + 1), *(D_L11_003CA660 + 3)
    },
    {
        *(D_L11_003CA660 + 1), *(D_L11_003CA660 + 3), *(D_L11_003CA660 + 2)
    },
    {
        *(D_L11_003CA660 + 4), *(D_L11_003CA660 + 5), *(D_L11_003CA660 + 7)
    },
    {
        *(D_L11_003CA660 + 5), *(D_L11_003CA660 + 7), *(D_L11_003CA660 + 6)
    }
};
AngleConst D_L11_003CA840 = {
    cosf(1.134464f)
};
GlowRingConfig D_L11_003CA848[3] = {
    {
        15.0f, 2.6f, 0.01f, ((D_L11_002853E8[0] & 0xFFFFFF) | 0x66000000),
        (D_L11_002853E8[0] & 0xFFFFFF), 0, 1.25f
    },
    {
        12.0f, 2.4f, 0.01f, ((D_L11_002853E8[1] & 0xFFFFFF) | 0x66000000),
        (D_L11_002853E8[1] & 0xFFFFFF), 0, 1.25f
    },
    {
        9.0f, 2.2f, 0.01f, ((D_L11_002853E8[2] & 0xFFFFFF) | 0x66000000),
        (D_L11_002853E8[2] & 0xFFFFFF), 0, 1.25f
    }
};
Handle D_L11_003CA920[3];
Handle D_L11_003CA938;
Handle D_L11_003CA940[11];
unsigned int D_L11_003CA998 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(26, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int D_L11_003CA99C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(27, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int D_L11_003CA9A0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(28, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int D_L11_003CA9A4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 2);
unsigned int D_L11_003CA9A8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 1, 1, 0, 1, 10, 2);
Handle D_L11_003CA9B0;
Handle D_L11_003CA9B8[2];
unsigned int g_powAmmoGlow1Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 1, 10, 0);
unsigned int g_powAmmoGlow2Mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 1, 1, 0, 3, 10, 0);
ConfigF0 D_L11_003CA9D0 = {
    60.0f * (1.0f / 25.0f), 50.0f, 1.0f, 4, 7.6f, 4, 1, 1, 16488, 0, 1, 15.0f, 40.0f, 0, 0, 0, 0,
    SoundHandle(), 0x8D506644, 0x3A3DADA1, SoundHandle(), 0, 0, 0, 0, 0, 0, 54, 0, 0, 19,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 3, 10, 0),
    0x7FFFFFFF, 1.2f, 100, 3.1415927f * (1.0f / 25.0f), 12.566371f * (1.0f / 25.0f), 246,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 0, 0, 1, 6, 0),
    0, 0.8f, 0.8f, 3.0f, 3.0f * (1.0f / 25.0f), 0xFFFFFFFF, 283,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 1, 10, 0),
    D_L11_00285580, 1.5f, 200,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
    D_L11_002C6BB8, 30.0f * (1.0f / 25.0f), 0.2f, 0.3f, 0.7f, 1.0f
};
ConfigF0 D_L11_003CAAC0 = {
    60.0f * (1.0f / 25.0f), 50.0f, 1.0f, 4, 7.6f, 4, 1, 1, 16488, 0, 1, 20.0f, 40.0f, 0, 0, 0, 0,
    SoundHandle(), 0, 0, SoundHandle(), 0, 0, 0, 0, 0, 0, 52, 0, 0, 259,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 3, 10, 0),
    0x7FFFFFFF, 1.2f, 100, 3.1415927f * (1.0f / 25.0f), 12.566371f * (1.0f / 25.0f), 247,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 0, 0, 1, 6, 0),
    0, 0.8f, 0.8f, 3.0f, 3.0f * (1.0f / 25.0f), 0xFFFFFFFF, 283,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 1, 10, 0),
    D_L11_002855B0, 5.0f, 201,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
    D_L11_002C6BB8, 15.0f * (1.0f / 25.0f), 0.2f, 0.3f, 0.7f, 1.0f
};
Handle D_L11_003CABB0[12][6];
Handle D_L11_003CADF0[1];
OrientedState D_L11_003CADF8;
WhipEmitterConfig g_fireWhipEmitDefault = {
    0.15f, 0.2f, 0.2f, 0.025f, 0.3f, 0.3f, 0.1f, 0.1f, 0.1f, 0.05f, 0x3366FFFF, 0x33CCFFFF,
    0x770066FF, 0x770066FF, 0x36919224, 0x3F98BF1E, 0x3D34A867, 0x386106A5, 7
};
unsigned int g_spitfireWhipInner = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 1, 1, 1, 0, 3, 10, 2);
Handle D_L11_003CAED0[2];
Handle D_L11_003CAEE0[2];
Handle D_L11_003CAEF0;
Handle D_L11_003CAEF8[7];
unsigned int D_L11_003CAF30 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 0, 0, 0, 1, 10, 2);
Config18A s_pThermOpticObjectsForRender;
unsigned int D_L11_003CAF50[6] = {
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0),
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 0, 1, 1, 0, 1, 10, 0)
};
Float D_L11_003CAF68(1.0f);
Handle D_L11_003CAF70[6];
Handle D_L11_003CAFA0[3];
Handle D_L11_003CAFB8[4];
unsigned int D_L11_003CAFD8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
unsigned int D_L11_003CAFDC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
Handle D_L11_003CAFE0;
unsigned int D_L11_003CAFE8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(30, 0, 0, 0, 1, 1, 0, 1, 10, 2);
LightningTreeConfig g_ccLTConfig2 = {
    4, 8, Block40(), D_L11_002C3F60, 0, 1.5f, 2.0f, 2, 2, 3, 4, 0.2f, 0.5f, 0.16f, 0xFFFF9999
};
ContagiousChargeType_ ContagiousChargeType;
FistStreakType_ FistStreakType;
FloatUpTextType_ FloatUpTextType;
Handle g_lightningStorm_SoundHandles[2];
LightningTreeConfig g_lsLTConfig2 = {
    4, 8, Block40(), -0.017453292f, 0.017453292f, 3.5f, 4.5f, 3, 3, 3, 4, 0.1f, 0.35f, 0.36f, 0xFFFF9999
};
LightningStormType_ LightningStormType;
LightningTreeType_ LightningTreeType;
MobyColorAndFlashEffect D_L11_003CB118;
MobyFlameType_ MobyFlameType;
MobyShockedType_ MobyShockedType;
PunchCard D_L11_003CB130;
float D_L11_003CB160[7] = {
    (1.0f / D_L11_002C7C70[0]),
    (1.0f / D_L11_002C7C70[1]),
    (1.0f / D_L11_002C7C70[2]),
    (1.0f / D_L11_002C7C70[3]),
    (1.0f / D_L11_002C7C70[4]),
    (1.0f / D_L11_002C7C70[5]),
    (1.0f / D_L11_002C7C70[6])
};
unsigned int g_suckCannonVortexMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 0, 0, 1, 6, 0);
unsigned int g_suckCannonCoronaMat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 0, 0, 1, 6, 0);
unsigned int g_suckCannonDustMat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 0, 0, 1, 10, 0);
unsigned int g_suckCannonDustMat2 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(29, 0, 0, 1, 1, 0, 0, 1, 10, 0);
TangleGrowthType_ TangleGrowthType;
Teleport D_L11_003CB198;
TeleportType_ TeleportType;
Config0CA D_L11_003CB1C8 = {
    3, D_L11_002C7D50, G_yClampDist
};
Config0CA D_L11_003CB1D8 = {
    5, D_L11_002C7D80, G_yClampDist
};
ConfigB0 D_L11_003CB1E8 = {
    10.0f * (1.0f / 25.0f), 30.0f, 1.0f, 4, 7.6f, 4, 1, 1, 16424, 0, 0, 1.0f, 2.0f, 0, 0, 0, 0,
    SoundHandle(), 0xFD27C2EC, 0x5BABDAEF, SoundHandle(), 0, 0, 0, 0, 0, 0, 19, 0, 0, 296,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 5, 10, 2),
    0xFFFFFFFF, 0.2f, 100, 245,
    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 2, 6, 0),
    0.15f, 0.2f, 0.2f, 0xFFFFFFFF
};
Handle D_L11_003CB298[1];
Handle D_L11_003CB2A0[2];
Config0CA D_L11_003CB2B0 = {
    1, D_L11_002C8040, G_yClampDist
};
Config0CA D_L11_003CB2C0 = {
    3, D_L11_00285F48, G_yClampDist
};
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
EffectMaterialSet D_L11_003CB4B0[13] = {
    {
        D_L11_00285FE0, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L11_00286138, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L11_00286290, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L11_002863E8, -1, 0, -1, 0, -1, 0, 237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L11_00286540, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L11_002863E8, -1, 0, -1, 0, -1, 0, 238,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L11_00286138, 235,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        239,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        240,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        237,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 1, 7, 10, 2)
    },
    {
        D_L11_00286698, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L11_002867F0, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L11_00286948, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L11_00286AA0, 285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        285,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        194,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L11_00286BF8, 75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 3, 6, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        75,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 3, 10, 0),
        17,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 1, 1, 0, 8, 10, 2)
    },
    {
        D_L11_00286D50, 236,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, 0, 0, 1, 0, 0, 1, 1, 6, 0),
        242,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        241,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 1, 1, 1, 0, 2, 10, 0),
        88,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(12, 0, 0, 1, 1, 1, 0, 7, 10, 2)
    }
};
