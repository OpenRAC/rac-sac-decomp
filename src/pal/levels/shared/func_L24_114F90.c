/* func_L24_114F90 -- 27616 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Static initialisation of the level's unity-build translation unit: runs the
 * constructors of its global objects in declaration order (effect configurations
 * with their materials, sound handles, bone components).
 */

typedef struct Handle { void *object; unsigned int id; } Handle;
typedef struct Vec4 { float x, y, z, w; } Vec4;
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int unk1, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);

typedef union Vec3f {
    struct {
        float x;
        float y;
        float z;
    } p;
    float v[3];
} Vec3f;

typedef struct Config154 {
    int unk_00;
    int unk_04;
    float unk_08;
    float unk_0C;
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
    float unk_3C;
    float unk_40;
    float unk_44;
    int unk_48;
    int unk_4C;
    float unk_50;
    float unk_54;
    float unk_58;
    float unk_5C;
    float unk_60;
    float unk_64;
    float unk_68;
    int unk_6C;
    int unk_70;
    float unk_74;
    float unk_78;
    float unk_7C;
    float unk_80;
    float unk_84;
    float unk_88;
    float unk_8C;
    float unk_90;
    int unk_94;
    int unk_98;
    int unk_9C;
    int unk_A0;
    float unk_A4;
    float unk_A8;
    unsigned int unk_AC;
    int unk_B0;
    int unk_B4;
    int unk_B8;
    float unk_BC;
    float unk_C0;
    float unk_C4;
    float unk_C8;
    float unk_CC;
    float unk_D0;
    float unk_D4;
    float unk_D8;
    int unk_DC;
    int unk_E0;
    int unk_E4;
    int unk_E8;
    float unk_EC;
    float unk_F0;
    int unk_F4;
    int unk_F8;
    int unk_FC;
    int unk_100;
    float unk_104;
    float unk_108;
    float unk_10C;
    float unk_110;
    float unk_114;
    float unk_118;
    float unk_11C;
    float unk_120;
    int unk_124;
    float unk_128;
    float unk_12C;
    int unk_130;
    int unk_134;
    int unk_138;
    float unk_13C;
    float unk_140;
    int unk_144;
    int unk_148;
    int unk_14C;
    int unk_150;
} Config154;

typedef struct Config1A0 {
    int unk_00;
    int unk_04;
    float unk_08;
    float unk_0C;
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
    unsigned int unk_118;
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

typedef struct Config250 {
    int unk_00[144];
    Vec4 unk_240;
} Config250;

typedef struct Config200 {
    const void *unk_00;
    int unk_04;
    float unk_08;
    float unk_0C;
    float unk_10;
    float unk_14;
    float unk_18;
    int unk_1C;
    int unk_20;
    float unk_24;
    float unk_28;
    float unk_2C;
    float unk_30;
    float unk_34;
    float unk_38;
    float unk_3C;
    float unk_40;
    float unk_44;
    float unk_48;
    int unk_4C;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5C[26];
    float unk_C4;
    int unk_C8;
    float unk_CC;
    float unk_D0;
    float unk_D4;
    int unk_D8;
    int unk_DC;
    float unk_E0;
    float unk_E4;
    float unk_E8;
    float unk_EC;
    float unk_F0;
    float unk_F4;
    float unk_F8;
    float unk_FC;
    float unk_100;
    float unk_104;
    unsigned int unk_108;
    unsigned int unk_10C;
    int unk_110;
    int unk_114;
    int unk_118[26];
    int unk_180;
    int unk_184;
    float unk_188;
    float unk_18C;
    float unk_190;
    float unk_194;
    int unk_198;
    int unk_19C;
    float unk_1A0;
    float unk_1A4;
    float unk_1A8;
    float unk_1AC;
    float unk_1B0;
    float unk_1B4;
    float unk_1B8;
    float unk_1BC;
    unsigned int unk_1C0;
    float unk_1C4;
    float unk_1C8;
    int unk_1CC;
    int unk_1D0;
    float unk_1D4;
    float unk_1D8;
    int unk_1DC;
    int unk_1E0;
    float unk_1E4;
    float unk_1E8;
    int unk_1EC[5];
} Config200;

typedef struct Config20 {
    int unk_00;
    int unk_04;
    float unk_08;
    float unk_0C;
    float unk_10;
    float unk_14;
    float unk_18;
    unsigned int unk_1C;
} Config20;

typedef struct Config120 {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    float unk_10;
    int unk_14;
    float unk_18;
    const void *unk_1C;
    int unk_20;
    int unk_24;
    float unk_28;
    float unk_2C;
    float unk_30;
    int unk_34;
    int unk_38;
    int unk_3C;
    float unk_40;
    float unk_44;
    float unk_48;
    float unk_4C;
    float unk_50;
    float unk_54;
    float unk_58;
    float unk_5C;
    float unk_60;
    float unk_64;
    int unk_68;
    int unk_6C;
    int unk_70;
    int unk_74;
    int unk_78;
    float unk_7C;
    float unk_80;
    float unk_84;
    float unk_88;
    float unk_8C;
    float unk_90;
    float unk_94;
    float unk_98;
    float unk_9C;
    float unk_A0;
    float unk_A4;
    float unk_A8;
    float unk_AC;
    int unk_B0;
    int unk_B4;
    int unk_B8;
    int unk_BC;
    int unk_C0;
    int unk_C4;
    int unk_C8;
    int unk_CC;
    int unk_D0;
    float unk_D4;
    float unk_D8;
    float unk_DC;
    float unk_E0;
    float unk_E4;
    float unk_E8;
    float unk_EC;
    int unk_F0;
    int unk_F4;
    int unk_F8;
    int unk_FC;
    int unk_100;
    int unk_104[7];
} Config120;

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

typedef struct Config1C {
    const void *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
} Config1C;

typedef struct Config7C {
    int unk_00;
    int unk_04;
    Vec3f unk_08;
    float unk_14;
    float unk_18;
    float unk_1C;
    float unk_20;
    float unk_24;
    unsigned int unk_28;
    float unk_2C;
    float unk_30;
    float unk_34;
    float unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
    int unk_48;
    float unk_4C;
    float unk_50;
    unsigned int unk_54;
    int unk_58;
    int unk_5C;
    int unk_60;
    float unk_64;
    int unk_68;
    int unk_6C;
    int unk_70;
    int unk_74;
    int unk_78;
} Config7C;

typedef struct Config14 {
    Handle unk_00;
    int unk_08;
    int unk_0C;
    int unk_10;
} Config14;

typedef struct Config30 {
    Vec4 unk_00;
    int unk_10[8];
} Config30;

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

extern Vec4 D_L24_00358E20;
extern Config154 D_L24_00358E30;
extern Config1A0 D_L24_00358F88;
extern Config1A0 D_L24_00359128;
extern Config1A0 D_L24_003592C8;
extern Config1A0 D_L24_00359468;
extern Config1A0 D_L24_00359608;
extern Config250 D_L24_003597A8[8];
extern Config1A0 D_L24_0035AA28;
extern Config200 D_L24_0035ABC8;
extern const char D_L24_0025B748[];
extern Config20 D_L24_0035ADC8[2];
extern Config120 D_L24_0035AE08;
extern Config1A0 D_L24_0035AF28;
extern Config250 D_L24_0035B0C8[3];
extern Config1A0 D_L24_0035B7B8;
extern Config250 D_L24_0035B958[4];
extern Config1A0 D_L24_0035C298;
extern Config1A0 D_L24_0035C438;
extern Config1A0 D_L24_0035C5D8;
extern Config250 D_L24_0035C778[3];
extern EffectMaterialSet D_L24_0035CE68[12];
extern const char D_L24_00224F48[];
extern const char D_L24_00225088[];
extern const char D_L24_002251C8[];
extern const char D_L24_00225308[];
extern const char D_L24_00225448[];
extern const char D_L24_00225588[];
extern const char D_L24_002256C8[];
extern const char D_L24_00225808[];
extern const char D_L24_00225948[];
extern const char D_L24_00225A88[];
extern const char D_L24_00225BC8[];
extern const char D_L24_00225D08[];
extern EffectMaterialSet D_L24_0035D018;
extern const char D_L24_00225E48[];
extern Config1C D_L24_0035D040[3];
extern const char D_L24_00225F60[];
extern const char D_L24_00226038[];
extern const char D_L24_00226110[];
extern EffectMaterialSet D_L24_0035D098[7];
extern const char D_L24_002261E8[];
extern const char D_L24_00226338[];
extern const char D_L24_00226488[];
extern const char D_L24_002265D8[];
extern const char D_L24_00226728[];
extern const char D_L24_00226878[];
extern const char D_L24_002269C8[];
extern unsigned int D_L24_0035D194;
extern unsigned int D_L24_0035D198;
extern Config7C D_L24_0035D1A0[3];
extern Config14 g_gcssound[42];
extern Config1A0 D_L24_0035DE68;
extern Config30 boneComponents[64];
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

static __inline__ void Config250_Init(Config250 *self)
{
    Vec4_Init(&self->unk_240, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void Config14_Init(Config14 *self)
{
    Handle_Init(&self->unk_00);
}

static __inline__ void Config30_Init(Config30 *self)
{
    Vec4_Init(&self->unk_00, 0.0f, 0.0f, 0.0f, 1.0f);
}

void func_L24_114F90(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L24_00358E20, 0.0f, 0.0f, 0.0f, 1.0f);
        D_L24_00358E30 = (Config154){
            .unk_04 = 9, .unk_08 = 0.7f, .unk_0C = 100.0f, .unk_10 = 105.0f * (1.0f / 25.0f),
            .unk_14 = 225.0f * (1.0f / 25.0f) * (1.0f / 25.0f), .unk_18 = 6.0f, .unk_1C = 0.5f,
            .unk_20 = 0.2f, .unk_24 = 1.0f, .unk_28 = 1.0f, .unk_2C = 6.0f,
            .unk_30 = 5.0f / 30.0f * 25.0f, .unk_34 = -0.2f, .unk_38 = 0.03f, .unk_3C = 0.04f,
            .unk_40 = 18.849556f * (1.0f / 25.0f), .unk_44 = 25.132742f * (1.0f / 25.0f),
            .unk_48 = 8, .unk_4C = 1, .unk_50 = 6.0f, .unk_54 = 20.0f, .unk_58 = 60.0f,
            .unk_5C = 100.0f, .unk_60 = 40.0f, .unk_64 = 50.0f, .unk_68 = 0.5f, .unk_6C = 197,
            .unk_70 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_74 = 30.0f * (1.0f / 25.0f), .unk_78 = 0.15f, .unk_7C = 1.5f, .unk_80 = 2.5f,
            .unk_84 = 5.0f / 30.0f * 25.0f, .unk_88 = 6.0f / 30.0f * 25.0f,
            .unk_8C = 90.0f * (1.0f / 25.0f), .unk_90 = 120.0f * (1.0f / 25.0f), .unk_A4 = 0.7f,
            .unk_A8 = 0.9f, .unk_AC = 0xFFFFFFFF, .unk_B4 = 198,
            .unk_B8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_BC = 13.5f * (1.0f / 25.0f), .unk_C0 = 0.3f, .unk_C4 = 4.5f, .unk_C8 = 5.5f,
            .unk_CC = 10.0f / 30.0f * 25.0f, .unk_D0 = 12.0f / 30.0f * 25.0f,
            .unk_D4 = 135.0f * (1.0f / 25.0f), .unk_D8 = 150.0f * (1.0f / 25.0f), .unk_EC = 0.9f,
            .unk_F0 = 1.0f, .unk_F4 = 0x28FFFFFF, .unk_FC = 131,
            .unk_100 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 3, 0, 0),
            .unk_104 = 10.0f / 30.0f * 25.0f, .unk_108 = 12.0f / 30.0f * 25.0f,
            .unk_10C = 15.0f * (1.0f / 25.0f), .unk_110 = 12.5f, .unk_114 = 10.0f / 30.0f * 25.0f,
            .unk_118 = 2.0f, .unk_11C = 2.0f, .unk_120 = 1.5f, .unk_128 = 5.0f, .unk_12C = 1.0f,
            .unk_134 = 0x99FFFFFF, .unk_138 = 3, .unk_13C = 0.34906587f, .unk_140 = 0.5f
        };
        D_L24_00358F88 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.7f, .unk_14 = -0.3f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_20 = 0.1f, .unk_24 = 0.2f, .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f,
            .unk_30 = 1.0f, .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f,
            .unk_40 = 3.0f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
            .unk_50 = 0x80008000, .unk_54 = 0x44338888, .unk_68 = -8.3775810f * (1.0f / 25.0f),
            .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f,
            .unk_7C = 1.0f, .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768,
            .unk_90 = 0x40008000, .unk_94 = 0x22FF4444, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 7.5f * (1.0f / 25.0f), .unk_B4 = 30.0f * (1.0f / 25.0f), .unk_B8 = 0.1f,
            .unk_BC = 1.5f, .unk_C0 = 2.2f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 36.0f * (1.0f / 25.0f),
            .unk_D0 = 60.0f * (1.0f / 25.0f), .unk_E4 = 0.3f, .unk_E8 = 3.0f, .unk_EC = 4.0f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 75.0f * (1.0f / 25.0f), .unk_FC = 105.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFF77FF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 7.5f * (1.0f / 25.0f), .unk_130 = 15.0f * (1.0f / 25.0f), .unk_134 = 0.2f,
            .unk_138 = 5.0f, .unk_13C = 7.0f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 45.0f * (1.0f / 25.0f),
            .unk_14C = 75.0f * (1.0f / 25.0f), .unk_160 = 0.6f, .unk_164 = 9.0f, .unk_168 = 11.0f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 105.0f * (1.0f / 25.0f), .unk_178 = 135.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        D_L24_00359128 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.7f, .unk_14 = -0.3f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_20 = 0.1f, .unk_24 = 0.2f, .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f,
            .unk_30 = 1.0f, .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f,
            .unk_40 = 3.0f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
            .unk_50 = 0x80008000, .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f),
            .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f,
            .unk_7C = 1.0f, .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768,
            .unk_90 = 0x40008000, .unk_94 = 0x00FF8080, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 15.0f * (1.0f / 25.0f), .unk_B4 = 30.0f * (1.0f / 25.0f), .unk_B8 = 0.05f,
            .unk_BC = 0.8f, .unk_C0 = 1.4f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 24.0f * (1.0f / 25.0f),
            .unk_D0 = 36.0f * (1.0f / 25.0f), .unk_E4 = 0.15f, .unk_E8 = 1.5f, .unk_EC = 2.5f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 45.0f * (1.0f / 25.0f), .unk_FC = 60.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFFFFFF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 6.0f * (1.0f / 25.0f), .unk_130 = 9.0f * (1.0f / 25.0f), .unk_134 = 0.1f,
            .unk_138 = 2.5f, .unk_13C = 3.5f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 30.0f * (1.0f / 25.0f),
            .unk_14C = 45.0f * (1.0f / 25.0f), .unk_160 = 0.3f, .unk_164 = 4.5f, .unk_168 = 5.5f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 60.0f * (1.0f / 25.0f), .unk_178 = 75.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        D_L24_003592C8 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.7f, .unk_14 = -0.3f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_20 = 0.1f, .unk_24 = 0.2f, .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f,
            .unk_30 = 1.0f, .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f,
            .unk_40 = 3.0f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
            .unk_50 = 0x80008000, .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f),
            .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f,
            .unk_7C = 1.0f, .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768,
            .unk_90 = 0x40008000, .unk_94 = 0x00FF8080, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 15.0f * (1.0f / 25.0f), .unk_B4 = 30.0f * (1.0f / 25.0f), .unk_B8 = 0.05f,
            .unk_BC = 0.8f, .unk_C0 = 1.4f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 24.0f * (1.0f / 25.0f),
            .unk_D0 = 36.0f * (1.0f / 25.0f), .unk_E4 = 0.15f, .unk_E8 = 1.5f, .unk_EC = 2.5f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 45.0f * (1.0f / 25.0f), .unk_FC = 60.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFFFFFF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 6.0f * (1.0f / 25.0f), .unk_130 = 9.0f * (1.0f / 25.0f), .unk_134 = 0.1f,
            .unk_138 = 2.5f, .unk_13C = 3.5f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 30.0f * (1.0f / 25.0f),
            .unk_14C = 45.0f * (1.0f / 25.0f), .unk_160 = 0.3f, .unk_164 = 4.5f, .unk_168 = 5.5f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 60.0f * (1.0f / 25.0f), .unk_178 = 75.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        D_L24_00359468 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.2f, .unk_14 = -0.4f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f, .unk_30 = 1.0f,
            .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f, .unk_40 = 3.0f,
            .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000, .unk_50 = 0x80008000,
            .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f), .unk_6C = 1.0f,
            .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f, .unk_7C = 1.0f,
            .unk_80 = 4.0f, .unk_88 = 0x40000000, .unk_8C = 32768, .unk_90 = 0x40008000,
            .unk_94 = 0x00FF8080, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 7.5f * (1.0f / 25.0f), .unk_B4 = 60.0f * (1.0f / 25.0f), .unk_B8 = 0.1f,
            .unk_BC = 1.5f, .unk_C0 = 2.2f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 72.0f * (1.0f / 25.0f),
            .unk_D0 = 120.0f * (1.0f / 25.0f), .unk_E4 = 0.3f, .unk_E8 = 3.0f, .unk_EC = 4.0f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 150.0f * (1.0f / 25.0f), .unk_FC = 180.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFFFFFF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 7.5f * (1.0f / 25.0f), .unk_130 = 30.0f * (1.0f / 25.0f), .unk_134 = 0.2f,
            .unk_138 = 5.0f, .unk_13C = 7.0f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 90.0f * (1.0f / 25.0f),
            .unk_14C = 150.0f * (1.0f / 25.0f), .unk_160 = 0.6f, .unk_164 = 9.0f, .unk_168 = 11.0f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 210.0f * (1.0f / 25.0f), .unk_178 = 270.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        D_L24_00359608 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.15f, .unk_14 = -0.4f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f, .unk_30 = 1.0f,
            .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f, .unk_40 = 3.0f,
            .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000, .unk_50 = 0x80008000,
            .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f), .unk_6C = 1.0f,
            .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f, .unk_7C = 1.0f,
            .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768, .unk_90 = 0x40008000,
            .unk_94 = 0x00FF8080, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 7.5f * (1.0f / 25.0f), .unk_B4 = 30.0f * (1.0f / 25.0f), .unk_B8 = 0.1f,
            .unk_BC = 1.5f, .unk_C0 = 2.2f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 36.0f * (1.0f / 25.0f),
            .unk_D0 = 60.0f * (1.0f / 25.0f), .unk_E4 = 0.3f, .unk_E8 = 3.0f, .unk_EC = 4.0f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 75.0f * (1.0f / 25.0f), .unk_FC = 105.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFFFFFF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 6.0f * (1.0f / 25.0f), .unk_130 = 15.0f * (1.0f / 25.0f), .unk_134 = 0.2f,
            .unk_138 = 5.0f, .unk_13C = 7.0f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 45.0f * (1.0f / 25.0f),
            .unk_14C = 75.0f * (1.0f / 25.0f), .unk_160 = 0.6f, .unk_164 = 9.0f, .unk_168 = 11.0f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 105.0f * (1.0f / 25.0f), .unk_178 = 135.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        {
            Config250 *element = D_L24_003597A8;
            int left = 7;
            while (left != -1) {
                Config250_Init(element);
                element++;
                left--;
            }
        }
        D_L24_0035AA28 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.7f, .unk_14 = -0.3f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_20 = 0.1f, .unk_24 = 0.2f, .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f,
            .unk_30 = 1.0f, .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f,
            .unk_40 = 3.0f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
            .unk_50 = 0x80008000, .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f),
            .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f,
            .unk_7C = 1.0f, .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768,
            .unk_90 = 0x40008000, .unk_94 = 0x00FF8080, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 15.0f * (1.0f / 25.0f), .unk_B4 = 30.0f * (1.0f / 25.0f), .unk_B8 = 0.05f,
            .unk_BC = 0.8f, .unk_C0 = 1.4f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 24.0f * (1.0f / 25.0f),
            .unk_D0 = 36.0f * (1.0f / 25.0f), .unk_E4 = 0.15f, .unk_E8 = 1.5f, .unk_EC = 2.5f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 45.0f * (1.0f / 25.0f), .unk_FC = 60.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFFFFFF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 6.0f * (1.0f / 25.0f), .unk_130 = 9.0f * (1.0f / 25.0f), .unk_134 = 0.1f,
            .unk_138 = 2.5f, .unk_13C = 3.5f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 30.0f * (1.0f / 25.0f),
            .unk_14C = 45.0f * (1.0f / 25.0f), .unk_160 = 0.3f, .unk_164 = 4.5f, .unk_168 = 5.5f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 60.0f * (1.0f / 25.0f), .unk_178 = 75.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        D_L24_0035ABC8 = (Config200){
            .unk_00 = D_L24_0025B748, .unk_04 = 4, .unk_08 = 22.5f * (1.0f / 25.0f), .unk_0C = 0.2f,
            .unk_10 = 0.3f, .unk_14 = 0.95f, .unk_18 = 0.97f,
            .unk_1C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 3, 0, 0),
            .unk_20 = 146, .unk_24 = 2.5f, .unk_28 = 3.5f, .unk_2C = 0.6f * 25.0f,
            .unk_30 = 20.0f / 30.0f * 25.0f, .unk_34 = 5.31f * (1.0f / 25.0f),
            .unk_38 = 5.73f * (1.0f / 25.0f),
            .unk_3C = -0.01f * 30.0f * 30.0f * (1.0f / 25.0f) * (1.0f / 25.0f), .unk_40 = 1.0f,
            .unk_44 = 6.0f / 30.0f * 25.0f, .unk_48 = 12.0f / 30.0f * 25.0f, .unk_4C = 0xFFFF0000,
            .unk_50 = 0xFFFF7000, .unk_54 = 2, .unk_58 = 2, .unk_C4 = 45.0f * (1.0f / 25.0f),
            .unk_CC = 0.1f, .unk_D0 = 0.85f, .unk_D4 = 0.95f,
            .unk_D8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 3, 0, 0),
            .unk_DC = 136, .unk_E0 = 0.9f, .unk_E4 = 1.3f, .unk_E8 = 25.0f, .unk_EC = 37.5f,
            .unk_F0 = 8.4f * (1.0f / 25.0f), .unk_F4 = 9.0f * (1.0f / 25.0f),
            .unk_F8 = 40.5f * (1.0f / 25.0f) * (1.0f / 25.0f), .unk_FC = 0.99f,
            .unk_100 = 2.0f / 30.0f * 25.0f, .unk_104 = 4.0f / 30.0f * 25.0f, .unk_108 = 0xFFFFFFFF,
            .unk_10C = 0xFFFF8040, .unk_110 = 1, .unk_114 = 1, .unk_180 = 148,
            .unk_184 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 0, 0, 3, 0, 0),
            .unk_188 = 0.75f, .unk_18C = 8.0f, .unk_190 = -1.5f * (1.0f / 25.0f), .unk_194 = 5.0f,
            .unk_198 = 6, .unk_19C = 25, .unk_1A0 = 0.3926991f, .unk_1A4 = 1.5707964f,
            .unk_1A8 = 5.0f, .unk_1AC = 10.0f / 30.0f * 25.0f, .unk_1B0 = 31.415926f,
            .unk_1B4 = 5.0f, .unk_1B8 = 60.0f * (1.0f / 25.0f), .unk_1BC = 30.0f * (1.0f / 25.0f),
            .unk_1C0 = 0xFFFFFFFF, .unk_1C4 = 0.005f * 30.0f * (1.0f / 25.0f),
            .unk_1C8 = 0.02f * 30.0f * (1.0f / 25.0f), .unk_1CC = 21,
            .unk_1D0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 0, 0, 3, 0, 0),
            .unk_1D4 = 2.0f, .unk_1D8 = 1.0f, .unk_1DC = 156,
            .unk_1E0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 0, 0, 3, 0, 0),
            .unk_1E4 = 2.0f, .unk_1E8 = 1.0f
        };
        {
            Config20 *entry = D_L24_0035ADC8;
            *entry = (Config20){
                .unk_00 = 135,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 0, 0, 3, 2, 0),
                .unk_08 = 1.0f, .unk_0C = 0.05f, .unk_10 = 1.0f, .unk_14 = 1.0f, .unk_18 = 0.15f,
                .unk_1C = 0xFFFFFFFF
            };
            entry++;
            *entry = (Config20){
                .unk_00 = 149,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 0, 0, 3, 2, 0),
                .unk_08 = 1.0f, .unk_0C = -0.05f, .unk_10 = 1.0f, .unk_14 = 1.0f, .unk_18 = 0.4f,
                .unk_1C = 0x9900FFFF
            };
            entry++;
        }
        D_L24_0035AE08 = (Config120){
            .unk_00 = 12.5f, .unk_04 = 6.0f / 30.0f * 25.0f, .unk_08 = 25.0f / 30.0f * 25.0f,
            .unk_0C = 2.0f, .unk_10 = 10.0f / 30.0f * 25.0f, .unk_14 = 2, .unk_18 = 4.0f,
            .unk_1C = &D_L24_0035ADC8[0], .unk_20 = 2, .unk_24 = 6, .unk_28 = 3.0f * (1.0f / 25.0f),
            .unk_2C = -1.5f * (1.0f / 25.0f), .unk_30 = 1.5f, .unk_3C = 6,
            .unk_40 = 6.27f * (1.0f / 25.0f), .unk_44 = 12.57f * (1.0f / 25.0f), .unk_48 = 0.15f,
            .unk_4C = 0.3f, .unk_50 = 0.279f * 30.0f * (1.0f / 25.0f),
            .unk_54 = 33.51f * (1.0f / 25.0f), .unk_58 = 0.9f, .unk_5C = 0.8f, .unk_60 = 0.05f,
            .unk_64 = 0.08f * 30.0f * (1.0f / 25.0f), .unk_68 = 0xFFF080BB,
            .unk_6C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 0, 0, 3, 0, 0),
            .unk_70 = 150,
            .unk_74 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_78 = 151, .unk_7C = 1.5f, .unk_80 = -0.3f, .unk_84 = 0.7853982f * (1.0f / 25.0f),
            .unk_88 = 1.0471976f * (1.0f / 25.0f), .unk_8C = 0.1f, .unk_90 = 0.2f,
            .unk_94 = 8.3775810f * (1.0f / 25.0f), .unk_98 = 1.0f, .unk_9C = 1.0f,
            .unk_A0 = 25.132742f * (1.0f / 25.0f), .unk_A4 = 0.3f, .unk_A8 = 0.4f, .unk_AC = 2.5f,
            .unk_B0 = 0x40000000, .unk_B4 = 0x80000000, .unk_B8 = 0x40008000, .unk_BC = 0x80008000,
            .unk_C0 = 0x00FFFFFF, .unk_D4 = -8.3775810f * (1.0f / 25.0f), .unk_D8 = 1.0f,
            .unk_DC = 1.0f, .unk_E0 = 12.566371f * (1.0f / 25.0f), .unk_E4 = 0.2f, .unk_E8 = 0.3f,
            .unk_EC = 3.0f, .unk_F4 = 0x40000000, .unk_F8 = 32768, .unk_FC = 0x40008000,
            .unk_100 = 0x00FFFFFF
        };
        D_L24_0035AF28 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.7f, .unk_14 = -0.3f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_20 = 0.1f, .unk_24 = 0.2f, .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f,
            .unk_30 = 1.0f, .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f,
            .unk_40 = 3.0f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
            .unk_50 = 0x80008000, .unk_54 = 0x44338888, .unk_68 = -8.3775810f * (1.0f / 25.0f),
            .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f,
            .unk_7C = 1.0f, .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768,
            .unk_90 = 0x40008000, .unk_94 = 0x22FF4444, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 7.5f * (1.0f / 25.0f), .unk_B4 = 30.0f * (1.0f / 25.0f), .unk_B8 = 0.1f,
            .unk_BC = 1.5f, .unk_C0 = 2.2f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 36.0f * (1.0f / 25.0f),
            .unk_D0 = 60.0f * (1.0f / 25.0f), .unk_E4 = 0.3f, .unk_E8 = 3.0f, .unk_EC = 4.0f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 75.0f * (1.0f / 25.0f), .unk_FC = 105.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFF77FF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 7.5f * (1.0f / 25.0f), .unk_130 = 15.0f * (1.0f / 25.0f), .unk_134 = 0.2f,
            .unk_138 = 5.0f, .unk_13C = 7.0f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 45.0f * (1.0f / 25.0f),
            .unk_14C = 75.0f * (1.0f / 25.0f), .unk_160 = 0.6f, .unk_164 = 9.0f, .unk_168 = 11.0f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 105.0f * (1.0f / 25.0f), .unk_178 = 135.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        {
            Config250 *element = D_L24_0035B0C8;
            int left = 2;
            while (left != -1) {
                Config250_Init(element);
                element++;
                left--;
            }
        }
        D_L24_0035B7B8 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.7f, .unk_14 = -0.1f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_20 = 0.1f, .unk_24 = 0.2f, .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f,
            .unk_30 = 1.0f, .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f,
            .unk_40 = 0.65f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
            .unk_50 = 0x80008000, .unk_54 = 0x44338888, .unk_68 = -8.3775810f * (1.0f / 25.0f),
            .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f,
            .unk_7C = 1.0f, .unk_80 = 0.5f, .unk_88 = 0x40000000, .unk_8C = 32768,
            .unk_90 = 0x40008000, .unk_94 = 0x22FF4444, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 3.75f * (1.0f / 25.0f), .unk_B4 = 15.0f * (1.0f / 25.0f), .unk_B8 = 0.1f,
            .unk_BC = 1.5f, .unk_C0 = 2.2f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 36.0f * (1.0f / 25.0f),
            .unk_D0 = 60.0f * (1.0f / 25.0f), .unk_E4 = 0.3f, .unk_E8 = 3.0f, .unk_EC = 4.0f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 75.0f * (1.0f / 25.0f), .unk_FC = 105.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFF77FF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 3.75f * (1.0f / 25.0f), .unk_130 = 7.5f * (1.0f / 25.0f), .unk_134 = 0.2f,
            .unk_138 = 5.0f, .unk_13C = 7.0f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 45.0f * (1.0f / 25.0f),
            .unk_14C = 75.0f * (1.0f / 25.0f), .unk_160 = 0.6f, .unk_164 = 9.0f, .unk_168 = 11.0f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 105.0f * (1.0f / 25.0f), .unk_178 = 135.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        {
            Config250 *element = D_L24_0035B958;
            int left = 3;
            while (left != -1) {
                Config250_Init(element);
                element++;
                left--;
            }
        }
        D_L24_0035C298 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.9f, .unk_0C = 0.2f, .unk_10 = 0.7f, .unk_14 = -0.3f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_20 = 0.1f, .unk_24 = 0.2f, .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f,
            .unk_30 = 1.0f, .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f,
            .unk_40 = 3.0f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
            .unk_50 = 0x80008000, .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f),
            .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f,
            .unk_7C = 1.0f, .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768,
            .unk_90 = 0x40008000, .unk_94 = 0x00FF8080, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 15.0f * (1.0f / 25.0f), .unk_B4 = 30.0f * (1.0f / 25.0f), .unk_B8 = 0.05f,
            .unk_BC = 0.8f, .unk_C0 = 1.4f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 24.0f * (1.0f / 25.0f),
            .unk_D0 = 36.0f * (1.0f / 25.0f), .unk_E4 = 0.15f, .unk_E8 = 1.5f, .unk_EC = 2.5f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 45.0f * (1.0f / 25.0f), .unk_FC = 60.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFFFFFF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 6.0f * (1.0f / 25.0f), .unk_130 = 9.0f * (1.0f / 25.0f), .unk_134 = 0.1f,
            .unk_138 = 2.5f, .unk_13C = 3.5f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 30.0f * (1.0f / 25.0f),
            .unk_14C = 45.0f * (1.0f / 25.0f), .unk_160 = 0.3f, .unk_164 = 4.5f, .unk_168 = 5.5f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 60.0f * (1.0f / 25.0f), .unk_178 = 75.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        D_L24_0035C438 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.5f, .unk_10 = 0.7f, .unk_14 = -0.3f, .unk_18 = 0.7853982f * (1.0f / 25.0f),
            .unk_1C = 1.0471976f * (1.0f / 25.0f), .unk_20 = 0.1f, .unk_24 = 0.2f,
            .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f, .unk_30 = 1.0f,
            .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f, .unk_40 = 3.0f,
            .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000, .unk_50 = 0x80008000,
            .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f), .unk_6C = 1.0f,
            .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f, .unk_7C = 1.0f,
            .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768, .unk_90 = 0x40008000,
            .unk_94 = 0x00FF8080, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 15.0f * (1.0f / 25.0f), .unk_B4 = 30.0f * (1.0f / 25.0f), .unk_B8 = 0.05f,
            .unk_BC = 0.8f, .unk_C0 = 1.4f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 24.0f * (1.0f / 25.0f),
            .unk_D0 = 36.0f * (1.0f / 25.0f), .unk_E4 = 0.15f, .unk_E8 = 1.5f, .unk_EC = 2.5f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 45.0f * (1.0f / 25.0f), .unk_FC = 60.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFFFFFF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 6.0f * (1.0f / 25.0f), .unk_130 = 9.0f * (1.0f / 25.0f), .unk_134 = 0.1f,
            .unk_138 = 2.5f, .unk_13C = 3.5f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 30.0f * (1.0f / 25.0f),
            .unk_14C = 45.0f * (1.0f / 25.0f), .unk_160 = 0.3f, .unk_164 = 4.5f, .unk_168 = 5.5f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 60.0f * (1.0f / 25.0f), .unk_178 = 75.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        D_L24_0035C5D8 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.5f, .unk_0C = 0.2f, .unk_10 = 0.7f, .unk_14 = -0.3f,
            .unk_18 = 0.7853982f * (1.0f / 25.0f), .unk_1C = 1.0471976f * (1.0f / 25.0f),
            .unk_20 = 0.1f, .unk_24 = 0.2f, .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f,
            .unk_30 = 1.0f, .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f,
            .unk_40 = 3.0f, .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000,
            .unk_50 = 0x80008000, .unk_54 = 0x44338888, .unk_68 = -8.3775810f * (1.0f / 25.0f),
            .unk_6C = 1.0f, .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f,
            .unk_7C = 1.0f, .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768,
            .unk_90 = 0x40008000, .unk_94 = 0x22FF4444, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 1.875f * (1.0f / 25.0f), .unk_B4 = 7.5f * (1.0f / 25.0f), .unk_B8 = 0.1f,
            .unk_BC = 1.0f, .unk_C0 = 1.0f, .unk_C4 = 5.0f / 30.0f * 25.0f,
            .unk_C8 = 6.0f / 30.0f * 25.0f, .unk_CC = 36.0f * (1.0f / 25.0f),
            .unk_D0 = 60.0f * (1.0f / 25.0f), .unk_E4 = 0.3f, .unk_E8 = 1.0f, .unk_EC = 2.0f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 75.0f * (1.0f / 25.0f), .unk_FC = 105.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0xFFFF77FF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 1.875f * (1.0f / 25.0f), .unk_130 = 3.75f * (1.0f / 25.0f), .unk_134 = 0.2f,
            .unk_138 = 1.0f, .unk_13C = 2.0f, .unk_140 = 10.0f / 30.0f * 25.0f,
            .unk_144 = 12.0f / 30.0f * 25.0f, .unk_148 = 45.0f * (1.0f / 25.0f),
            .unk_14C = 75.0f * (1.0f / 25.0f), .unk_160 = 0.6f, .unk_164 = 1.0f, .unk_168 = 2.0f,
            .unk_16C = 10.0f / 30.0f * 25.0f, .unk_170 = 12.0f / 30.0f * 25.0f,
            .unk_174 = 105.0f * (1.0f / 25.0f), .unk_178 = 135.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x28FFFFFF
        };
        {
            Config250 *element = D_L24_0035C778;
            int left = 2;
            while (left != -1) {
                Config250_Init(element);
                element++;
                left--;
            }
        }
        {
            EffectMaterialSet *entry = D_L24_0035CE68;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00224F48, .unk_04 = 290,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 162,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 152,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 145,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225088, .unk_04 = 290,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 162,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 152,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 145,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_002251C8, .unk_04 = 96,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 96,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 88,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 89,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225308, .unk_04 = 96,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 96,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 88,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 89,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225448, .unk_04 = 94,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 94,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 143,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 92,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225588, .unk_04 = 94,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 94,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 143,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 92,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_002256C8, .unk_04 = 136,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 136,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 132,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 133,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225808, .unk_04 = 136,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 136,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 132,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 133,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225948, .unk_04 = 298,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 3, 0, 0),
                .unk_0C = 158,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 157,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 144,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225A88, .unk_04 = 298,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 3, 0, 0),
                .unk_0C = 158,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 157,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 144,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225BC8, .unk_04 = 136,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 136,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 132,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 133,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00225D08, .unk_04 = 290,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 162,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 152,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 7, 0, 0),
                .unk_1C = 145,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
        }
        D_L24_0035D018 = (EffectMaterialSet){
            .unk_00 = D_L24_00225E48, .unk_04 = 96,
            .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
            .unk_0C = 96,
            .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
            .unk_14 = 88,
            .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 3, 0, 0),
            .unk_1C = 89,
            .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
        };
        {
            Config1C *entry = D_L24_0035D040;
            *entry = (Config1C){
                .unk_00 = D_L24_00225F60, .unk_04 = 138,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 3, 0, 0),
                .unk_0C = 138,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 3, 0, 0),
                .unk_14 = 134,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 0, 0, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (Config1C){
                .unk_00 = D_L24_00226038, .unk_04 = 158,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 3, 0, 0),
                .unk_0C = 158,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 3, 0, 0),
                .unk_14 = 159,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 0, 0, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (Config1C){
                .unk_00 = D_L24_00226110, .unk_04 = 290,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 290,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 160,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 0, 0, 1, 0, 3, 10, 2)
            };
            entry++;
        }
        {
            EffectMaterialSet *entry = D_L24_0035D098;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_002261E8, .unk_04 = 96,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 96,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 88,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 3, 0, 0),
                .unk_1C = 89,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00226338, .unk_04 = 94,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 94,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 143,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 3, 0, 0),
                .unk_1C = 92,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00226488, .unk_04 = 136,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 136,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 132,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(22, 0, 0, 0, 1, 1, 0, 3, 0, 0),
                .unk_1C = 133,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_002265D8, .unk_04 = 290,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 162,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 152,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 3, 0, 0),
                .unk_1C = 145,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00226728, .unk_04 = 290,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 162,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 152,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 3, 0, 0),
                .unk_1C = 145,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_00226878, .unk_04 = 290,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 162,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 152,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 3, 0, 0),
                .unk_1C = 145,
                .unk_20 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, 0, 0, 1, 1, 1, 0, 3, 10, 2)
            };
            entry++;
            *entry = (EffectMaterialSet){
                .unk_00 = D_L24_002269C8, .unk_04 = 136,
                .unk_08 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_0C = 136,
                .unk_10 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0),
                .unk_14 = 132,
                .unk_18 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, 0, 0, 0, 1, 1, 0, 3, 0, 0),
                .unk_1C = 133
            };
            entry++;
        }
        D_L24_0035D194 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 3, 10, 2);
        D_L24_0035D198 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 5, 10, 2);
        {
            Config7C *entry = D_L24_0035D1A0;
            *entry = (Config7C){
                .unk_00 = 153,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 2, 9, 0),
                .unk_08 = { { 2.0f, 1.0f, 3.0f } }, .unk_14 = 0.2f, .unk_18 = 0.5f, .unk_1C = 75.0f,
                .unk_20 = 0.4f, .unk_24 = 0.5f, .unk_28 = 0xFFFFFFFF,
                .unk_2C = 3.0f * (1.0f / 25.0f), .unk_30 = 12.0f * (1.0f / 25.0f), .unk_34 = 6.0f,
                .unk_38 = 12.0f, .unk_4C = 4.0f / 30.0f * 25.0f, .unk_50 = 0.1f,
                .unk_54 = 0xFF80FF80, .unk_64 = 100.0f, .unk_68 = 10, .unk_70 = 100,
                .unk_78 = 0xFF40B040
            };
            entry++;
            *entry = (Config7C){
                .unk_00 = 154,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 2, 9, 0),
                .unk_08 = { { -2.0f, 1.0f, 3.0f } }, .unk_14 = 0.2f, .unk_18 = 0.5f, .unk_1C = 75.0f,
                .unk_20 = 0.4f, .unk_24 = 0.5f, .unk_28 = 0xFFFFFFFF,
                .unk_2C = 3.0f * (1.0f / 25.0f), .unk_30 = 12.0f * (1.0f / 25.0f), .unk_34 = 6.0f,
                .unk_38 = 12.0f, .unk_4C = 4.0f / 30.0f * 25.0f, .unk_50 = 0.1f,
                .unk_54 = 0xFF80FFFF, .unk_64 = 100.0f, .unk_68 = 480, .unk_70 = 100,
                .unk_78 = 0xFF40B0B0
            };
            entry++;
            *entry = (Config7C){
                .unk_00 = 155,
                .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 2, 9, 0),
                .unk_08 = { { 0.0f, 1.0f, 3.0f } }, .unk_14 = 0.2f, .unk_18 = 0.5f, .unk_1C = 75.0f,
                .unk_20 = 0.4f, .unk_24 = 0.5f, .unk_28 = 0xFFFFFFFF,
                .unk_2C = 3.0f * (1.0f / 25.0f), .unk_30 = 12.0f * (1.0f / 25.0f), .unk_34 = 6.0f,
                .unk_38 = 12.0f, .unk_4C = 4.0f / 30.0f * 25.0f, .unk_50 = 0.1f,
                .unk_54 = 0xFFFF8080, .unk_64 = 100.0f, .unk_68 = 240, .unk_70 = 100,
                .unk_78 = 0xFFB04040
            };
            entry++;
        }
        {
            Config14 *element = g_gcssound;
            int left = 41;
            while (left != -1) {
                Config14_Init(element);
                element++;
                left--;
            }
        }
        D_L24_0035DE68 = (Config1A0){
            .unk_00 = 199,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 1.1f, .unk_10 = 0.5f, .unk_14 = -0.3f, .unk_18 = 1.5707964f * (1.0f / 25.0f),
            .unk_1C = 2.0943952f * (1.0f / 25.0f), .unk_20 = 0.05f, .unk_24 = 0.1f,
            .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f, .unk_30 = 1.0f,
            .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.3f, .unk_3C = 0.4f, .unk_40 = 3.0f,
            .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000, .unk_50 = 0x80008000,
            .unk_54 = 0x0033AAAA, .unk_68 = -8.3775810f * (1.0f / 25.0f), .unk_6C = 1.0f,
            .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.8f, .unk_7C = 1.0f,
            .unk_80 = 2.5f, .unk_88 = 0x40000000, .unk_8C = 32768, .unk_90 = 0x40008000,
            .unk_94 = 0x00FF8080, .unk_A8 = 197,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 90.0f * (1.0f / 25.0f), .unk_B4 = 90.0f * (1.0f / 25.0f), .unk_B8 = 0.3f,
            .unk_BC = 0.4f, .unk_C0 = 0.7f, .unk_C4 = 4.0f / 30.0f * 25.0f,
            .unk_C8 = 8.0f / 30.0f * 25.0f, .unk_CC = 24.0f * (1.0f / 25.0f),
            .unk_D0 = 39.0f * (1.0f / 25.0f), .unk_E4 = 0.3f, .unk_E8 = 0.4f, .unk_EC = 0.7f,
            .unk_F0 = 4.0f / 30.0f * 25.0f, .unk_F4 = 8.0f / 30.0f * 25.0f,
            .unk_F8 = 24.0f * (1.0f / 25.0f), .unk_FC = 39.0f * (1.0f / 25.0f), .unk_110 = 0.9f,
            .unk_114 = 1.0f, .unk_118 = 0x28FFFFFF, .unk_124 = 198,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_12C = 7.5f * (1.0f / 25.0f), .unk_130 = 7.5f * (1.0f / 25.0f), .unk_134 = 0.15f,
            .unk_138 = 2.5f, .unk_13C = 3.0f, .unk_140 = 7.0f / 30.0f * 25.0f,
            .unk_144 = 0.3f * 25.0f, .unk_148 = 30.0f * (1.0f / 25.0f),
            .unk_14C = 42.0f * (1.0f / 25.0f), .unk_160 = 0.15f, .unk_164 = 2.5f, .unk_168 = 3.0f,
            .unk_16C = 7.0f / 30.0f * 25.0f, .unk_170 = 0.3f * 25.0f,
            .unk_174 = 30.0f * (1.0f / 25.0f), .unk_178 = 42.0f * (1.0f / 25.0f), .unk_18C = 0.9f,
            .unk_190 = 1.0f, .unk_194 = 0x33115555
        };
        {
            Config30 *element = boneComponents;
            int left = 63;
            while (left != -1) {
                Config30_Init(element);
                element++;
                left--;
            }
        }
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
