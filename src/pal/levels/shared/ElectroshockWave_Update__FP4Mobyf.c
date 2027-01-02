/* ElectroshockWave_Update__FP4Mobyf -- 884 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates an expanding electric ring made of twenty ribbons: it creates the
 * ribbons once the delay is over, then widens and fades the ring, deals its
 * damage and moves the end of every ribbon to its new place on the circle.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16BC48.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SinCos {
    float x, z;
} SinCos;

typedef struct RIBBON_LinearGroup {
    char pad_00[0x1C];
} RIBBON_LinearGroup;

typedef struct RIBBON_LinearSettings {
    char pad_00[0xC];
    unsigned int color; /* 0x0C */
    char pad_10[0x18];
} RIBBON_LinearSettings;

typedef struct RIBBON_LinearPoint {
    VEC3 pos;    /* 0x00 */
    VEC3 side;   /* 0x0C */
    float width; /* 0x18 */
    float time;  /* 0x1C */
} RIBBON_LinearPoint;

typedef struct WaveState {
    float radius; /* 0x000 */
    char pad_04[4];
    RIBBON_LinearSettings settings; /* 0x008 */
    RIBBON_LinearGroup ribbons[20]; /* 0x030 */
    float duration;                 /* 0x260 */
    float fade;                     /* 0x264 */
    int fadeStep;                   /* 0x268 */
    float delay;                    /* 0x26C */
    unsigned int waveType;          /* 0x270 */
} WaveState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[9];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    WaveState *state; /* 0x58 */
    char pad_5C[0x14];
    float field_70; /* 0x70 */
} Moby;

extern int D_L03_002955E0;
extern SinCos D_L03_003DD330[21];

extern float sqrtf(float x);
extern float fabsf(float x);
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
    RIBBON_LinearGroup *group, int texture, const RIBBON_LinearSettings *settings);
extern void RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(RIBBON_LinearGroup *group,
                                                                               const RIBBON_LinearPoint *point,
                                                                               float step, int split);
extern void ElectroshockWave_InstantDamage__FP4Mobyf10ESWaveType(Moby *moby, float radius, int waveType);
extern void ElectroshockWave_WaveDamage__FP4Mobyff10ESWaveType(Moby *moby, float outer, float inner, int waveType);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ unsigned int WithAlpha(unsigned int color, unsigned int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void RingStart(VEC3 *out, const VEC3 *center, const SinCos *direction, float radius, float y)
{
    float x = direction->x * radius;
    float z = direction->z * radius;

    out->x = center->x + x;
    out->z = center->z + z;
    out->y = y;
}

static __inline__ void RingPoint(VEC3 *out, const VEC3 *center, const SinCos *direction, float radius, float y)
{
    out->x = center->x + direction->x * radius;
    out->y = y;
    out->z = center->z + direction->z * radius;
}

void ElectroshockWave_Update__FP4Mobyf(Moby *moby, float deltaTime)
{
    WaveState *state = moby->state;
    VEC3 previous;
    RIBBON_LinearPoint point;
    VEC3 next;
    float height;
    float inverse;
    unsigned int j;
    unsigned int i;

    state->delay -= 1.0f;
    if (state->delay > 0.0f)
        return;
    if (moby->mode == 0) {
        for (j = 0; j < 20; j++)
            RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(
                &state->ribbons[j], D_L03_002955E0, &state->settings);
        moby->field_70 = 0.0f;
        moby->mode++;
        if (state->waveType == 0)
            ElectroshockWave_InstantDamage__FP4Mobyf10ESWaveType(moby, 3.5f, 0);
        return;
    }
    state->duration -= 1.0f / 25.0f;
    state->radius += 0.35f;
    if (state->duration <= 0.0f) {
        state->fade -= 1.0f / 25.0f;
        state->settings.color = WithAlpha(state->settings.color, (state->settings.color >> 24) - state->fadeStep);
        if (state->fade <= 0.0f) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            return;
        }
    }
    if (state->waveType == 1 || state->waveType == 2)
        ElectroshockWave_WaveDamage__FP4Mobyff10ESWaveType(moby, state->radius, state->radius - 1.0f, state->waveType);
    height = moby->pos.y;
    RingStart(&previous, &moby->pos, &D_L03_003DD330[0], state->radius, height);
    point.width = state->radius;
    point.pos.y = height;
    inverse = 0.0f;
    point.time = 0.0f;
    for (i = 1; i < 21; i++) {
        RingPoint(&next, &moby->pos, &D_L03_003DD330[i], state->radius, point.pos.y);
        Sub(&point.side, &previous, &next);
        AddScaled(&point.pos, &next, &point.side, 0.5f);
        if (i == 1)
            inverse = 1.0f / sqrtf(point.side.x * point.side.x + point.side.z * point.side.z);
        Scale(&point.side, inverse);
        RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(
            &state->ribbons[i - 1], &point, fabsf(moby->pos.y - point.pos.y) * 0.1f, 0);
        Copy(&previous, &next);
    }
}
