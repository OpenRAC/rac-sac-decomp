/* DistortPulse_RefreshConfig__FP18DistortPulseConfig -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the sine and the cosine of the angle a pulse turns in one frame, from the
 * number of frames of a full turn.
 */

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

extern float cosf(float x);

typedef struct DistortPulseConfig {
    char pad_00[0x18];
    unsigned int period;                    /* 0x18 */
    char pad_1C[0x20];
    float sinStep;                          /* 0x3C */
    float cosStep;                          /* 0x40 */
} DistortPulseConfig;

/* The sine of an angle of a half turn at most, from its cosine. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    return angle < 0.0f ? -sine : sine;
}

void DistortPulse_RefreshConfig__FP18DistortPulseConfig(DistortPulseConfig *config)
{
    float angle = 6.2831855f / (float)config->period;
    float cosine = cosf(angle);
    float sine = SinFromCos(angle, cosine);

    config->cosStep = cosine;
    config->sinStep = sine;
}
