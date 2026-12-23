/* func_L20_100198 -- 1076 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static initialisation of the level's unity-build translation unit: runs the
 * constructors of its global objects in declaration order (orientation
 * constants, sound handles, effect parameters, effect types).
 */

typedef struct Handle { void *object; unsigned int id; } Handle;
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct EffectType { int unk_00; const void *vtable; } EffectType;

typedef struct OrientedState {
    char pad_00[0x5C];
    Vec4 unk_5C;
} OrientedState;

typedef struct EffectParams {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    float unk_10;
    float unk_14;
    int unk_18;
    unsigned int unk_1C;
    float unk_20;
    unsigned int unk_24;
    float unk_28;
    unsigned int unk_2C;
    float unk_30;
} EffectParams;

extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void EffectsManager_AddEffectType__FP10EffectType(EffectType *type);
extern void *memset(void *dst, int value, unsigned int size);

extern const char D_L20_0023DCD0[];
extern Vec4 D_L20_0033A8A0;
extern OrientedState g_cutcam_endblend_context;
extern int D_L20_0033A91C;
extern int D_L20_0033A920;
extern Handle G_nullSoundAssetHandle;
extern Handle D_L20_0033A928[5];
extern EffectParams D_L20_0033A950[4];
extern const unsigned int D_L20_0023DE58[4];
extern Handle D_L20_0033AA20;
extern Handle D_L20_0033AA28[4];
extern Handle D_L20_0033AA48;
extern Handle D_L20_0033AA50[2];
extern Handle D_L20_0033AA60;
extern EffectType g_electric_for_init;
extern EffectType LightningTreeType;
extern EffectType D_L20_0033AA78;
extern EffectType MobyShockedType;
extern const char _vt$10EffectType[];
extern const char _vt$14ElectricEffect[];
extern const char _vt$17LightningTreeType[];
extern const char _vt$23MobyColorAndFlashEffect[];
extern const char _vt$15MobyShockedType[];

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

static __inline__ void EffectType_Init(EffectType *type)
{
    type->vtable = _vt$10EffectType;
    EffectsManager_AddEffectType__FP10EffectType(type);
}

static __inline__ void OrientedState_Init(OrientedState *self)
{
    Vec4_Init(&self->unk_5C, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void EffectParams_Init(EffectParams *self, float length, float startWidth, float endWidth, int color)
{
    memset(self, 0, sizeof(*self));
    self->unk_00 = length;
    self->unk_04 = length;
    self->unk_08 = startWidth;
    self->unk_0C = startWidth;
    self->unk_10 = endWidth;
    self->unk_14 = endWidth;
    self->unk_18 = 10;
    self->unk_1C = D_L20_0023DE58[color] & 0xFFFFFF;
    self->unk_20 = 0.1f;
    self->unk_24 = D_L20_0023DE58[color];
    self->unk_28 = 0.9f;
    self->unk_2C = D_L20_0023DE58[color];
    self->unk_30 = 0.01f;
}

void func_L20_100198(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Vec4_Init(&D_L20_0033A8A0, 0.0f, 0.0f, 0.0f, 1.0f);
        OrientedState_Init(&g_cutcam_endblend_context);
        D_L20_0033A91C = SIG_CalcCaseInsensitiveSignature__FPCc(D_L20_0023DCD0);
        D_L20_0033A920 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -2, 0, 0, 0, 0, 0, 0, 8, 2);
        {
            Handle *element = D_L20_0033A928;
            *element = G_nullSoundAssetHandle;
            element++;
            Handle_Init(element);
            element++;
            Handle_Init(element);
            element++;
            Handle_Init(element);
            element++;
            Handle_Init(element);
        }
        {
            EffectParams *entry = D_L20_0033A950;
            EffectParams_Init(entry, 1.5f, 6.0f, 0.1f, 0);
            entry++;
            EffectParams_Init(entry, 1.5f, 0.1f, 6.0f, 1);
            entry++;
            EffectParams_Init(entry, 1.5f, 0.1f, 6.0f, 2);
            entry++;
            EffectParams_Init(entry, 1.0f, 0.1f, 6.0f, 3);
        }
        Handle_Init(&D_L20_0033AA20);
        {
            Handle *element = D_L20_0033AA28;
            int left = 3;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        Handle_Init(&D_L20_0033AA48);
        {
            Handle *element = D_L20_0033AA50;
            int left = 1;
            while (left != -1) {
                Handle_Init(element);
                element++;
                left--;
            }
        }
        D_L20_0033AA60 = G_nullSoundAssetHandle;
        EffectType_Init(&g_electric_for_init);
        g_electric_for_init.vtable = _vt$14ElectricEffect;
        EffectType_Init(&LightningTreeType);
        LightningTreeType.vtable = _vt$17LightningTreeType;
        EffectType_Init(&D_L20_0033AA78);
        D_L20_0033AA78.vtable = _vt$23MobyColorAndFlashEffect;
        EffectType_Init(&MobyShockedType);
        MobyShockedType.vtable = _vt$15MobyShockedType;
    }
}
