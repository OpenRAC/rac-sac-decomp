/* CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig -- 2540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the flames, dust and smoke of Clank's two rocket boots from the bones
 * of his feet, each at the rate the configuration gives.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct DUST_Config DUST_Config;
typedef struct GENPAR_ClankRocketBootConfig GENPAR_ClankRocketBootConfig;
typedef struct SmokeConfig SmokeConfig;

typedef struct DUST_ConeEmitter {
    MATRIX3 axes;                           /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float opening;                          /* 0x30 */
    float innerRadius;                      /* 0x34 */
    float outerRadius;                      /* 0x38 */
    const DUST_Config *config;              /* 0x3C */
    VEC3 velocity;                          /* 0x40 */
    const Moby *parent;                     /* 0x4C */
} DUST_ConeEmitter;

typedef struct GENPAR_ConeVolume {
    MATRIX3 axes;                           /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float opening;                          /* 0x30 */
    float radius;                           /* 0x34 */
    float minOpening;                       /* 0x38 */
    float minAngle;                         /* 0x3C */
    float maxAngle;                         /* 0x40 */
    float radiusStep;                       /* 0x44 */
    float openingStep;                      /* 0x48 */
    float angleStep;                        /* 0x4C */
} GENPAR_ConeVolume;

/* The flame of a boot and the place it starts from. */
typedef struct BootEmitter {
    const GENPAR_ClankRocketBootConfig *config; /* 0x00 */
    const GENPAR_ConeVolume *volume;        /* 0x04 */
    const VEC3 *velocity;                   /* 0x08 */
    const MATRIX4 *matrix;                  /* 0x0C */
} BootEmitter;

typedef struct SmokeMovingConeEmitter {
    const MATRIX4 *matrix;                  /* 0x00 */
    float coneAngle;                        /* 0x04 */
    const SmokeConfig *config;              /* 0x08 */
    VEC3 motion;                            /* 0x0C */
    VEC3 velocity;                          /* 0x18 */
} SmokeMovingConeEmitter;

/* Particles go either to a numbered system or to a private group. */
typedef struct PAR_SystemIdOrGroup {
    int system;                             /* 0x00 */
    int isGroup;                            /* 0x04 */
} PAR_SystemIdOrGroup;

/* The part of a particle still due, for each boot. */
typedef struct ClankRocketData {
    float flame[2];                         /* 0x00 */
    float dust[2];                          /* 0x08 */
    float smoke[2];                         /* 0x10 */
} ClankRocketData;

typedef struct ClankRocketConfig {
    float flameRate;                        /* 0x00 */
    float dustRate;                         /* 0x04 */
    float smokeRate;                        /* 0x08 */
    const GENPAR_ClankRocketBootConfig *flameConfig; /* 0x0C */
    char pad_10[4];
    const SmokeConfig *smokeConfig;         /* 0x14 */
    float smokeSpeed;                       /* 0x18 */
    unsigned char alternate;                /* 0x1C */
} ClankRocketConfig;

extern const VEC3 G_ZeroVector;
extern const DUST_Config D_L01_002AE9A8;
extern int D_L01_0026CC34;
extern int D_L01_0026CC38;
extern int D_L01_0026CC3C;
extern int D_L01_0026CC40;
extern int D_L01_0026CC44;
extern float sqrtf(float x);
extern float floorf(float x);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *m, unsigned int bone);
extern void MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3 *pos, unsigned int bone);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX3(MATRIX43 *out, const MATRIX3 *m);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float first, float step);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(PAR_SystemIdOrGroup *target, const SmokeMovingConeEmitter *emitter, int count, float first, float step);
extern void GENPAR_ClankRocketBootEmit__FiPC28GENPAR_ClankRocketBootConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff(
    int system, const GENPAR_ClankRocketBootConfig *config, const GENPAR_ConeVolume *volume,
    const VEC3 *velocity, const MATRIX4 *matrix, int count, float first, float step);

/* rand() goes up to 2^31. */
#define RAND_SCALE (1.0f / 2147483648.0f)

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ VEC3 *Row(MATRIX4 *m, int i)
{
    return (VEC3 *)&m->row[i];
}

static __inline__ void SetLastColumn(MATRIX4 *m, float x, float y, float z, float w)
{
    m->row[0].w = x;
    m->row[1].w = y;
    m->row[2].w = z;
    m->row[3].w = w;
}

static __inline__ float InvLength(const VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length = sqrtf(square);

    return 1.0f / length;
}

static __inline__ void SetDirection(VEC3 *out, const VEC4 *v)
{
    float inv = InvLength(v);

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    float x = v->x * scale;
    float y = v->y * scale;
    float z = v->z * scale;

    out->x += x;
    out->y += y;
    out->z += z;
}

/* These emit the whole particles due this frame and keep the fraction. */
static __inline__ void EmitDust(int system, float *start, const DUST_ConeEmitter *emitter, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

static __inline__ void EmitFlame(int system, float *start, const BootEmitter *emitter, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > 0.0f) {
        GENPAR_ClankRocketBootEmit__FiPC28GENPAR_ClankRocketBootConfigPC17GENPAR_ConeVolumePC4VEC3PC7MATRIX4iff(
            system, emitter->config, emitter->volume, emitter->velocity, emitter->matrix,
            (int)count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

static __inline__ void EmitSmoke(const int *system, float *start, const SmokeMovingConeEmitter *emitter, float rate)
{
    int id = *system;
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = id;
        target.isGroup = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(&target, emitter, (int)count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

void CLANK_EmitRockets__FP4MobyP4VEC4P15ClankRocketDataPC17ClankRocketConfig(Moby *moby, VEC4 *motion, ClankRocketData *data, const ClankRocketConfig *config)
{
    DUST_ConeEmitter dust;
    MATRIX4 bone;
    GENPAR_ConeVolume cone;
    BootEmitter flame;
    MATRIX4 smokeMatrix;
    SmokeMovingConeEmitter smoke;

    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(moby, &bone, 0x35);
    SetVec3(&dust.center, bone.row[3].x, bone.row[3].y, bone.row[3].z);
    SetVec3(&dust.velocity, 0.0f, 0.0f, 0.0f);
    SetDirection(&dust.axes.row[2], &bone.row[0]);
    SetDirection(&dust.axes.row[0], &bone.row[1]);
    SetDirection(&dust.axes.row[1], &bone.row[2]);
    AddScaled(&dust.center, &dust.axes.row[2], 0.05f);
    dust.opening = 0.5f;
    dust.innerRadius = 0.0f;
    dust.outerRadius = 0.0f;
    dust.config = &D_L01_002AE9A8;
    dust.parent = moby;
    if (config->alternate) {
        EmitDust(D_L01_0026CC38, &data->dust[0], &dust, config->dustRate);
    } else {
        EmitDust(D_L01_0026CC34, &data->dust[0], &dust, config->dustRate);
    }

    flame.config = config->flameConfig;
    flame.velocity = &G_ZeroVector;
    flame.matrix = &moby->matrix;
    flame.volume = &cone;
    VEC_CopyMat__FP8MATRIX43PC7MATRIX3((MATRIX43 *)&cone, &dust.axes);
    SetVec3(&cone.center, dust.center.x, dust.center.y, dust.center.z);
    cone.opening = 0.64577186f;
    cone.radius = 0.0f;
    cone.minOpening = 0.0f;
    cone.minAngle = -3.1415927f;
    cone.maxAngle = 3.1415927f;
    cone.radiusStep = cone.radius * RAND_SCALE;
    cone.openingStep = cone.opening * RAND_SCALE;
    cone.angleStep = (cone.maxAngle - cone.minAngle) * RAND_SCALE;
    if (config->alternate) {
        EmitFlame(D_L01_0026CC44, &data->flame[0], &flame, config->flameRate);
    } else {
        EmitFlame(D_L01_0026CC40, &data->flame[0], &flame, config->flameRate);
    }

    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Row(&smokeMatrix, 2), &moby->matrix, &dust.axes.row[1]);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Row(&smokeMatrix, 0), &moby->matrix, &dust.axes.row[0]);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Row(&smokeMatrix, 1), &moby->matrix, &dust.axes.row[2]);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Row(&smokeMatrix, 3), &moby->matrix, &dust.center);
    SetLastColumn(&smokeMatrix, 0.0f, 0.0f, 0.0f, 1.0f);
    smoke.matrix = &smokeMatrix;
    smoke.config = config->smokeConfig;
    smoke.coneAngle = 0.7853982f;
    smoke.motion.x = motion->x * 2.0f;
    smoke.motion.y = motion->y * 2.0f;
    smoke.motion.z = motion->z * 2.0f;
    smoke.velocity.x = config->smokeSpeed * smoke.motion.x;
    smoke.velocity.y = config->smokeSpeed * smoke.motion.y;
    smoke.velocity.z = config->smokeSpeed * smoke.motion.z;
    EmitSmoke(&D_L01_0026CC3C, &data->smoke[0], &smoke, config->smokeRate);

    MOBY_GetBoneModelPos__FPC4MobyP4VEC3Ui(moby, &dust.center, 0x39);
    AddScaled(&dust.center, &dust.axes.row[2], 0.05f);
    if (config->alternate) {
        EmitDust(D_L01_0026CC38, &data->dust[1], &dust, config->dustRate);
    } else {
        EmitDust(D_L01_0026CC34, &data->dust[1], &dust, config->dustRate);
    }
    SetVec3(&cone.center, dust.center.x, dust.center.y, dust.center.z);
    if (config->alternate) {
        EmitFlame(D_L01_0026CC44, &data->flame[1], &flame, config->flameRate);
    } else {
        EmitFlame(D_L01_0026CC40, &data->flame[1], &flame, config->flameRate);
    }
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Row(&smokeMatrix, 3), &moby->matrix, &dust.center);
    EmitSmoke(&D_L01_0026CC3C, &data->smoke[1], &smoke, config->smokeRate);
}
