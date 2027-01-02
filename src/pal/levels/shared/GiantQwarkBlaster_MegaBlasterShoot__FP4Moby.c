/* GiantQwarkBlaster_MegaBlasterShoot__FP4Moby -- 1992 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fires the mega blaster for one frame: aims the beam, damages what it hits,
 * and draws its cubic lasers and flash cylinders until the shot is stopped.
 */

typedef struct VEC2 {
    float x, y;                             /* 0x00 */
} VEC2;

typedef struct VEC3 {
    float x, y, z;                          /* 0x00 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;                       /* 0x00 */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];                            /* 0x00 */
} MATRIX43;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float damage, int type, int strength, const VEC4 *pos,
                  const VEC4 *direction, Moby *attacker);   /* 0x20 */
} MobyType;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct Cylinder {
    float u, v;                             /* 0x00 */
} Cylinder;

typedef struct CylinderConfig CylinderConfig;
typedef struct FLASH_EmitterConfig FLASH_EmitterConfig;

typedef struct CubicLaserTroupe {
    char pad_00[0x24];
} CubicLaserTroupe;

typedef struct BlasterState {
    PLAYER *player;                         /* 0x00 */
    float coolDown;                         /* 0x04 */
    char reticle[0x28];                     /* 0x08 */
    Moby *target;                           /* 0x30 */
    CubicLaserTroupe lasers;                /* 0x34 */
    VEC3 beamStart;                         /* 0x58 */
    VEC3 beamEnd;                           /* 0x64 */
    float reach;                            /* 0x70 */
    Cylinder cylinders[2];                  /* 0x74 */
    unsigned char fireNow;                  /* 0x84 */
    unsigned char stopMega;                 /* 0x85 */
} BlasterState;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    BlasterState *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
};

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
    int kind;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;                /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char D_L05_00203410;
extern int D_L05_00203390;                  /* screen flash */
extern const FLASH_EmitterConfig g_gqbFlashConfig;
extern const VEC3 D_L05_00238640;           /* muzzle offset */
extern const CylinderConfig D_L05_00238660;
extern const CylinderConfig D_L05_00238680;
extern unsigned int D_L05_0033745C;         /* cylinder material */
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern float cosf(float x);
extern void SCREENFLASH_Emit__FiPC19FLASH_EmitterConfig(int flash, const FLASH_EmitterConfig *config);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int GiantQwarkBlaster_GetTargetPos__FP4MobyP4VEC3(Moby *moby, VEC3 *out);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
    float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a,
    int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *hit, VEC3 *hitPos, CollSurfaceInfo *info, const VEC3 *center, float radius, int a,
    int b, Moby *ignore);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int a, unsigned int b,
    unsigned int c, int type, int strength, unsigned int d);
extern void CubicLaser_Emit__FP16CubicLaserTroupePC4VEC2T1i(CubicLaserTroupe *troupe, const VEC2 *a,
                                                           const VEC2 *b, int count);
extern void GiantQwarkBlaster_CylinderUpdate__FP8CylinderPC14CylinderConfigPC8MATRIX43fUi(
    Cylinder *cylinder, const CylinderConfig *config, const MATRIX43 *matrix, float t,
    unsigned int material);

/* The first three components of a four component vector. */
static __inline__ VEC3 *AsPoint(VEC4 *v)
{
    return (VEC3 *)v;
}

static __inline__ void SubVectors(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddVectors(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void NegateVector(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void ScaleVector(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void CrossProduct(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *v)
{
    float scale = 1.0f / Length(v);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return t * (b - a) + a;
}

/* The unit vector at an angle from the y axis. */
static __inline__ void SetDirection(VEC2 *out, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    out->x = s;
    out->y = c;
}

void GiantQwarkBlaster_MegaBlasterShoot__FP4Moby(Moby *self)
{
    BlasterState *state = self->state;
    VEC4 direction;
    VEC3 aim;
    CollSurfaceInfo info;
    VEC3 hitPos;
    VEC2 inner;
    VEC2 outer;
    MATRIX43 m;
    float distance;
    float hitTime;
    float t;
    float innerAngle;
    float outerAngle;
    VEC3 *start;
    VEC3 *end;
    Moby *hitMoby;

    self->timer -= 1.0f;
    if (self->timer < 0.0f)
        self->timer = 0.0f;
    if (state->stopMega) {
        if (D_L05_00203410)
            pGV->field_42 = 1;
        D_L05_00203410 = 0;
        SCREENFLASH_Emit__FiPC19FLASH_EmitterConfig(D_L05_00203390, &g_gqbFlashConfig);
        self->phase = 3;
        MOBY_SnapMobyAnim__FP4MobyUif(self, 4, 0.0f);
    }

    direction.w = 1.0f;
    start = &state->beamStart;
    end = &state->beamEnd;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(start, &self->matrix, &D_L05_00238640);
    if (state->target != 0) {
        GiantQwarkBlaster_GetTargetPos__FP4MobyP4VEC3(self, &aim);
        SubVectors(AsPoint(&direction), &aim, &state->beamStart);
        Normalize(AsPoint(&direction));
    } else {
        NegateVector(AsPoint(&direction), (const VEC3 *)&self->matrix.row[1]);
    }

    hitMoby = 0;
    if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
            &distance, &info, start, AsPoint(&direction), 300.0f, 0x28, 0,
            state->player->moby, 0, 0)
        && info.kind == 2) {
        AddScaled(&aim, start, AsPoint(&direction), distance);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x25, &aim);
        hitMoby = info.moby;
        if (hitMoby->type->damage != 0)
            hitMoby->type->damage(hitMoby, 20.0f * (1.0f / 25.0f), 1, 3, &self->matrix.row[3], &direction, self);
    }
    if (distance <= 50.0f)
        distance = 50.0f;
    AddScaled(end, start, AsPoint(&direction), distance);
    if (state->stopMega) {
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x26, end);
        GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
            end, 1.0f, 40.0f, self, 0x29, 1, 0x236, 0, 2, 0);
    }

    AddScaled(&aim, start, AsPoint(&direction), state->reach);
    if (MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(
            &hitTime, &hitPos, &info, &aim, 0.6f, 0x28, 0, state->player->moby)
        && info.kind == 2) {
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x25, &hitPos);
        if (info.moby != hitMoby && info.moby->type->damage != 0)
            info.moby->type->damage(info.moby, 20.0f * (1.0f / 25.0f), 1, 3, &self->matrix.row[3], &direction, self);
    }
    state->reach += 1.2f;
    if (state->reach >= distance)
        state->reach -= distance;

    t = 1.0f - self->timer / 75.0f;
    innerAngle = Lerp(1.57079637f, 0.52359879f, t);
    outerAngle = Lerp(0.0f, -0.52359879f, t);
    SetDirection(&inner, innerAngle);
    SetDirection(&outer, outerAngle);
    CubicLaser_Emit__FP16CubicLaserTroupePC4VEC2T1i(&state->lasers, &inner, &outer, 12);

    SubVectors(&m.row[2], &state->beamEnd, &state->beamStart);
    ScaleVector(&m.row[2], 0.5f);
    CrossProduct(&m.row[0], &G_UpVector, &m.row[2]);
    Normalize(&m.row[0]);
    CrossProduct(&m.row[1], &m.row[2], &m.row[0]);
    Normalize(&m.row[1]);
    AddVectors(&m.row[3], &state->beamStart, &m.row[2]);
    GiantQwarkBlaster_CylinderUpdate__FP8CylinderPC14CylinderConfigPC8MATRIX43fUi(
        &state->cylinders[0], &D_L05_00238660, &m, t, D_L05_0033745C);
    GiantQwarkBlaster_CylinderUpdate__FP8CylinderPC14CylinderConfigPC8MATRIX43fUi(
        &state->cylinders[1], &D_L05_00238680, &m, t, D_L05_0033745C);
}
