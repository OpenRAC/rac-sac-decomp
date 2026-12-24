/* EmitParticles__FiPC18GCSPAR_RingEmitteriff -- 992 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits rings of particles. Each ring goes once around the axis of the emitter,
 * tilted by a random amount, with every particle turned a little off its place.
 * The retail also copies the third axis of each turned matrix, which is never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    MATRIX3 rotation;                       /* 0x00 */
    VEC3 pos;                               /* 0x24 */
} MATRIX43;

typedef struct GCSPAR_RingEmitterConfig {
    char pad_00[0x28];
    int segments;                           /* 0x28: particles in one ring */
    float jitter;                           /* 0x2C: largest turn off the regular place */
    float tilt;                             /* 0x30 */
    float rate;                             /* 0x34: 1 / life */
} GCSPAR_RingEmitterConfig;

typedef struct GCSPAR_RingEmitter {
    const MATRIX43 *matrix;                 /* 0x00 */
    const GCSPAR_RingEmitterConfig *config; /* 0x04 */
} GCSPAR_RingEmitter;

typedef struct RingParticle {
    float time;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    VEC3 up;                                /* 0x10 */
    VEC3 left;                              /* 0x1C */
    unsigned int color;                     /* 0x28 */
    const GCSPAR_RingEmitterConfig *config; /* 0x2C */
} RingParticle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern RingParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void MU_RandSeedDirectionVec3__FP4VEC3ffff(VEC3 *out, float angle, float scale, float random0, float random1);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void MatrixMul__FP7MATRIX3PC7MATRIX3T1(MATRIX3 *out, const MATRIX3 *a, const MATRIX3 *b);
extern void LeftMulRotateAxisZInternal__FP4VEC3T0PC4VEC3T2ff(VEC3 *out0, VEC3 *out1, const VEC3 *row0, const VEC3 *row1, float s, float c);

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* A random direction inside a cone around the z axis. */
static __inline__ void RandomDirection(VEC3 *out, float angle)
{
    float random0 = rand();
    float random1 = rand();

    MU_RandSeedDirectionVec3__FP4VEC3ffff(out, angle, 1.0f, random0, random1);
}

/* A frame whose third axis is such a direction. */
static __inline__ void RandomBasis(MATRIX3 *out, float angle)
{
    RandomDirection(&out->row[2], angle);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&out->row[0], &out->row[1], &out->row[2]);
}

/* Brings an angle that left [-pi, pi] by less than a turn back into it. */
static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

static __inline__ void VEC_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* The matrix of a ring turned by an angle around its own axis. */
static __inline__ void RotateAxisZ(MATRIX3 *out, const MATRIX3 *m, float angle)
{
    float cosine = cosf(angle);
    float sine = SineOf(angle, cosine);

    LeftMulRotateAxisZInternal__FP4VEC3T0PC4VEC3T2ff(&out->row[0], &out->row[1], &m->row[0], &m->row[1], sine, cosine);
    VEC_Copy(&out->row[2], &m->row[2]);
}

void EmitParticles__FiPC18GCSPAR_RingEmitteriff(int system, const GCSPAR_RingEmitter *emitter, int wanted, float age, float step)
{
    const GCSPAR_RingEmitterConfig *config = emitter->config;
    int segments = config->segments;
    int remaining = wanted * segments;
    int count;
    RingParticle *p = PAR_Emit__FPiii(&count, system, remaining);
    RingParticle *end;
    float turnStep, jitterMin, jitterRange, rate, time, timeStep, random;
    int i, j;

    if (count == 0) {
        return;
    }
    end = p + count;
    remaining -= count;
    turnStep = 1.0f / segments * 6.2831855f;
    jitterMin = -config->jitter;
    jitterRange = config->jitter * (2.0f * 4.656613e-10f);
    rate = config->rate;
    timeStep = step * rate;
    random = rand();
    time = 1.0f - age * rate;
    for (i = 0; i < wanted; i++) {
        float turn = random * (6.2831855f * 4.656613e-10f) + -3.1415927f;
        MATRIX3 ring, local;

        random = rand();
        RandomBasis(&local, config->tilt);
        MatrixMul__FP7MATRIX3PC7MATRIX3T1(&ring, &local, &emitter->matrix->rotation);
        for (j = 0; j < segments; j++) {
            float jitterRandom;
            unsigned int color;

            if (p == end) {
                p = PAR_Emit__FPiii(&count, system, remaining);
                if (count == 0) {
                    return;
                }
                remaining -= count;
                end = p + count;
            }
            jitterRandom = rand();
            color = random < 1073741824.0f ? 0x11000A00 : 0x66000A00;
            RotateAxisZ(&local, &ring, WrapAngle(turn + (jitterMin + jitterRange * jitterRandom)));
            p->time = time;
            p->pos = emitter->matrix->pos;
            p->up = local.row[0];
            p->left = local.row[1];
            p->color = color;
            p->config = config;
            random = jitterRandom;
            turn += turnStep;
            p++;
        }
        time -= timeStep;
    }
}
