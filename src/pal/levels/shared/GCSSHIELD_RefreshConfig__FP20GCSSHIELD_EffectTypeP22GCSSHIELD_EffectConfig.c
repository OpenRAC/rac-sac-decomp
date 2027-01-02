/* GCSSHIELD_RefreshConfig__FP20GCSSHIELD_EffectTypeP22GCSSHIELD_EffectConfig -- 408 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares a shield effect type from its configuration: the rates of its phases, the
 * materials of its three parts and the spring that moves the shield.
 */

typedef struct GCSSHIELD_SparkEmitterConfig {
    char pad_00[0xA8];
} GCSSHIELD_SparkEmitterConfig;

typedef struct GCSSHIELD_SparkConfig {
    float duration;                         /* 0x00 */
    char pad_04[0x10];
    GCSSHIELD_SparkEmitterConfig emitter;   /* 0x14 */
} GCSSHIELD_SparkConfig;

typedef struct SpringCoef {
    float coef[4];
} SpringCoef;

typedef struct GCSSHIELD_EffectConfig {
    int unk_00;
    int lifetime;                           /* 0x004 */
    GCSSHIELD_SparkConfig sparks[2];        /* 0x008 */
    int shieldTexture;                      /* 0x180 */
    unsigned int shieldMaterial;            /* 0x184 */
    char pad_188[0x24];
    float hitDuration;                      /* 0x1AC */
    float springStiffness;                  /* 0x1B0 */
    float springDamping;                    /* 0x1B4 */
    char pad_1B8[0x14];
    int glowTexture;                        /* 0x1CC */
    unsigned int glowMaterial;              /* 0x1D0 */
    char pad_1D4[8];
    int flashTexture;                       /* 0x1DC */
    unsigned int flashMaterial;             /* 0x1E0 */
    char pad_1E4[8];
    float hitRate;                          /* 0x1EC */
    SpringCoef spring;                      /* 0x1F0 */
} GCSSHIELD_EffectConfig;

typedef struct GCSSHIELD_EffectType {
    int unk_00;
    float sparkRate[2];                     /* 0x04 */
    int unk_0C;
    float rate;                             /* 0x10 */
} GCSSHIELD_EffectType;

extern int g_ParticleTextureHandles[];
extern void GCSSHIELD_RefreshConfig__FP28GCSSHIELD_SparkEmitterConfig(GCSSHIELD_SparkEmitterConfig *config);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(SpringCoef *spring, float stiffness, float damping, float step);

static __inline__ float Reciprocal(float x)
{
    return 1.0f / x;
}

static __inline__ void SetupMaterial(unsigned int *material, int texture, int format)
{
    *material = DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(
        DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(
            DRAW_SetMaterialTexHandle__FUii(*material, g_ParticleTextureHandles[texture]), format), 0);
}

void GCSSHIELD_RefreshConfig__FP20GCSSHIELD_EffectTypeP22GCSSHIELD_EffectConfig(
    GCSSHIELD_EffectType *type, GCSSHIELD_EffectConfig *config)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        GCSSHIELD_RefreshConfig__FP28GCSSHIELD_SparkEmitterConfig(&config->sparks[i].emitter);
        type->sparkRate[i] = Reciprocal(config->sparks[i].duration);
    }
    type->rate = Reciprocal((float)config->lifetime);
    SetupMaterial(&config->shieldMaterial, config->shieldTexture, 7);
    SetupMaterial(&config->glowMaterial, config->glowTexture, 5);
    SetupMaterial(&config->flashMaterial, config->flashTexture, 5);
    config->hitRate = Reciprocal(config->hitDuration);
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(&config->spring, config->springStiffness,
        config->springDamping, 1.0f / 25.0f);
}
