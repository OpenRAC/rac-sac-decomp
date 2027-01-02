/* TieManipulator_Init__FP4Moby -- 1660 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares an object that moves up to eight ties: it resolves the links, saves
 * the position of every tie and puts it at its place on the wave, then derives
 * the rotation, phase and scale steps per frame. Returns 0 without any tie.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1B7F80.c.
 */

typedef struct Tie {
    float m[4][4];
} Tie;

typedef struct TieLink {
    Tie *tie;
} TieLink;

typedef struct {
    TieLink links[8];            /* 0x000 */
    float degrees[3];            /* 0x020 */
    float angles[3];             /* 0x02C */
    float amplitudes[3];         /* 0x038 */
    float phases[3];             /* 0x044 */
    float waveTime;              /* 0x050 */
    float phaseStep;             /* 0x054 */
    float shape;                 /* 0x058 */
    float waveform;              /* 0x05C */
    float scaleTime;             /* 0x060 */
    float scaleStep;             /* 0x064 */
    float scaleLimit;            /* 0x068 */
    float scaleClock;            /* 0x06C */
    float percents[3][8];        /* 0x070 */
    float phaseOffsets[3][8];    /* 0x0D0 */
    float origins[3][8];         /* 0x130 */
    Tie *ties[8];                /* 0x190 */
    float scaleMatrix[4][4];     /* 0x1B0 */
    float updateDistance;        /* 0x1F0 */
    float drawDistance;          /* 0x1F4 */
    float inverseScale;          /* 0x1F8 */
    unsigned short tieCount;     /* 0x1FC */
} TieManipulatorParams;

typedef struct {
    char pad_00[0x54];
    TieManipulatorParams *params;    /* 0x54 */
    char pad_58[0x1E];
    unsigned char drawDistance;      /* 0x76 */
    unsigned char updateDistance;    /* 0x77 */
} Moby;

extern float fabsf(float x);
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern void TIE_DisableCollision__FP3Tie(Tie *tie);
extern float TieManipulator_Move__Ffff(float amplitude, float phase, float waveform);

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

static __inline__ void SetScale(TieManipulatorParams *params, float scale)
{
    params->scaleMatrix[0][0] = scale;
    params->scaleMatrix[1][1] = scale;
    params->scaleMatrix[2][2] = scale;
}

static __inline__ float Abs(const float *value)
{
    return fabsf(*value);
}

static __inline__ float AtLeast(const float *value, float least)
{
    return *Max(&least, value);
}

int TieManipulator_Init__FP4Moby(Moby *moby)
{
    TieManipulatorParams *params = moby->params;
    int found = 0;
    unsigned int i;
    float largest;
    float step;
    float duration;

    params->waveform = ClampUnit(&params->shape);
    for (i = 0; i < 8; i++) {
        MOBY_InitTieLink__FP7TieLink(&params->links[i]);
        if (params->links[i].tie) {
            float phase, displacement;

            found = 1;
            TIE_DisableCollision__FP3Tie(params->links[i].tie);
            if (params->percents[0][i] != 0.0f)
                params->phaseOffsets[0][params->tieCount] = ClampPercent(params->percents[0][i]);
            if (params->percents[1][i] != 0.0f)
                params->phaseOffsets[1][params->tieCount] = ClampPercent(params->percents[1][i]);
            if (params->percents[2][i] != 0.0f)
                params->phaseOffsets[2][params->tieCount] = ClampPercent(params->percents[2][i]);
            params->ties[params->tieCount] = params->links[i].tie;
            params->origins[0][params->tieCount] = params->ties[params->tieCount]->m[3][0];
            params->origins[1][params->tieCount] = params->ties[params->tieCount]->m[3][1];
            params->origins[2][params->tieCount] = params->ties[params->tieCount]->m[3][2];

            phase = WrapPhase(params->phases[0] + params->phaseOffsets[0][i]);
            displacement = TieManipulator_Move__Ffff(params->amplitudes[0], phase, params->waveform);
            params->ties[params->tieCount]->m[3][0] = params->origins[0][i] + displacement;

            phase = WrapPhase(params->phases[1] + params->phaseOffsets[1][i]);
            displacement = TieManipulator_Move__Ffff(params->amplitudes[1], phase, params->waveform);
            params->ties[params->tieCount]->m[3][1] = params->origins[1][i] + displacement;

            phase = WrapPhase(params->phases[2] + params->phaseOffsets[2][i]);
            displacement = TieManipulator_Move__Ffff(params->amplitudes[2], phase, params->waveform);
            params->ties[params->tieCount]->m[3][2] = params->origins[2][i] + displacement;
            params->tieCount++;
        }
    }
    if (!found)
        return 0;
    params->angles[0] = params->degrees[0] * (1.0f / 25.0f) * 3.14159274f / 180.0f;
    params->angles[1] = params->degrees[1] * (1.0f / 25.0f) * 3.14159274f / 180.0f;
    params->angles[2] = params->degrees[2] * (1.0f / 25.0f) * 3.14159274f / 180.0f;
    {
        float x = Abs(&params->amplitudes[0]);
        float y = Abs(&params->amplitudes[1]);
        float z;

        largest = *Max(&x, &y);
        z = Abs(&params->amplitudes[2]);
        largest = *Max(&largest, &z);
    }
    duration = AtLeast(&params->waveTime, 0.01f);
    duration *= 1.0f / 25.0f;
    step = largest / duration;
    if (step != 0.0f)
        params->phaseStep = 0.5f / step;
    duration = AtLeast(&params->scaleTime, 0.0001f);
    duration *= 1.0f / 25.0f;
    step = (params->scaleLimit - 1.0f) / duration;
    if (step != 0.0f)
        params->scaleStep = 0.5f / step;
    SetScale(params, params->scaleStep + 1.0f);
    params->inverseScale = 1.0f / (params->scaleStep + 1.0f);
    moby->updateDistance = params->updateDistance;
    moby->drawDistance = params->drawDistance;
    return 1;
}
