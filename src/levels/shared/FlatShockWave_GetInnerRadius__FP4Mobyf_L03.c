/* FlatShockWave_GetInnerRadius__FP4Mobyf -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the radius of the hole in the middle of the shock wave for a given
 * scale of the wave, never less than zero.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WaveConfig {
    float duration;                     /* 0x00 */
    char pad_04[0x24];
    float startScale;                   /* 0x28 */
    float endScale;                     /* 0x2C */
    char pad_30[0x14];
    float height;                       /* 0x44 */
    float innerRatio;                   /* 0x48 */
} WaveConfig;

typedef struct WaveState {
    char pad_00[0x230];
    const WaveConfig *config;           /* 0x230 */
    char pad_234[4];
    float thickness;                    /* 0x238 */
} WaveState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                 /* 0x45 */
    unsigned char phase;                /* 0x46 */
    char pad_47[0x11];
    WaveState *state;                   /* 0x58 */
    char pad_5C[0x14];
    float timer;                        /* 0x70 */
} Moby;

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

float FlatShockWave_GetInnerRadius__FP4Mobyf(Moby *self, float scale)
{
    WaveState *state = self->state;
    const WaveConfig *config = state->config;
    float inner = scale - state->thickness * (config->endScale - config->startScale) * config->duration;
    float zero = 0.0f;

    return *Max(&inner, &zero) * config->innerRatio;
}
