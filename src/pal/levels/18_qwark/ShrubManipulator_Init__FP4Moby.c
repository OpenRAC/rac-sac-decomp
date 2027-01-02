/* ShrubManipulator_Init__FP4Moby -- 1620 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Links the shrubs of a manipulator, saves their positions and moves them to
 * their place on the wave, then derives the rotation, wave and scale steps.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1B7F80.c.
 */

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    Matrix *matrix;
} ShrubLink;

typedef struct {
    ShrubLink links[8];
    float degrees[3];
    float angles[3];
    float amplitudes[3];
    float phases[3];
    float wave_time;
    float phase_step;
    float shape;
    float waveform;
    float scale_time;
    float scale_step;
    float scale_limit;
    float scale_clock;
    float percents[3][8];
    float phase_offsets[3][8];
    float origins[3][8];
    Matrix *parts[8];
    Matrix scale_matrix;
    float setting_1F0;
    float setting_1F4;
    float alternate_scale;
    unsigned int part_count;
} Manipulator;

typedef struct {
    char pad_00[0x54];
    Manipulator *data;
    char pad_58[0x1E];
    unsigned char setting_76;
    unsigned char setting_77;
} Moby;

extern float fabsf(float x);
extern int MOBY_InitShrubLink__FP9ShrubLink(ShrubLink *link);
extern float ShrubManipulator_Move__Ffff(float amplitude, float phase, float waveform);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ float ClampUnit(const float *value)
{
    float low = 0.0f;
    float high = 1.0f;

    return *Clamp(value, &low, &high);
}

static __inline__ float ClampPercent(float value)
{
    float fraction = value * 0.01f;
    float low = 0.0f;
    float high = 1.0f;

    return *Clamp(&fraction, &low, &high);
}

static __inline__ float WrapPhase(float phase)
{
    if (phase > 1.0f)
        return phase - 1.0f;
    if (phase < -1.0f)
        return phase + 1.0f;
    return phase;
}

static __inline__ void SetScale(Manipulator *data, float scale)
{
    data->scale_matrix.m[0][0] = scale;
    data->scale_matrix.m[1][1] = scale;
    data->scale_matrix.m[2][2] = scale;
}

static __inline__ float Abs(const float *value)
{
    return fabsf(*value);
}

static __inline__ float AtLeast(const float *value, float least)
{
    return *Max(&least, value);
}

int ShrubManipulator_Init__FP4Moby(Moby *self)
{
    Manipulator *data = self->data;
    int found = 0;
    unsigned int i;
    float largest;
    float step;
    float duration;

    data->waveform = ClampUnit(&data->shape);
    for (i = 0; i < 8; i++) {
        MOBY_InitShrubLink__FP9ShrubLink(&data->links[i]);
        if (data->links[i].matrix) {
            float phase, displacement;

            found = 1;
            if (data->percents[0][i] != 0.0f)
                data->phase_offsets[0][i] = ClampPercent(data->percents[0][i]);
            if (data->percents[1][i] != 0.0f)
                data->phase_offsets[1][i] = ClampPercent(data->percents[1][i]);
            if (data->percents[2][i] != 0.0f)
                data->phase_offsets[2][i] = ClampPercent(data->percents[2][i]);
            data->parts[data->part_count] = data->links[i].matrix;
            data->origins[0][i] = data->parts[data->part_count]->m[3][0];
            data->origins[1][i] = data->parts[data->part_count]->m[3][1];
            data->origins[2][i] = data->parts[data->part_count]->m[3][2];

            phase = WrapPhase(data->phases[0] + data->phase_offsets[0][i]);
            displacement = ShrubManipulator_Move__Ffff(data->amplitudes[0], phase, data->waveform);
            data->parts[data->part_count]->m[3][0] = data->origins[0][i] + displacement;

            phase = WrapPhase(data->phases[1] + data->phase_offsets[1][i]);
            displacement = ShrubManipulator_Move__Ffff(data->amplitudes[1], phase, data->waveform);
            data->parts[data->part_count]->m[3][1] = data->origins[1][i] + displacement;

            phase = WrapPhase(data->phases[2] + data->phase_offsets[2][i]);
            displacement = ShrubManipulator_Move__Ffff(data->amplitudes[2], phase, data->waveform);
            data->parts[data->part_count]->m[3][2] = data->origins[2][i] + displacement;
            data->part_count++;
        }
    }
    if (!found)
        return 0;
    data->angles[0] = data->degrees[0] * (1.0f / 25.0f) * 3.1415927f / 180.0f;
    data->angles[1] = data->degrees[1] * (1.0f / 25.0f) * 3.1415927f / 180.0f;
    data->angles[2] = data->degrees[2] * (1.0f / 25.0f) * 3.1415927f / 180.0f;
    {
        float x = Abs(&data->amplitudes[0]);
        float y = Abs(&data->amplitudes[1]);
        float z;

        largest = *Max(&x, &y);
        z = Abs(&data->amplitudes[2]);
        largest = *Max(&largest, &z);
    }
    duration = AtLeast(&data->wave_time, 0.01f);
    duration *= 1.0f / 25.0f;
    step = largest / duration;
    if (step != 0.0f)
        data->phase_step = 0.5f / step;
    duration = AtLeast(&data->scale_time, 0.0001f);
    duration *= 1.0f / 25.0f;
    step = (data->scale_limit - 1.0f) / duration;
    if (step != 0.0f)
        data->scale_step = 0.5f / step;
    SetScale(data, data->scale_step + 1.0f);
    data->alternate_scale = 1.0f / (data->scale_step + 1.0f);
    self->setting_77 = data->setting_1F0;
    self->setting_76 = data->setting_1F4;
    return 1;
}
