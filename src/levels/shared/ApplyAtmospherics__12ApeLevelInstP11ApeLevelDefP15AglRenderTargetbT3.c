/* ApplyAtmospherics__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetbT3 -- 1120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the camera, fog, post-processing and stencil shadow settings of a
 * level definition to the render target.  Each group is applied when the
 * definition sets it or when the caller forces all of them.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct ApeRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} ApeRGBA;

typedef struct Vec3 {
    float x;
    float y;
    float z;
    float w;
} Vec3;

typedef struct ApeLevelDef {
    char pad_00[0x1B0];
    unsigned char shadowSet;                /* 0x1B0 */
    char pad_1B1[7];
    float shadowIntensity;                  /* 0x1B8 */
    float shadowFarZCull;                   /* 0x1BC */
    int shadowAlgorithm;                    /* 0x1C0 */
    float shadowAngleLimit;                 /* 0x1C4 */
    char pad_1C8[8];
    u128 shadowLightVector;                 /* 0x1D0 */
    unsigned char fogSet;                   /* 0x1E0 */
    unsigned char fogEnabled[2];            /* 0x1E1 */
    float fogNear[2];                       /* 0x1E4 */
    float fogFar[2];                        /* 0x1EC */
    ApeRGBA fogColours[2];                  /* 0x1F4 */
    int fogModes[2];                        /* 0x1FC */
    unsigned char bloomSet;                 /* 0x204 */
    unsigned char bloomEnabled;             /* 0x205 */
    float bloomStrength;                    /* 0x208 */
    ApeRGBA bloomColour;                    /* 0x20C */
    unsigned char blurSet;                  /* 0x210 */
    unsigned char blurEnabled;              /* 0x211 */
    float blurStrength;                     /* 0x214 */
    unsigned char blurPasses;               /* 0x218 */
    unsigned char depthSet;                 /* 0x219 */
    unsigned char depthEnabled;             /* 0x21A */
    float depthStrength;                    /* 0x21C */
    ApeRGBA depthColour;                    /* 0x220 */
    int depthNear;                          /* 0x224 */
    int depthFar;                           /* 0x228 */
    unsigned char radialBlurSet;            /* 0x22C */
    unsigned char radialBlurUsed;           /* 0x22D */
    unsigned char radialBlurValue;          /* 0x22E */
    float radialBlurStrength;               /* 0x230 */
    char pad_234[4];
    unsigned char motionSet;                /* 0x238 */
    unsigned char motionEnabled;            /* 0x239 */
    unsigned char motionPasses;             /* 0x23A */
    float motionStrength;                   /* 0x23C */
    unsigned char warpSet;                  /* 0x240 */
    unsigned char warpEnabled;              /* 0x241 */
    float warpAmplitude[2];                 /* 0x244 */
    float warpFrequency[2];                 /* 0x24C */
    int warpGridX;                          /* 0x254 */
    int warpGridY;                          /* 0x258 */
    ApeRGBA warpColour;                     /* 0x25C */
} ApeLevelDef;

/* One fog layer of the render target. */
typedef struct AglFog {
    unsigned char enabled;                  /* 0x00 */
    unsigned char mode;                     /* 0x01 */
    ApeRGBA colour;                         /* 0x02 */
    float nearZ;                            /* 0x08 */
    float farZ;                             /* 0x0C */
} AglFog;

/* The post-processing effects; each starts with its enable flag. */
typedef struct AglBloom {
    unsigned char enabled;                  /* 0x00 */
    char pad_01[0x1F];
    Vec3 colour;                            /* 0x20 */
    float strength;                         /* 0x30 */
} AglBloom;

typedef struct AglBlur {
    unsigned char enabled;                  /* 0x00 */
    char pad_01[0x13];
    unsigned char passes;                   /* 0x14 */
    char pad_15[7];
    float strength;                         /* 0x1C */
} AglBlur;

typedef struct AglMotionBlur {
    unsigned char enabled;                  /* 0x00 */
    char pad_01[0x13];
    unsigned char passes;                   /* 0x14 */
    float strength;                         /* 0x18 */
} AglMotionBlur;

typedef struct AglRadialBlur {
    unsigned char enabled;                  /* 0x00 */
    char pad_01[0x13];
    unsigned char value;                    /* 0x14 */
    char pad_15[7];
    float strength;                         /* 0x1C */
} AglRadialBlur;

typedef struct AglDepthTint {
    unsigned char enabled;                  /* 0x00 */
    char pad_01[0x13];
    float strength;                         /* 0x14 */
    char pad_18[8];
    Vec3 colour;                            /* 0x20 */
    int farZ;                               /* 0x30 */
    int nearZ;                              /* 0x34 */
} AglDepthTint;

typedef struct AglScreenWarp {
    unsigned char enabled;                  /* 0x0000 */
    char pad_01[0x1657];
    float amplitude[2];                     /* 0x1658 */
    float frequency[2];                     /* 0x1660 */
    ApeRGBA colour;                         /* 0x1668 */
} AglScreenWarp;

typedef struct AglPostProc {
    AglBloom *bloom;                        /* 0x00 */
    AglBlur *blur;                          /* 0x04 */
    AglMotionBlur *motionBlur;              /* 0x08 */
    AglRadialBlur *radialBlur;              /* 0x0C */
    AglDepthTint *depthTint;                /* 0x10 */
    void *field_14;                         /* 0x14 */
    AglScreenWarp *screenWarp;              /* 0x18 */
} AglPostProc;

typedef struct AglRenderTarget {
    char pad_00[0x54];
    AglFog fog[2];                          /* 0x54 */
    char pad_74[0x84];
    AglPostProc *postProc;                  /* 0xF8 */
} AglRenderTarget;

extern void LoadSceneFiles__12ApeLevelInstP11ApeLevelDef(void *self, ApeLevelDef *def);
extern void SetCamera__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetb(void *self, ApeLevelDef *def, AglRenderTarget *target, int force);
extern unsigned char ApeClamp__H3ZUcZiZi_RCX01RCX11RCX21_X01(const unsigned char *value, const int *minimum, const int *maximum);
extern float ApeClamp__H3ZfZfZf_RCX01RCX11RCX21_X01(const float *value, const float *minimum, const float *maximum);
extern void SetGridDim__25AglPostProcScreenWarpBaseUcUc(AglScreenWarp *self, unsigned char x, unsigned char y);
extern void SetShadowIntensity__23AglStencilShadowMgrBasef(float intensity);
extern void SetShadowAlgorithm__23AglStencilShadowMgrBase18AglShadowAlgorithm(int algorithm);
extern void SetLightAngleLimit__23AglStencilShadowMgrBasef(float limit);
extern void SetShadowFarZCull__23AglStencilShadowMgrBasef(float farZ);
extern u128 _23AglStencilShadowMgrBase$s_lightVector;

static __inline__ AglFog *GetFog(AglRenderTarget *target, unsigned char layer)
{
    return &target->fog[layer];
}

static __inline__ void SetFogMode(AglFog *fog, unsigned char mode)
{
    fog->mode = mode;
    if (mode == 0) fog->mode = 1;
}

static __inline__ void SetColour(Vec3 *dst, ApeRGBA colour)
{
    dst->x = colour.r;
    dst->y = colour.g;
    dst->z = colour.b;
}

static __inline__ void SetVec3(Vec3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void SetPair(float *dst, float x, float y)
{
    dst[0] = x;
    dst[1] = y;
}

/* The colour as one packed word, alpha in the top byte and blue in the lowest. */
static __inline__ unsigned int PackColour(ApeRGBA colour)
{
    unsigned int packed = colour.r << 16;

    packed |= colour.g << 8;
    packed |= colour.b;
    packed |= colour.a << 24;
    return packed;
}

static __inline__ void UnpackColour(ApeRGBA *dst, unsigned int packed)
{
    dst->b = packed;
    dst->g = packed >> 8;
    dst->r = packed >> 16;
    dst->a = packed >> 24;
}

static __inline__ float Max(float a, float b)
{
    return a - b >= 0.0f ? a : b;
}

static __inline__ unsigned char ClampByte(unsigned char value, int minimum, int maximum)
{
    return ApeClamp__H3ZUcZiZi_RCX01RCX11RCX21_X01(&value, &minimum, &maximum);
}

static __inline__ float ClampFloat(float value, float minimum, float maximum)
{
    return ApeClamp__H3ZfZfZf_RCX01RCX11RCX21_X01(&value, &minimum, &maximum);
}

void ApplyAtmospherics__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetbT3(void *self, ApeLevelDef *def, AglRenderTarget *target, int force, int skipLoad)
{
    int i;

    if (!skipLoad) LoadSceneFiles__12ApeLevelInstP11ApeLevelDef(self, def);
    SetCamera__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetb(self, def, target, force);
    if (force || def->fogSet) {
        for (i = 0; i < 2; i++) {
            AglFog *fog = GetFog(target, i);

            fog->enabled = def->fogEnabled[i];
            fog->nearZ = def->fogNear[i];
            fog->farZ = def->fogFar[i];
            fog->colour = def->fogColours[i];
            SetFogMode(fog, def->fogModes[i]);
        }
    }
    if (force || def->bloomSet) {
        AglBloom *bloom = target->postProc->bloom;

        bloom->enabled = def->bloomEnabled;
        bloom->strength = def->bloomStrength;
        SetColour(&bloom->colour, def->bloomColour);
    }
    if (force || def->blurSet) {
        AglBlur *blur = target->postProc->blur;

        blur->enabled = def->blurEnabled;
        blur->strength = Max(def->blurStrength, 0.0f);
        blur->passes = ClampByte(def->blurPasses, 1, 5);
    }
    if (force || def->depthSet) {
        AglDepthTint *tint = target->postProc->depthTint;
        ApeRGBA colour;

        tint->enabled = def->depthEnabled;
        tint->strength = ClampFloat(def->depthStrength, 0.0f, 1.0f);
        colour = def->depthColour;
        SetVec3(&tint->colour, colour.r, colour.g, colour.b);
        tint->nearZ = def->depthNear;
        tint->farZ = def->depthFar;
    }
    if (force || def->radialBlurSet) {
        AglRadialBlur *blur = target->postProc->radialBlur;

        blur->enabled = def->radialBlurUsed;
        blur->value = def->radialBlurValue;
        blur->strength = ClampFloat(def->radialBlurStrength, 0.0f, 1.0f);
    }
    if (force || def->motionSet) {
        AglMotionBlur *blur = target->postProc->motionBlur;

        blur->enabled = def->motionEnabled;
        blur->passes = ClampByte(def->motionPasses, 1, 5);
        blur->strength = ClampFloat(def->motionStrength, 0.0f, 1.0f);
    }
    if (force || def->warpSet) {
        AglScreenWarp *warp = target->postProc->screenWarp;

        warp->enabled = def->warpEnabled;
        SetGridDim__25AglPostProcScreenWarpBaseUcUc(warp, def->warpGridX, def->warpGridY);
        SetPair(warp->amplitude, def->warpAmplitude[0], def->warpAmplitude[1]);
        SetPair(warp->frequency, def->warpFrequency[0], def->warpFrequency[1]);
        UnpackColour(&warp->colour, PackColour(def->warpColour));
    }
    if (force || def->shadowSet) {
        SetShadowIntensity__23AglStencilShadowMgrBasef(def->shadowIntensity);
        SetShadowAlgorithm__23AglStencilShadowMgrBase18AglShadowAlgorithm(def->shadowAlgorithm);
        SetLightAngleLimit__23AglStencilShadowMgrBasef(def->shadowAngleLimit);
        _23AglStencilShadowMgrBase$s_lightVector = def->shadowLightVector;
        SetShadowFarZCull__23AglStencilShadowMgrBasef(def->shadowFarZCull);
    }
}
