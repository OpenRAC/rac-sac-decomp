/* FlameWall_UpdateParticles__FP4Moby -- 1128 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets every lit flame of the wall grow to its full height and emits its fire
 * particles from two cones, a wide one and a narrow one.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct AnimatedFireCard {
    VEC3 pos;                    /* 0x00 */
    float width;                 /* 0x0C */
    float curHeight;             /* 0x10 */
    unsigned int color;          /* 0x14 */
    char pad_18[8];
    float height;                /* 0x20 */
    float scale;                 /* 0x24 */
    float wideEmission;          /* 0x28: fractions of a particle left over */
    float narrowEmission;        /* 0x2C */
    float growth;                /* 0x30: 0 to 1 */
} AnimatedFireCard;

typedef struct {
    AnimatedFireCard flames[8];  /* 0x000 */
    float flameCount;            /* 0x1A0 */
    float fade;                  /* 0x1A4 */
    unsigned char unk_1A8;       /* 0x1A8 */
} FlameWallState;

typedef struct {
    MATRIX4 matrix;              /* 0x00 */
    char pad_40[5];
    unsigned char mode;          /* 0x45 */
    char pad_46[0x12];
    FlameWallState *state;       /* 0x58 */
} Moby;

typedef struct GENPAR_FlameWallFireConfig {
    char pad_00[0x50];
} GENPAR_FlameWallFireConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                  /* 0x00 */
    VEC3 axisY;                  /* 0x0C */
    VEC3 axisZ;                  /* 0x18 */
    VEC3 apex;                   /* 0x24 */
    float spread;                /* 0x30 */
    float minDistance;           /* 0x34 */
    float maxDistance;           /* 0x38 */
    float minTurn;               /* 0x3C */
    float maxTurn;               /* 0x40 */
    float distanceScale;         /* 0x44 */
    float spreadScale;           /* 0x48 */
    float turnScale;             /* 0x4C */
} GENPAR_ConeVolume;

typedef struct FireEmitter {
    const GENPAR_FlameWallFireConfig *config;   /* 0x00 */
    const GENPAR_ConeVolume *volume;            /* 0x04 */
    const VEC3 *velocity;                       /* 0x08 */
} FireEmitter;

extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern int D_L30_0025D2F8;
extern int D_L30_0025D2FC;
extern const GENPAR_FlameWallFireConfig D_L30_0025D300;
extern const GENPAR_FlameWallFireConfig D_L30_0025D350;

extern float floorf(float x);
extern void GENPAR_FlameWallFireEmit__FiPC26GENPAR_FlameWallFireConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const GENPAR_FlameWallFireConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void SetAxes(GENPAR_ConeVolume *volume, const VEC3 *axisZ, const VEC3 *axisX,
    const VEC3 *axisY)
{
    CopyVec3(&volume->axisZ, axisZ);
    CopyVec3(&volume->axisX, axisX);
    CopyVec3(&volume->axisY, axisY);
}

/* Emits amount particles, spread evenly over the frame. */
static __inline__ void EmitFire(int system, const FireEmitter *emitter, float *emission, float amount)
{
    float timeStep = amount != 0.0f ? 1.0f / amount : 0.0f;
    float previous = *emission;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        GENPAR_FlameWallFireEmit__FiPC26GENPAR_FlameWallFireConfigPC17GENPAR_ConeVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, (int)whole, (1.0f - previous) * timeStep, timeStep);
        *emission = total - whole;
    } else {
        *emission = total;
    }
}

void FlameWall_UpdateParticles__FP4Moby(Moby *self)
{
    FlameWallState *state = self->state;
    VEC3 velocity;
    VEC3 offset;
    float wideRate;
    float narrowRate;
    int i;

    if (self->mode == 0) {
        SetVec3(&velocity, 0.0f, 0.0f, 0.0f);
    } else {
        ScaleVec3(&velocity, (const VEC3 *)&self->matrix.row[2], 19.0f * (1.0f / 50.0f));
    }
    wideRate = state->unk_1A8 ? 60.0f * (1.0f / 50.0f) : 200.0f * (1.0f / 50.0f);
    narrowRate = state->unk_1A8 ? 60.0f * (1.0f / 50.0f) : 100.0f * (1.0f / 50.0f);
    ScaleVec3(&offset, &velocity, -2.0f);

    for (i = 0; i < state->flameCount; i++) {
        AnimatedFireCard *flame = &state->flames[i];
        FireEmitter wide;
        GENPAR_ConeVolume volume;
        FireEmitter narrow;
        float next = flame->growth + 1.0f / 12.0f;
        float limit = 1.0f;
        float growth = *Min(&next, &limit);
        float wideAmount = wideRate * growth;
        float narrowAmount = narrowRate * growth;

        flame->growth = growth;
        flame->curHeight = Lerp(0.25f, flame->height, growth);

        SetAxes(&volume, &G_UpVector, &G_LeftVector, &G_AtVector);
        AddVec3(&volume.apex, &flame->pos, &offset);
        volume.spread = 1.57079637f;
        volume.minDistance = 0.0f;
        volume.maxDistance = 0.5f;
        volume.minTurn = -3.14159274f;
        volume.maxTurn = 3.14159274f;
        volume.distanceScale = 0.5f / 2147483648.0f;
        volume.spreadScale = 1.57079637f / 2147483648.0f;
        volume.turnScale = 6.28318548f / 2147483648.0f;

        wide.volume = &volume;
        wide.config = &D_L30_0025D300;
        wide.velocity = &velocity;
        EmitFire(D_L30_0025D2F8, &wide, &flame->wideEmission, wideAmount);

        volume.spread = 0.785398185f;
        narrow.volume = &volume;
        narrow.config = &D_L30_0025D350;
        narrow.velocity = &velocity;
        EmitFire(D_L30_0025D2FC, &narrow, &flame->narrowEmission, narrowAmount);
    }
}
