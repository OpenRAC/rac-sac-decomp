/* Arena4Dryer_Burn__FP4Moby -- 1372 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Whirls the enemies caught in the dryer around its axis, and emits hot air while the
 * dryer burns them, blown along the axis when it is overloaded. As in the retail code,
 * the position copied with the matrix is overwritten with zero before the rotation.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
} Moby;

typedef struct DryerState {
    char pad_00[0x10];
    Moby *enemies[12];              /* 0x10 */
    float heights[12];              /* 0x40 */
    float radii[12];                /* 0x70 */
    float angles[12];               /* 0xA0 */
    unsigned int enemyCount;        /* 0xD0 */
    unsigned int suckedCount;       /* 0xD4 */
    float emitCount;                /* 0xD8 */
} DryerState;

typedef struct XPAR_ShimmerParticleEmitter {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0xC];
    VEC3 unk_18;                    /* 0x18 */
    VEC3 velocity;                  /* 0x24 */
} XPAR_ShimmerParticleEmitter;

enum {
    DRYER_BURNING = 8,
    DRYER_OVERLOADED = 9
};

#define PI 3.14159274f
#define FRAME_TIME (1.0f / 50.0f)

extern int D_L21_0028D20C;
extern XPAR_ShimmerParticleEmitter D_L21_0028D250;

extern float cosf(float x);
extern float sqrtf(float x);
extern int rand(void);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *n, float sine, float cosine);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *matrix, float x, float y, float z, float angle);
extern void EmitParticles__FiPC27XPAR_ShimmerParticleEmitteriff(int system, const XPAR_ShimmerParticleEmitter *emitter,
                                                                int count, float time, float timeStep);

static __inline__ void Copy(VEC3 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void CopyPosition(VEC4 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void SetPosition(VEC4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddScaled(VEC4 *v, const VEC3 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

static __inline__ void AddScaledRow(VEC3 *v, const VEC4 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void LimitTo(float *value, float limit)
{
    if (*value > limit)
        *value = limit;
}

/* Brings a value that left the range from low to high back into it. */
static __inline__ void Wrap(float *value, const float *low, const float *high)
{
    if (*value < *low)
        *value = *high - (*low - *value);
    else if (*value > *high)
        *value = *value - *high + *low;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, c, s, radius;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - PI;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

void Arena4Dryer_Burn__FP4Moby(Moby *self)
{
    DryerState *state = self->state;
    VEC3 right;
    VEC3 axis;
    VEC3 outward;
    unsigned int i;

    Copy(&right, &self->matrix.row[0]);
    Negate(&axis, &self->matrix.row[2]);

    for (i = 0; i < state->suckedCount; i++) {
        Moby *moby = state->enemies[i];
        float angle = state->angles[i];
        float cosine = cosf(angle);
        float sine = SineFromCosine(angle, cosine);

        CopyMatrix(&moby->matrix, &self->matrix);
        SetPosition(&moby->matrix.row[3], 0.0f, 0.0f, 0.0f);
        RotateVec3__FP4VEC3PC4VEC3T1ff(&outward, &right, &axis, sine, cosine);
        VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(&moby->matrix, axis.x, axis.y, axis.z, angle);
        CopyPosition(&moby->matrix.row[3], &self->matrix.row[3]);
        AddScaled(&moby->matrix.row[3], &outward, state->radii[i]);
        AddScaled(&moby->matrix.row[3], &axis, state->heights[i]);

        state->heights[i] += 6.0f * FRAME_TIME;
        LimitTo(&state->heights[i], 3.0f);
        state->radii[i] += 6.0f * FRAME_TIME;
        LimitTo(&state->radii[i], 1.8f);
        state->angles[i] += 4.0f * PI * FRAME_TIME;
        {
            float low = -PI;
            float high = PI;

            Wrap(&state->angles[i], &low, &high);
        }
    }

    if (self->mode == DRYER_BURNING || self->mode == DRYER_OVERLOADED) {
        Copy(&D_L21_0028D250.pos, &self->matrix.row[3]);
        Set(&D_L21_0028D250.unk_18, 0.0f, 0.0f, 0.0f);
        RandomDirection(&D_L21_0028D250.velocity);
        if (self->mode == DRYER_OVERLOADED) {
            AddScaledRow(&D_L21_0028D250.velocity, &self->matrix.row[2], 600.0f * FRAME_TIME);
        }
        EmitParticles__FiPC27XPAR_ShimmerParticleEmitteriff(D_L21_0028D20C, &D_L21_0028D250,
                                                            (rand() & 7) == 0, 0.0f, 0.0f);
    }
}
