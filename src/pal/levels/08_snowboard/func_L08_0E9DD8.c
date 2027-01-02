/* func_L08_0E9DD8 -- 5684 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Static initialisation of the level's unity-build translation unit: runs the
 * constructors of its global objects in declaration order (camera and steering
 * tuning, curve sets, sound handles, materials, attention-getter flares).
 * Adapted from rac-sac-decomp src/levels/02_timing/func_L02_108150.c.
 */

typedef struct Handle { void *object; unsigned int id; } Handle;
typedef struct Vec4 { float x, y, z, w; } Vec4;
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);

/* Limits of a smoothed value, its time constant and exp(-time). */
typedef struct SmoothLimits {
    float min;
    float max;
    float time;
    float decay;
} SmoothLimits;

typedef struct SteeringTuning {
    SmoothLimits limits[4];
} SteeringTuning;

typedef union Vec3f {
    struct {
        float x;
        float y;
        float z;
    } p;
    float v[3];
} Vec3f;

typedef struct CameraTuning {
    int unk_00;
    int unk_04;
    Vec3f unk_08;
    float unk_14;
    float unk_18;
    float unk_1C;
    float unk_20;
    int unk_24;
    float unk_28;
    float unk_2C;
    const void *unk_30;
    const void *unk_34;
} CameraTuning;

typedef struct Curve {
    float value[6];
} Curve;

typedef struct CurveSet {
    Curve curve[3];
} CurveSet;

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

extern Vec4 D_L08_003218E8;
extern SteeringTuning D_L08_003218F8;
extern const float g_cvSpeedBrake;
extern const float g_cvSpeedMax;
extern CameraTuning D_L08_00321938;
extern const char D_L08_001EFF08[];
extern const char D_L08_001EFF48[];
extern Handle g_csSoundHandle[1];
extern Handle D_L08_00321978[1];
extern Handle D_L08_00321980[1];
extern Handle D_L08_00321988[1];
extern CurveSet D_L08_00321990[8];
extern CurveSet D_L08_002244B8;
extern CurveSet D_L08_00224500;
extern CurveSet D_L08_00224548;
extern CurveSet D_L08_00224590;
extern CurveSet D_L08_002245D8;
extern CurveSet D_L08_00224620;
extern CurveSet D_L08_00224668;
extern CurveSet D_L08_002246B0;
extern Handle D_L08_00321BD0[3];
extern unsigned int D_L08_00321BE8;
extern Handle D_L08_00321BF0[5];
extern Handle g_smSoundHandle[6];
extern Handle D_L08_00321C48[2];
extern Handle G_YetiSoundHandle[1];
extern unsigned int D_L08_00321C60;
extern unsigned int D_L08_00321C64;
extern unsigned int D_L08_00321C68;
extern unsigned int D_L08_00321C6C;
extern unsigned int D_L08_00321C70;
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

void func_L08_0E9DD8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L08_003218E8, 0.0f, 0.0f, 0.0f, 1.0f);
        D_L08_003218F8 = (SteeringTuning){ {
            { g_cvSpeedBrake, g_cvSpeedMax, 7.0f * (1.0f / 25.0f), 0.79188955f },
            {
                -10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f),
                30.0f * (1.0f / 25.0f), 0.36787945f
            },
            { -10.0f * (1.0f / 25.0f), 10.0f * (1.0f / 25.0f), 14.0f * (1.0f / 25.0f), 0.6270891f },
            {
                -10.0f * (1.0f / 25.0f) * (1.0f / 25.0f), 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f),
                2.0f * (1.0f / 25.0f), 0.935507f
            }
        } };
        D_L08_00321938 = (CameraTuning){
            .unk_08 = { { -0.5f, g_cvSpeedMax, g_cvSpeedBrake } },
            .unk_14 = 100.0f * (1.0f / 25.0f), .unk_18 = 100.0f * (1.0f / 25.0f),
            .unk_1C = 0.7853982f, .unk_20 = 0.3926991f, .unk_28 = 0.4f, .unk_2C = 0.9f,
            .unk_30 = D_L08_001EFF08, .unk_34 = D_L08_001EFF48
        };
        {
            Handle *element = g_csSoundHandle;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L08_00321978;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L08_00321980;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L08_00321988;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            CurveSet *entry = D_L08_00321990;
            *entry = (CurveSet){
                { D_L08_002244B8.curve[0], D_L08_002244B8.curve[1], D_L08_002244B8.curve[2] }
            };
            entry++;
            *entry = (CurveSet){
                { D_L08_00224500.curve[0], D_L08_00224500.curve[1], D_L08_00224500.curve[2] }
            };
            entry++;
            *entry = (CurveSet){
                { D_L08_00224548.curve[0], D_L08_00224548.curve[1], D_L08_00224548.curve[2] }
            };
            entry++;
            *entry = (CurveSet){
                { D_L08_00224590.curve[0], D_L08_00224590.curve[1], D_L08_00224590.curve[2] }
            };
            entry++;
            *entry = (CurveSet){
                { D_L08_002245D8.curve[0], D_L08_002245D8.curve[1], D_L08_002245D8.curve[2] }
            };
            entry++;
            *entry = (CurveSet){
                { D_L08_00224620.curve[0], D_L08_00224620.curve[1], D_L08_00224620.curve[2] }
            };
            entry++;
            *entry = (CurveSet){
                { D_L08_00224668.curve[0], D_L08_00224668.curve[1], D_L08_00224668.curve[2] }
            };
            entry++;
            *entry = (CurveSet){
                { D_L08_002246B0.curve[0], D_L08_002246B0.curve[1], D_L08_002246B0.curve[2] }
            };
            entry++;
        }
        {
            Handle *element = D_L08_00321BD0;
            int left = 2;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L08_00321BE8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        {
            Handle *element = D_L08_00321BF0;
            int left = 4;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = g_smSoundHandle;
            int left = 5;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = D_L08_00321C48;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        {
            Handle *element = G_YetiSoundHandle;
            int left = 0;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L08_00321C60 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
        D_L08_00321C64 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(20, -1, 0, 0, 0, 1, 0, 1, 10, 0);
        D_L08_00321C68 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 1, 1, 0, 1, 10, 0);
        D_L08_00321C6C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 1, 1, 0, 1, 10, 0);
        D_L08_00321C70 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, -1, 0, 0, 1, 1, 0, 3, 10, 2);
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
