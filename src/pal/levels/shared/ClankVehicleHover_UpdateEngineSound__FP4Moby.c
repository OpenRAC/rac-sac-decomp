/* ClankVehicleHover_UpdateEngineSound__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blends the sound of the engine by the speed of the vehicle. The clamped value is
 * also written back to memory, where it is not read again.
 */

typedef struct SoundCrossfaderConfig SoundCrossfaderConfig;
typedef struct SoundCrossfader { int data[5]; } SoundCrossfader;

typedef struct VehicleVars {
    char pad_000[0x2C];
    float speed;                    /* 0x02C */
    char pad_030[0x194];
    SoundCrossfader engine;         /* 0x1C4 */
} VehicleVars;

typedef struct Moby {
    char pad_00[0x58];
    VehicleVars *vars;              /* 0x58 */
} Moby;

extern const SoundCrossfaderConfig D_L17_001FABF0;

extern void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(
    SoundCrossfader *fader, const SoundCrossfaderConfig *config, float speed);

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ float Clamp01(float value)
{
    float low = 0.0f;
    float high = 1.0f;

    value = *Clamp(&value, &low, &high);
    return value;
}

void ClankVehicleHover_UpdateEngineSound__FP4Moby(Moby *self)
{
    VehicleVars *vars = self->vars;
    float amount = Clamp01((vars->speed - 10.0f * 0.44704f * (1.0f / 25.0f)) / (40.0f * 0.44704f * (1.0f / 25.0f) - 10.0f * 0.44704f * (1.0f / 25.0f)));

    SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&vars->engine, &D_L17_001FABF0, amount);
}
