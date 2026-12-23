/* GCSLASER_RefreshConfig__FP15GCSLASER_Config -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the textures and materials of a laser configuration and computes
 * its inverse durations and total texture repeats.
 */

typedef struct FLARE_ClusterConfig {
    float baseSize;     /* 0x00 */
    char pad_04[0x94];  /* 0x04 */
} FLARE_ClusterConfig;

typedef struct LaserLayer {
    int texture;            /* 0x00 */
    unsigned int material;  /* 0x04 */
    char pad_08[8];         /* 0x08 */
    float scaleU;           /* 0x10 */
    float scaleV;           /* 0x14 */
    char pad_18[8];         /* 0x18 */
} LaserLayer;

typedef struct GCSLASER_Config {
    float growTime;             /* 0x00 */
    float holdTime;             /* 0x04 */
    float fadeTime;             /* 0x08 */
    char pad_0C[0x10];          /* 0x0C */
    LaserLayer *layers;         /* 0x1C */
    int layerCount;             /* 0x20 */
    char pad_24[0x10];          /* 0x24 */
    float totalScaleU;          /* 0x34 */
    float totalScaleV;          /* 0x38 */
    char pad_3C[0x30];          /* 0x3C */
    unsigned int beamMaterial;  /* 0x6C */
    int beamTexture;            /* 0x70 */
    unsigned int glowMaterial;  /* 0x74 */
    int glowTexture;            /* 0x78 */
    FLARE_ClusterConfig flare;  /* 0x7C */
    float invGrowTime;          /* 0x114 */
    float invHoldTime;          /* 0x118 */
    float invFadeTime;          /* 0x11C */
} GCSLASER_Config;

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void FLARE_RefreshConfig__FP19FLARE_ClusterConfigi(FLARE_ClusterConfig *config, int count);

void GCSLASER_RefreshConfig__FP15GCSLASER_Config(GCSLASER_Config *self)
{
    int i;
    int count;

    self->invGrowTime = 1.0f / self->growTime;
    self->invHoldTime = 1.0f / self->holdTime;
    self->invFadeTime = 1.0f / self->fadeTime;
    self->totalScaleU = 1.0f;
    self->totalScaleV = 1.0f;
    count = self->layerCount;
    for (i = 0; i < count; i++) {
        LaserLayer *layer = &self->layers[i];

        layer->material = DRAW_SetMaterialTexHandle__FUii(layer->material, g_ParticleTextureHandles[layer->texture]);
        self->totalScaleU *= layer->scaleU;
        self->totalScaleV *= layer->scaleV;
    }
    self->beamMaterial = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(
        DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(
            DRAW_SetMaterialTexHandle__FUii(self->beamMaterial, g_ParticleTextureHandles[self->beamTexture]), 7), 0);
    self->glowMaterial = DRAW_SetMaterialTexHandle__FUii(self->glowMaterial, g_ParticleTextureHandles[self->glowTexture]);
    FLARE_RefreshConfig__FP19FLARE_ClusterConfigi(&self->flare, 2);
}
