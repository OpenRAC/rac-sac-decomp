/* func_L28_0FE690 -- 1228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static initialisation of the level's effects translation unit: runs the
 * constructors of its global objects in declaration order (materials, sound
 * handles, lightning bolt configurations, effect types).
 */

typedef struct SOUND_ASSET_HANDLE {
    int bank;                               /* 0x00 */
    unsigned int id;                        /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct EffectType {
    int unk_00;                             /* 0x00 */
    const void *vtable;                     /* 0x04 */
} EffectType;

typedef struct OrientedState {
    char pad_00[0x5C];
    Vec4 orientation;                       /* 0x5C */
} OrientedState;

/* The look of one electric arc. */
typedef struct ArcConfig {
    float unk_00;                           /* 0x00 */
    float unk_04;                           /* 0x04 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    float unk_10;                           /* 0x10 */
    float unk_14;                           /* 0x14 */
    int unk_18;                             /* 0x18 */
    unsigned int startColor;                /* 0x1C */
    float unk_20;                           /* 0x20 */
    unsigned int middleColor;               /* 0x24 */
    float unk_28;                           /* 0x28 */
    unsigned int endColor;                  /* 0x2C */
    float unk_30;                           /* 0x30 */
} ArcConfig;

typedef struct ClampConfig {
    int unk_00;                             /* 0x00 */
    const void *unk_04;                     /* 0x04 */
    float clampDistance;                    /* 0x08 */
} ClampConfig;

typedef struct TuningValues {
    float unk_00;                           /* 0x00 */
    float unk_04;                           /* 0x04 */
    char pad_08[0x24];
    float unk_2C;                           /* 0x2C */
} TuningValues;

extern Vec4 D_L28_00338C20;
extern OrientedState g_cutcam_endblend_context;
extern const char D_L28_0023C0A0[];
extern int D_L28_00338C9C;
extern int D_L28_00338CA0;
extern SOUND_ASSET_HANDLE G_nullSoundAssetHandle;
extern SOUND_ASSET_HANDLE D_L28_00338CA8[5];
extern ArcConfig D_L28_00338CD0[4];
extern const unsigned int D_L28_0023C1F8[4];
extern SOUND_ASSET_HANDLE D_L28_00338DA0;
extern SOUND_ASSET_HANDLE D_L28_00338DA8;
extern SOUND_ASSET_HANDLE D_L28_00338DB0;
extern const TuningValues D_L28_0023C848;
extern float D_L28_00338DB8;
extern float D_L28_00338DBC;
extern SOUND_ASSET_HANDLE D_L28_00338DC0[2];
extern SOUND_ASSET_HANDLE D_L28_00338DD0;
extern EffectType g_electric_for_init;
extern EffectType LightningTreeType;
extern EffectType D_L28_00338DE8;
extern EffectType MobyShockedType;
extern SOUND_ASSET_HANDLE D_L28_00338DF8[2];
extern ClampConfig D_L28_00338E08;
extern ClampConfig D_L28_00338E18;
extern const char D_L28_0023D210[];
extern const char D_L28_002053F0[];
extern const float G_yClampDist;
extern const char _vt$10EffectType[];
extern const char _vt$14ElectricEffect[];
extern const char _vt$17LightningTreeType[];
extern const char _vt$23MobyColorAndFlashEffect[];
extern const char _vt$15MobyShockedType[];

extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);

static __inline__ void SoundHandle_Init(SOUND_ASSET_HANDLE *handle)
{
    handle->bank = 0;
    handle->id = -1;
}

static __inline__ void Vec4_Init(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void OrientedState_Init(OrientedState *self)
{
    Vec4_Init(&self->orientation, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void EffectType_Init(EffectType *type)
{
    type->vtable = _vt$10EffectType;
    EffectsManager_AddEffectType__FP10EffectType(type);
}

void func_L28_0FE690(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L28_00338C20, 0.0f, 0.0f, 0.0f, 1.0f);
        OrientedState_Init(&g_cutcam_endblend_context);
        D_L28_00338C9C = SIG_CalcCaseInsensitiveSignature__FPCc(D_L28_0023C0A0);
        D_L28_00338CA0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        {
            SOUND_ASSET_HANDLE *entry = D_L28_00338CA8;
            *entry = G_nullSoundAssetHandle;
            entry++;
            SoundHandle_Init(entry);
            entry++;
            SoundHandle_Init(entry);
            entry++;
            SoundHandle_Init(entry);
            entry++;
            SoundHandle_Init(entry);
        }
        {
            ArcConfig *entry = D_L28_00338CD0;
            *entry = (ArcConfig){
                1.5f, 1.5f, 6.0f, 6.0f, 0.1f, 0.1f, 10,
                D_L28_0023C1F8[0] & 0xFFFFFF, 0.1f, D_L28_0023C1F8[0], 0.9f, D_L28_0023C1F8[0], 0.01f
            };
            entry++;
            *entry = (ArcConfig){
                1.5f, 1.5f, 0.1f, 0.1f, 6.0f, 6.0f, 10,
                D_L28_0023C1F8[1] & 0xFFFFFF, 0.1f, D_L28_0023C1F8[1], 0.9f, D_L28_0023C1F8[1], 0.01f
            };
            entry++;
            *entry = (ArcConfig){
                1.5f, 1.5f, 0.1f, 0.1f, 6.0f, 6.0f, 10,
                D_L28_0023C1F8[2] & 0xFFFFFF, 0.1f, D_L28_0023C1F8[2], 0.9f, D_L28_0023C1F8[2], 0.01f
            };
            entry++;
            *entry = (ArcConfig){
                1.0f, 1.0f, 0.1f, 0.1f, 6.0f, 6.0f, 10,
                D_L28_0023C1F8[3] & 0xFFFFFF, 0.1f, D_L28_0023C1F8[3], 0.9f, D_L28_0023C1F8[3], 0.01f
            };
        }
        SoundHandle_Init(&D_L28_00338DA0);
        SoundHandle_Init(&D_L28_00338DA8);
        SoundHandle_Init(&D_L28_00338DB0);
        D_L28_00338DB8 = D_L28_0023C848.unk_04;
        D_L28_00338DBC = D_L28_0023C848.unk_2C;
        {
            SOUND_ASSET_HANDLE *element = D_L28_00338DC0;
            int left = 1;
            while (left != -1) {
                SoundHandle_Init(element);
                element++;
                left--;
            }
        }
        D_L28_00338DD0 = G_nullSoundAssetHandle;
        EffectType_Init(&g_electric_for_init);
        g_electric_for_init.vtable = _vt$14ElectricEffect;
        EffectType_Init(&LightningTreeType);
        LightningTreeType.vtable = _vt$17LightningTreeType;
        EffectType_Init(&D_L28_00338DE8);
        D_L28_00338DE8.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&MobyShockedType);
        MobyShockedType.vtable = _vt$15MobyShockedType;
        {
            SOUND_ASSET_HANDLE *element = D_L28_00338DF8;
            int left = 1;
            while (left != -1) {
                SoundHandle_Init(element);
                element++;
                left--;
            }
        }
        D_L28_00338E08 = (ClampConfig){1, D_L28_0023D210, G_yClampDist};
        D_L28_00338E18 = (ClampConfig){3, D_L28_002053F0, G_yClampDist};
    }
}
