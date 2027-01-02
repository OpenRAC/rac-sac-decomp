/* func_L23_105A68 -- 3392 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Static initialisation of the level's unity-build translation unit: runs the
 * constructors of its global objects in declaration order (object handles, effect
 * configurations with their materials, effect types).
 */

typedef struct Handle { void *object; unsigned int id; } Handle;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct EffectType { int unk_00; const void *vtable; } EffectType;
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int unk1, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);
extern void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);
extern const char _vt$10EffectType[];
extern int SIG_CalcCaseInsensitiveSignature__FPCc(const char *text);
extern void *func_L01_1620F0(Handle *self);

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

typedef struct Config1A8 {
    Config1A0 unk_00;
    Handle unk_1A0;
} Config1A8;

typedef struct ConfigF0 {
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
} ConfigF0;

extern Vec4 D_L23_003405A0;
extern unsigned int D_L23_003405B0;
extern const char D_L23_002438A8[];
extern Handle D_L23_003405B8[4];
extern Handle D_L23_003405D8;
extern const Vec4 _10AQuatConst$IDENT;
extern Vec4 gLastQuat;
extern Config1A8 D_L23_003405F0;
extern Handle D_L23_00340798;
extern ConfigF0 D_L23_003407A0;
extern const char D_L23_0020C818[];
extern const char D_L23_002444F0[];
extern ConfigF0 D_L23_00340890;
extern const char D_L23_0020C848[];
extern Handle D_L23_00340980[12][6];
extern Handle D_L23_00340BC0[1];
extern Handle D_L23_00340BC8;
extern EffectType FistStreakType;
extern const char _vt$14FistStreakType[];
extern EffectType D_L23_00340BD8;
extern const char _vt$23MobyColorAndFlashEffect[];
extern EffectType D_L23_00340BE0;
extern const char _vt$9PunchCard[];
extern Handle D_L23_00340C10[1];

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

static __inline__ void Vec4_Copy(Vec4 *v, const Vec4 *from)
{
    v->x = from->x;
    v->y = from->y;
    v->z = from->z;
    v->w = from->w;
}

static __inline__ void EffectType_Init(EffectType *type)
{
    type->vtable = _vt$10EffectType;
    EffectsManager_AddEffectType__FP10EffectType(type);
}

void func_L23_105A68(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L23_003405A0, 0.0f, 0.0f, 0.0f, 1.0f);
        D_L23_003405B0 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L23_002438A8);
        {
            Handle *element = D_L23_003405B8;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L23_003405D8);
        Vec4_Copy(&gLastQuat, &_10AQuatConst$IDENT);
        D_L23_003405F0.unk_00 = (Config1A0){
            .unk_00 = 268,
            .unk_04 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 0, 1, 0, 2, 6, 0),
            .unk_08 = 0.2f, .unk_10 = 0.7f, .unk_18 = 1.5707964f * (1.0f / 25.0f),
            .unk_1C = 2.0943952f * (1.0f / 25.0f), .unk_20 = 0.05f, .unk_24 = 0.1f,
            .unk_28 = 8.3775810f * (1.0f / 25.0f), .unk_2C = 1.0f, .unk_30 = 1.0f,
            .unk_34 = 25.132742f * (1.0f / 25.0f), .unk_38 = 0.1f, .unk_3C = 0.2f, .unk_40 = 9.0f,
            .unk_44 = 0x40000000, .unk_48 = 0x80000000, .unk_4C = 0x40008000, .unk_50 = 0x80008000,
            .unk_54 = 0x00FFFFFF, .unk_68 = -8.3775810f * (1.0f / 25.0f), .unk_6C = 1.0f,
            .unk_70 = 1.0f, .unk_74 = 12.566371f * (1.0f / 25.0f), .unk_78 = 0.2f, .unk_7C = 0.4f,
            .unk_80 = 9.0f, .unk_88 = 0x40000000, .unk_8C = 32768, .unk_90 = 0x40008000,
            .unk_94 = 0x00FF8080, .unk_A8 = 296,
            .unk_AC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 1, 0, 1, 0, 3, 0, 0),
            .unk_B0 = 22.5f * (1.0f / 25.0f), .unk_B4 = 90.0f * (1.0f / 25.0f), .unk_B8 = 0.01f,
            .unk_BC = 0.7f, .unk_C0 = 0.8f, .unk_C4 = 4.0f / 30.0f * 25.0f,
            .unk_C8 = 5.0f / 30.0f * 25.0f, .unk_CC = 0.04f * 30.0f * (1.0f / 25.0f),
            .unk_D0 = 1.5f * (1.0f / 25.0f), .unk_E4 = 0.05f, .unk_E8 = 2.0f, .unk_EC = 3.0f,
            .unk_F0 = 5.0f / 30.0f * 25.0f, .unk_F4 = 6.0f / 30.0f * 25.0f,
            .unk_F8 = 30.0f * (1.0f / 25.0f), .unk_FC = 45.0f * (1.0f / 25.0f), .unk_110 = 0.8f,
            .unk_114 = 0.9f, .unk_118 = 0x66FFFFFF, .unk_124 = 289,
            .unk_128 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, -1, 0, 0, 1, 1, 0, 1, 0, 0),
            .unk_12C = 45.0f * (1.0f / 25.0f), .unk_130 = 150.0f * (1.0f / 25.0f),
            .unk_134 = 0.01f, .unk_138 = 0.7f, .unk_13C = 0.8f, .unk_140 = 4.0f / 30.0f * 25.0f,
            .unk_144 = 5.0f / 30.0f * 25.0f, .unk_148 = 0.04f * 30.0f * (1.0f / 25.0f),
            .unk_14C = 1.5f * (1.0f / 25.0f), .unk_160 = 0.05f, .unk_164 = 2.0f, .unk_168 = 3.0f,
            .unk_16C = 5.0f / 30.0f * 25.0f, .unk_170 = 6.0f / 30.0f * 25.0f,
            .unk_174 = 42.0f * (1.0f / 25.0f), .unk_178 = 78.0f * (1.0f / 25.0f), .unk_18C = 0.4f,
            .unk_190 = 0.9f,
            .unk_194 = 0x66667744
        };
        Handle_Init(&D_L23_003405F0.unk_1A0);
        Handle_Init(&D_L23_00340798);
        {
            ConfigF0 *entry = &D_L23_003407A0;
            {
                ConfigF0 object;
                object = (ConfigF0){
                    .unk_00 = 60.0f * (1.0f / 25.0f), .unk_04 = 50.0f, .unk_08 = 1.0f, .unk_0C = 4,
                    .unk_10 = 7.6f, .unk_14 = 4, .unk_18 = 1, .unk_1C = 1, .unk_20 = 16488, .unk_28 = 1,
                    .unk_2C = 15.0f, .unk_30 = 40.0f
                };
                func_L01_1620F0(&object.unk_44);
                object.unk_4C = 0x8D506644;
                object.unk_50 = 0x3A3DADA1;
                func_L01_1620F0(&object.unk_54);
                object.unk_74 = 54;
                object.unk_80 = 19;
                object.unk_84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 3, 10, 0);
                object.unk_88 = 0x7FFFFFFF;
                object.unk_8C = 1.2f;
                object.unk_90 = 100;
                object.unk_94 = 3.1415927f * (1.0f / 25.0f);
                object.unk_98 = 12.566371f * (1.0f / 25.0f);
                object.unk_9C = 246;
                object.unk_A0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 0, 0, 1, 6, 0);
                object.unk_A8 = 0.8f;
                object.unk_AC = 0.8f;
                object.unk_B0 = 3.0f;
                object.unk_B4 = 3.0f * (1.0f / 25.0f);
                object.unk_B8 = 0xFFFFFFFF;
                object.unk_BC = 283;
                object.unk_C0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 1, 10, 0);
                object.unk_C4 = D_L23_0020C818;
                object.unk_C8 = 1.5f;
                object.unk_CC = 200;
                object.unk_D0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0);
                object.unk_D4 = D_L23_002444F0;
                object.unk_D8 = 30.0f * (1.0f / 25.0f);
                object.unk_DC = 0.2f;
                object.unk_E0 = 0.3f;
                object.unk_E4 = 0.7f;
                object.unk_E8 = 1.0f;
                *entry = object;
            }
        }
        {
            ConfigF0 *entry = &D_L23_00340890;
            {
                ConfigF0 object;
                object = (ConfigF0){
                    .unk_00 = 60.0f * (1.0f / 25.0f), .unk_04 = 50.0f, .unk_08 = 1.0f, .unk_0C = 4,
                    .unk_10 = 7.6f, .unk_14 = 4, .unk_18 = 1, .unk_1C = 1, .unk_20 = 16488, .unk_28 = 1,
                    .unk_2C = 20.0f, .unk_30 = 40.0f
                };
                func_L01_1620F0(&object.unk_44);
                func_L01_1620F0(&object.unk_54);
                object.unk_74 = 52;
                object.unk_80 = 259;
                object.unk_84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(25, -1, 0, 0, 0, 1, 0, 3, 10, 0);
                object.unk_88 = 0x7FFFFFFF;
                object.unk_8C = 1.2f;
                object.unk_90 = 100;
                object.unk_94 = 3.1415927f * (1.0f / 25.0f);
                object.unk_98 = 12.566371f * (1.0f / 25.0f);
                object.unk_9C = 247;
                object.unk_A0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 0, 0, 1, 6, 0);
                object.unk_A8 = 0.8f;
                object.unk_AC = 0.8f;
                object.unk_B0 = 3.0f;
                object.unk_B4 = 3.0f * (1.0f / 25.0f);
                object.unk_B8 = 0xFFFFFFFF;
                object.unk_BC = 283;
                object.unk_C0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, -1, 0, 0, 0, 1, 0, 1, 10, 0);
                object.unk_C4 = D_L23_0020C848;
                object.unk_C8 = 5.0f;
                object.unk_CC = 201;
                object.unk_D0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, 0, 0, 0, 0, 1, 0, 2, 0, 0);
                object.unk_D4 = D_L23_002444F0;
                object.unk_D8 = 15.0f * (1.0f / 25.0f);
                object.unk_DC = 0.2f;
                object.unk_E0 = 0.3f;
                object.unk_E4 = 0.7f;
                object.unk_E8 = 1.0f;
                *entry = object;
            }
        }
        {
            Handle (*row)[6] = D_L23_00340980;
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
            Handle *element = D_L23_00340BC0;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L23_00340BC8);
        EffectType_Init(&FistStreakType);
        FistStreakType.vtable = _vt$14FistStreakType;
        EffectType_Init(&D_L23_00340BD8);
        D_L23_00340BD8.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&D_L23_00340BE0);
        D_L23_00340BE0.vtable = _vt$9PunchCard;
        {
            Handle *element = D_L23_00340C10;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
    }
}
