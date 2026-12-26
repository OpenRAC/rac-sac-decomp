/* CLANK_EmitRocketKick__FP4MobyP4VEC4P15ClankRocketDataPC21ClankRocketKickConfig -- 1440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the dust, the fire and the smoke of Clank's rocket kick from the rocket
 * bone of his model. Each kind has its own rate and carries the fraction of a
 * particle left over to the next frame.
 */

#define PI 3.14159274f
#define ROCKET_BONE 0x35
#define RAND_STEP (1.0f / 2147483648.0f)

typedef struct Moby Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct DUST_ConeEmitter {
    MATRIX3 axes;       /* 0x00 */
    VEC3 pos;           /* 0x24 */
    float angle;        /* 0x30 */
    float radius;       /* 0x34 */
    float distance;     /* 0x38 */
    const void *config; /* 0x3C */
    VEC3 velocity;      /* 0x40 */
    int unk_4C;
} DUST_ConeEmitter;

typedef struct GENPAR_ConeVolume {
    MATRIX43 matrix;     /* 0x00, the last row is the center */
    float opening;       /* 0x30 */
    float minDistance;   /* 0x34 */
    float maxDistance;   /* 0x38 */
    float minTurn;       /* 0x3C */
    float maxTurn;       /* 0x40 */
    float distanceScale; /* 0x44 */
    float openingScale;  /* 0x48 */
    float turnScale;     /* 0x4C */
} GENPAR_ConeVolume;

typedef struct GENPAR_ClankRocketKickConfig GENPAR_ClankRocketKickConfig;

typedef struct FireEmitter {
    const GENPAR_ClankRocketKickConfig *config; /* 0x00 */
    const GENPAR_ConeVolume *volume;            /* 0x04 */
    const VEC3 *velocity;                       /* 0x08 */
} FireEmitter;

typedef struct SmokeMovingConeEmitter {
    const MATRIX4 *matrix; /* 0x00 */
    float angle;           /* 0x04 */
    const void *config;    /* 0x08 */
    VEC3 scale;            /* 0x0C */
    VEC3 speed;            /* 0x18 */
} SmokeMovingConeEmitter;

typedef struct PAR_SystemIdOrGroup {
    int system;  /* 0x00 */
    void *group; /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct ClankRocketData {
    float fireCount; /* 0x00 */
    int unk_04;
    float dustCount; /* 0x08 */
    int unk_0C;
    float smokeCount; /* 0x10 */
} ClankRocketData;

typedef struct ClankRocketKickConfig {
    float fireRate;                           /* 0x00 */
    float dustRate;                           /* 0x04 */
    float smokeRate;                          /* 0x08 */
    const GENPAR_ClankRocketKickConfig *fire; /* 0x0C */
    int unk_10;
    const void *smoke; /* 0x14 */
    float smokeSpeed;  /* 0x18 */
} ClankRocketKickConfig;

extern const char D_L01_002AE9A8[]; /* dust configuration */
extern int D_L01_0026CC34;          /* particle system of the dust */
extern int D_L01_0026CC48;          /* particle system of the fire */
extern int D_L01_0026CC3C;          /* particle system of the smoke */
extern const VEC3 G_ZeroVector;

extern float sqrtf(float x);
extern float floorf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone,
    int a, int b);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX3(MATRIX43 *out, const MATRIX3 *in);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count,
    float start, float step);
extern void GENPAR_ClankRocketKickEmit__FiPC28GENPAR_ClankRocketKickConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system,
    const GENPAR_ClankRocketKickConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int count,
    float start, float step);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(PAR_SystemIdOrGroup *system,
    const SmokeMovingConeEmitter *emitter, int count, float start, float step);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetMatrix(MATRIX4 *m, const VEC3 *right, const VEC3 *up, const VEC3 *forward,
    const VEC3 *pos)
{
    Copy((VEC3 *)&m->row[2], forward);
    Copy((VEC3 *)&m->row[0], right);
    Copy((VEC3 *)&m->row[1], up);
    Copy((VEC3 *)&m->row[3], pos);
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *in)
{
    out->x = s * in->x;
    out->y = s * in->y;
    out->z = s * in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float length = sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    Scale(out, 1.0f / length, in);
}

static __inline__ void EmitDust(float *carry, float rate, int system, const DUST_ConeEmitter *emitter)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *carry;
    float total = before + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - before) * step, step);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

static __inline__ void EmitFire(float *carry, float rate, int system, const FireEmitter *emitter)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *carry;
    float total = before + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        GENPAR_ClankRocketKickEmit__FiPC28GENPAR_ClankRocketKickConfigPC17GENPAR_ConeVolumePC4VEC3iff(system,
            emitter->config, emitter->volume, emitter->velocity, (int)count, (1.0f - before) * step, step);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

static __inline__ void EmitSmoke(float *carry, float rate, int system, const SmokeMovingConeEmitter *emitter)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *carry;
    float total = before + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.group = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(&target, emitter, (int)count,
            (1.0f - before) * step, step);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

void CLANK_EmitRocketKick__FP4MobyP4VEC4P15ClankRocketDataPC21ClankRocketKickConfig(Moby *moby, VEC4 *scale,
    ClankRocketData *data, const ClankRocketKickConfig *config)
{
    DUST_ConeEmitter dust;
    MATRIX4 bone;
    GENPAR_ConeVolume volume;
    FireEmitter fire;
    MATRIX4 smokeMatrix;
    SmokeMovingConeEmitter smoke;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &bone, ROCKET_BONE, 1, 0);
    Copy(&dust.pos, (const VEC3 *)&bone.row[3]);
    Set(&dust.velocity, 0.0f, 0.0f, 0.0f);
    Normalize(&dust.axes.row[2], (const VEC3 *)&bone.row[0]);
    Normalize(&dust.axes.row[0], (const VEC3 *)&bone.row[1]);
    Normalize(&dust.axes.row[1], (const VEC3 *)&bone.row[2]);
    AddScaled(&dust.pos, &dust.pos, &dust.axes.row[2], 0.05f);
    dust.config = D_L01_002AE9A8;
    dust.radius = 0.0f;
    dust.distance = 0.0f;
    dust.unk_4C = 0;
    dust.angle = 0.0f;
    EmitDust(&data->dustCount, config->dustRate, D_L01_0026CC34, &dust);

    fire.config = config->fire;
    fire.volume = &volume;
    fire.velocity = &G_ZeroVector;
    VEC_CopyMat__FP8MATRIX43PC7MATRIX3(&volume.matrix, &dust.axes);
    Copy(&volume.matrix.row[3], &dust.pos);
    volume.opening = PI / 3.0f;
    volume.minDistance = 0.0f;
    volume.maxDistance = 0.0f;
    volume.minTurn = -PI;
    volume.maxTurn = PI;
    volume.distanceScale = (volume.maxDistance - volume.minDistance) * RAND_STEP;
    volume.openingScale = volume.opening * RAND_STEP;
    volume.turnScale = (volume.maxTurn - volume.minTurn) * RAND_STEP;
    EmitFire(&data->fireCount, config->fireRate, D_L01_0026CC48, &fire);

    SetMatrix(&smokeMatrix, &dust.axes.row[0], &dust.axes.row[2], &dust.axes.row[1], &dust.pos);
    smoke.matrix = &smokeMatrix;
    smoke.angle = PI / 4.0f;
    smoke.config = config->smoke;
    Scale(&smoke.scale, 2.0f, (const VEC3 *)scale);
    Scale(&smoke.speed, config->smokeSpeed, &smoke.scale);
    EmitSmoke(&data->smokeCount, config->smokeRate, D_L01_0026CC3C, &smoke);
}
