/* KudzuArm_PostAnimCallback__FP4Moby -- 1164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Holds the linked object in the hand of the arm: takes over the matrix of the
 * hand bone, makes it orthogonal and turns its axes. Late in the attack it also
 * blows smoke out of the tip of the arm. The step sizes of the smoke cone are
 * written twice: once when the cone is set up and again before it is used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct KudzuArmParams {
    struct Moby *held; /* 0x00 */
} KudzuArmParams;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    KudzuArmParams *params; /* 0x54 */
} Moby;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX; /* 0x00 */
    VEC3 axisY; /* 0x0C */
    VEC3 axisZ; /* 0x18 */
    VEC3 center; /* 0x24 */
    float opening; /* 0x30 */
    float minRadius; /* 0x34 */
    float maxRadius; /* 0x38 */
    float minAngle; /* 0x3C */
    float maxAngle; /* 0x40 */
    float radiusStep; /* 0x44 */
    float openingStep; /* 0x48 */
    float angleStep; /* 0x4C */
} GENPAR_ConeVolume;

struct GENPAR_CrateSmokeOuterConfig;

extern int D_L23_0020C528;
extern const struct GENPAR_CrateSmokeOuterConfig D_L23_0020C530;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;

extern int rand(void);
extern float sqrtf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int flag, int t);
extern void GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC17GENPAR_ConeVolumePC4VEC3iff(
    int system, const struct GENPAR_CrateSmokeOuterConfig *config, const GENPAR_ConeVolume *volume,
    const VEC3 *velocity, int count, float a, float b);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *up, const VEC4 *forward)
{
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale3(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* Makes the axes of a matrix perpendicular, keeping the forward direction. */
static __inline__ void Orthogonalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    BuildBasis(m, &m->up, &m->forward);
}

/* The width of a range for each step of the random numbers. */
static __inline__ float RandomStep(float min, float max)
{
    return (max - min) * (1.0f / 2147483648.0f);
}

/* Makes up the right axis, forward the up axis and right the forward axis. */
static __inline__ void TurnAxes(MATRIX4 *m)
{
    VEC3 side;

    Copy3(&side, (const VEC3 *)&m->right);
    Copy3((VEC3 *)&m->right, (const VEC3 *)&m->up);
    Copy3((VEC3 *)&m->up, (const VEC3 *)&m->forward);
    Copy3((VEC3 *)&m->forward, &side);
}

/* A random number from base to base + size. */
static __inline__ float Random(float base, float size)
{
    return (float)rand() * (1.0f / 2147483648.0f) * size + base;
}

void KudzuArm_PostAnimCallback__FP4Moby(Moby *self)
{
    Moby *held = self->params->held;

    if (held != 0) {
        MATRIX4 *matrix = &held->matrix;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, matrix, 13, 0, 0);
        Orthogonalize(matrix);
        TurnAxes(matrix);
    }
    if (self->mode == 3 && self->phase >= 2) {
        VEC3 velocity;
        MATRIX4 tip;
        GENPAR_ConeVolume volume;
        float age;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &tip, 2, 0, 0);
        Copy3(&volume.axisZ, &G_UpVector);
        Copy3(&volume.axisX, &G_LeftVector);
        Copy3(&volume.axisY, &G_AtVector);
        Copy3(&volume.center, (const VEC3 *)&tip.pos);
        volume.opening = 1.0f;
        volume.minRadius = 0.0f;
        volume.maxRadius = 3.0f;
        volume.minAngle = -3.14159274f;
        volume.maxAngle = 3.14159274f;
        volume.radiusStep = 3.0f * (1.0f / 2147483648.0f);
        volume.openingStep = 1.0f * (1.0f / 2147483648.0f);
        volume.angleStep = (3.14159274f - -3.14159274f) * (1.0f / 2147483648.0f);
        age = 0.0f;
        Scale3(&velocity, (const VEC3 *)&tip.right, -Random(0.01f, 0.04f));
        volume.radiusStep = RandomStep(volume.minRadius, volume.maxRadius);
        volume.openingStep = volume.opening * (1.0f / 2147483648.0f);
        volume.angleStep = RandomStep(volume.minAngle, volume.maxAngle);
        GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC17GENPAR_ConeVolumePC4VEC3iff(
            D_L23_0020C528, &D_L23_0020C530, &volume, &velocity, 1, age, age);
    }
}
