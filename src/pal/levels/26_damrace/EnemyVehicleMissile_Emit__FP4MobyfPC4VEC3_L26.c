/* EnemyVehicleMissile_Emit__FP4MobyfPC4VEC3 -- 976 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the dust and the smoke behind a flying missile of an enemy vehicle. The number of
 * particles grows with the square of the size, and what is left of a particle is kept for
 * the next frame.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { VEC3 xyz; float w; } VEC4;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX4 { VEC4 left, up, at, pos; } MATRIX4;

struct ParticleLook;

typedef struct DUST_ConeEmitter {
    MATRIX3 axes;               /* 0x00 */
    VEC3 pos;                   /* 0x24 */
    float cosAngle;             /* 0x30 */
    float unk_34;               /* 0x34 */
    float unk_38;               /* 0x38 */
    const struct ParticleLook *look;    /* 0x3C */
    VEC3 velocity;              /* 0x40 */
    float unk_4C;               /* 0x4C */
} DUST_ConeEmitter;

typedef struct SmokeMovingConeEmitter {
    const MATRIX4 *matrix;      /* 0x00 */
    float angle;                /* 0x04 */
    const struct ParticleLook *look;    /* 0x08 */
    VEC3 velocity;              /* 0x0C */
    VEC3 unk_18;                /* 0x18 */
} SmokeMovingConeEmitter;

typedef struct PAR_SystemIdOrGroup {
    int system;                 /* 0x00 */
    void *group;                /* 0x04 */
} PAR_SystemIdOrGroup;

typedef struct MissileVars {
    char pad_00[0xC];
    float dustCount;            /* 0x0C */
    float smokeCount;           /* 0x10 */
} MissileVars;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    MissileVars *vars;          /* 0x58 */
} Moby;

extern int D_L26_00203BE0;
extern int D_L26_00203BE4;
extern const struct ParticleLook D_L26_002374F0;
extern const struct ParticleLook D_L26_00237528;
extern float floorf(float x);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float first, float step);
extern void EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(PAR_SystemIdOrGroup *target, const SmokeMovingConeEmitter *emitter, int count, float first, float step);

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->xyz.x = v->xyz.x;
    out->xyz.y = v->xyz.y;
    out->xyz.z = v->xyz.z;
    out->w = v->w;
}

static __inline__ void Negate3(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void AddScaled3(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void EmitDust(int system, const DUST_ConeEmitter *emitter, float rate, float *count)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *count;
    float total = start + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)whole, (1.0f - start) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

static __inline__ void EmitSmoke(int system, const SmokeMovingConeEmitter *emitter, float rate, float *count)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *count;
    float total = start + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        PAR_SystemIdOrGroup target;

        target.system = system;
        target.group = 0;
        EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff(&target, emitter, (int)whole, (1.0f - start) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

void EnemyVehicleMissile_Emit__FP4MobyfPC4VEC3(Moby *moby, float size, const VEC3 *velocity)
{
    MissileVars *vars = moby->vars;
    float area = size * size;
    DUST_ConeEmitter dust;
    MATRIX4 matrix;
    SmokeMovingConeEmitter smoke;

    Set3(&dust.velocity, velocity->x * 0.2f, velocity->y * 0.2f, velocity->z * 0.2f);
    dust.cosAngle = 0.9238795f;
    AddScaled3(&dust.pos, &moby->matrix.pos.xyz, &moby->matrix.at.xyz, -0.5f);
    Negate3(&dust.axes.row[2], &moby->matrix.at.xyz);
    Negate3(&dust.axes.row[0], &moby->matrix.left.xyz);
    Copy3(&dust.axes.row[1], &moby->matrix.up.xyz);
    dust.unk_34 = 0.0f;
    dust.unk_38 = 0.0f;
    dust.look = &D_L26_002374F0;
    dust.unk_4C = 0.0f;
    EmitDust(D_L26_00203BE0, &dust, area * (200.0f * (1.0f / 50.0f)), &vars->dustCount);

    Copy4(&matrix.at, &moby->matrix.up);
    Copy4(&matrix.left, &moby->matrix.left);
    Negate3(&matrix.up.xyz, &moby->matrix.at.xyz);
    matrix.up.w = 0.0f;
    AddScaled3(&matrix.pos.xyz, &moby->matrix.pos.xyz, &moby->matrix.at.xyz, -0.5f);
    matrix.pos.w = 1.0f;
    smoke.matrix = &matrix;
    smoke.look = &D_L26_00237528;
    smoke.angle = 0.3926991f;
    Set3(&smoke.velocity, velocity->x, velocity->y, velocity->z);
    Set3(&smoke.unk_18, 0.0f, 0.0f, 0.0f);
    EmitSmoke(D_L26_00203BE4, &smoke, area * (600.0f * (1.0f / 50.0f)), &vars->smokeCount);
}
