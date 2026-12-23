/* DistortWave_RefreshConfig__FP17DistortWaveConfig -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the sine and the cosine of the angle a wave turns in one frame,
 * from the number of frames of a full turn.
 */

extern float cosf(float x);
extern float sqrtf(float x);

typedef struct DistortWaveConfig {
    char pad_00[0x18];
    unsigned int period;                    /* 0x18 */
    char pad_1C[0x24];
    float sinStep;                          /* 0x40 */
    float cosStep;                          /* 0x44 */
} DistortWaveConfig;

/* The sine of an angle of a half turn at most, from its cosine. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    return angle < 0.0f ? -sine : sine;
}

void DistortWave_RefreshConfig__FP17DistortWaveConfig(DistortWaveConfig *config)
{
    float angle = 6.2831855f / (float)config->period;
    float cosine = cosf(angle);
    float sine = SinFromCos(angle, cosine);

    config->cosStep = cosine;
    config->sinStep = sine;
}
