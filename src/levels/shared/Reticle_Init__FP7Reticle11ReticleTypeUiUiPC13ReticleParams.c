/* Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams -- 900 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a reticle and picks the parameters and the two layer materials of its
 * type; a custom reticle takes its textures and parameters from the caller.
 */

typedef struct ReticleParams ReticleParams;

typedef struct Reticle {
    const ReticleParams *params; /* 0x00 */
    float innerAngle;           /* 0x04 */
    float outerAngle;           /* 0x08 */
    unsigned int state;         /* 0x0C */
    float timer;                /* 0x10 */
    int target;                 /* 0x14 */
    int targetType;             /* 0x18 */
    unsigned int innerMaterial; /* 0x1C */
    unsigned int outerMaterial; /* 0x20 */
    unsigned char locked;       /* 0x24 */
} Reticle;

extern const ReticleParams D_L01_002960C8;
extern const ReticleParams D_L01_00296108;
extern const ReticleParams D_L01_00296128;
extern const ReticleParams D_L01_002960E8;
extern const ReticleParams D_L01_00296148;
extern const ReticleParams D_L01_00296168;
extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

static __inline__ int IsInvalidType(int type)
{
    return type >= 8;
}

int Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *self, int type, unsigned int innerTexture,
    unsigned int outerTexture, const ReticleParams *params)
{
    if (IsInvalidType(type)) {
        return 0;
    }
    self->target = 0;
    self->state = 0;
    self->locked = 0;
    self->innerAngle = 0.0f;
    self->outerAngle = 0.0f;
    self->targetType = 0;
    switch (type) {
    case 0:
        self->params = &D_L01_002960C8;
        self->innerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[169], 0, 1, 1, 1, 0, 1, 10, 0);
        self->outerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[170], 0, 1, 1, 1, 0, 1, 10, 0);
        break;
    case 1:
        self->params = &D_L01_00296108;
        self->innerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[25], 0, 1, 1, 1, 0, 1, 10, 0);
        self->outerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[26], 0, 1, 1, 1, 0, 1, 10, 0);
        break;
    case 2:
        self->params = &D_L01_00296128;
        self->innerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[25], 0, 1, 1, 1, 0, 1, 10, 0);
        self->outerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[26], 0, 1, 1, 1, 0, 1, 10, 0);
        break;
    case 5:
        self->params = &D_L01_002960E8;
        self->innerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[169], 0, 1, 1, 1, 0, 1, 10, 0);
        self->outerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[26], 0, 1, 1, 1, 0, 1, 10, 0);
        break;
    case 3:
    case 4:
        self->params = &D_L01_00296148;
        self->innerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(10, g_ParticleTextureHandles[262], 0, 0, 1, 1, 0, 1, 10, 0);
        self->outerMaterial = 0;
        break;
    case 6:
        self->params = &D_L01_00296168;
        self->innerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[169], 0, 1, 1, 1, 0, 1, 10, 0);
        self->outerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[170], 0, 1, 1, 1, 0, 1, 10, 0);
        break;
    case 7:
        if (params == 0) {
            return 0;
        }
        self->params = params;
        self->innerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[innerTexture], 0, 0, 1, 1, 0, 1, 10, 0);
        if (outerTexture != 0) {
            self->outerMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[outerTexture], 0, 0, 1, 1, 0, 1, 10, 0);
        } else {
            self->outerMaterial = 0;
        }
        break;
    }
    return 1;
}
