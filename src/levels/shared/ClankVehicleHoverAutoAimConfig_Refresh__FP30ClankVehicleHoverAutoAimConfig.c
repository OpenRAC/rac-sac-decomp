/* ClankVehicleHoverAutoAimConfig_Refresh__FP30ClankVehicleHoverAutoAimConfig -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the sine and cosine of the aiming angle after the angle was changed.
 */

typedef struct ClankVehicleHoverAutoAimConfig {
    float unk_00;                   /* 0x00 */
    float angle;                    /* 0x04 */
    float unk_08;                   /* 0x08 */
    float sine;                     /* 0x0C */
    float cosine;                   /* 0x10 */
} ClankVehicleHoverAutoAimConfig;

extern float cosf(float x);
extern float sqrtf(float x);

/* The sine follows from the cosine and takes the sign of the angle. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *cosine = c;
    *sine = s;
}

void ClankVehicleHoverAutoAimConfig_Refresh__FP30ClankVehicleHoverAutoAimConfig(ClankVehicleHoverAutoAimConfig *config)
{
    SinCos(config->angle, &config->sine, &config->cosine);
}
