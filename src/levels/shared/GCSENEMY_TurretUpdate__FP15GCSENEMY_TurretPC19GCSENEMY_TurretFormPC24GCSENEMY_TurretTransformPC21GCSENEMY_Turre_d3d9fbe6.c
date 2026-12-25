/* GCSENEMY_TurretUpdate__FP15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T4PC15LWANIM_InstanceP15ApeGeomInstance -- 1764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates one turret of an enemy. The turret turns towards the player with damped springs,
 * following a wandering offset that it picks again from time to time when it is in its
 * loose mode, and fires the shots of a burst whose moments fall in this frame, each from
 * the barrel bone. The skeleton is asked for twice, once to test it and once to use it.
 * The fourth components of the world matrix are not set before the product, and the
 * results of the two matrix calls, their destinations, are not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;
typedef struct AVec3 { int lanes __attribute__((mode(TI), aligned(16))); } AVec3;
typedef struct AMtx { AVec3 row[4]; } AMtx;

/* A row of a 4x4 matrix seen as plain floats. */
typedef struct FRow { float x, y, z, w; } FRow;

typedef struct GCSENEMY_Turret {
    float yaw;                              /* 0x00 */
    float yawSpeed;                         /* 0x04 */
    float yawTarget;                        /* 0x08 */
    float pitch;                            /* 0x0C */
    float pitchSpeed;                       /* 0x10 */
    float pitchTarget;                      /* 0x14 */
    float fireTime;                         /* 0x18 */
    float firePeriod;                       /* 0x1C */
    float wanderTime;                       /* 0x20 */
    float wanderYaw;                        /* 0x24 */
    float wanderPitch;                      /* 0x28 */
    unsigned char active;                   /* 0x2C */
    unsigned char wandering;                /* 0x2D */
} GCSENEMY_Turret;

typedef struct GCSENEMY_TurretForm {
    char pad_00[8];
    int barrelBone;                         /* 0x08 */
    char pad_0C[0x6C];
    int burstCount;                         /* 0x78 */
    float burstInterval;                    /* 0x7C */
    char pad_80[8];
    float yawRate;                          /* 0x88 */
    float yawDecay;                         /* 0x8C */
    char pad_90[0xC];
    float pitchRate;                        /* 0x9C */
    float pitchDecay;                       /* 0xA0 */
    float wanderTimeMin;                    /* 0xA4 */
    float wanderTimeMax;                    /* 0xA8 */
    float wanderYawMin;                     /* 0xAC */
    float wanderYawMax;                     /* 0xB0 */
    float wanderYawRate;                    /* 0xB4 */
    float wanderYawDecay;                   /* 0xB8 */
    float wanderPitchMin;                   /* 0xBC */
    float wanderPitchMax;                   /* 0xC0 */
    float wanderPitchRate;                  /* 0xC4 */
    float wanderPitchDecay;                 /* 0xC8 */
} GCSENEMY_TurretForm;

typedef struct ApeBone {
    char pad_00[8];
    const AMtx *matrix;                     /* 0x08 */
    const AVec3 *scale;                     /* 0x0C */
} ApeBone;

typedef struct ApeSkeletonInstance {
    char pad_00[0x30];
    ApeBone *bones;                         /* 0x30 */
} ApeSkeletonInstance;

typedef struct VMethod {
    short delta;
    short index;
    ApeSkeletonInstance *(*fn)(void *self);
} VMethod;

typedef struct ApeGeomInstance {
    char pad_00[0xC];
    const VMethod *vtbl;                    /* 0x0C */
} ApeGeomInstance;

struct GCSENEMY_TurretTransform;
struct GCSENEMY_TurretConfig;
struct LWANIM_Instance;

extern const VEC3 D_L24_003A2EC8;
extern int rand(void);
extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *scale);
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
extern void LWANIM_InstanceGetBoneWorldMatrix__FP8MATRIX43PC15LWANIM_InstanceiPC8MATRIX43(MATRIX43 *out, const struct LWANIM_Instance *anim, int bone, const MATRIX43 *world);
extern void GCSENEMY_TurretAim__FPfT0PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43PC4VEC3(
    float *yaw, float *pitch, const GCSENEMY_Turret *turret, const GCSENEMY_TurretForm *form,
    const struct GCSENEMY_TurretTransform *transform, const struct GCSENEMY_TurretConfig *config, const MATRIX43 *matrix,
    const VEC3 *target);
extern void GCSENEMY_TurretShootAtTarget__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43iPC4VEC3(
    const GCSENEMY_Turret *turret, const GCSENEMY_TurretForm *form, const struct GCSENEMY_TurretTransform *transform,
    const struct GCSENEMY_TurretConfig *config, const MATRIX43 *barrel, int shot, const VEC3 *target);

static __inline__ float Random(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

/* A random value between two limits, on a random side of zero. */
static __inline__ float RandomSigned(float low, float high)
{
    float range = high - low;
    float offset = range * ((float)rand() * (1.0f / 2147483648.0f));
    int side = RandomInt(2);

    return (low + offset) * (-1.0f + side * 2.0f);
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* One step of a critically damped spring; decay is exp(-rate). */
static __inline__ void Damp(float *value, float *speed, float target, float rate, float decay)
{
    float offset = *value - target;
    float v = (*speed + offset * rate) * decay;
    float next = v + offset * decay;

    *speed = v - next * rate;
    *value = next + target;
}

/* The same for an angle, which goes the short way round. */
static __inline__ void DampAngle(float *value, float *speed, float target, float rate, float decay)
{
    float offset = WrapAngle(*value - target);
    float v = (*speed + offset * rate) * decay;
    float next = v + offset * decay;

    *speed = v - next * rate;
    *value = WrapAngle(next + target);
}

static __inline__ ApeSkeletonInstance *GetSkeleton(ApeGeomInstance *geom)
{
    return geom->vtbl[7].fn((char *)geom + geom->vtbl[7].delta);
}

static __inline__ FRow *RowOf(AMtx *m, int i)
{
    return (FRow *)&m->row[i];
}

static __inline__ void SetRow(FRow *out, const VEC3 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetMtx(AMtx *out, const MATRIX43 *m)
{
    SetRow(RowOf(out, 0), &m->row[0]);
    SetRow(RowOf(out, 1), &m->row[1]);
    SetRow(RowOf(out, 2), &m->row[2]);
    SetRow(RowOf(out, 3), &m->row[3]);
}

static __inline__ void GetRow(const FRow *in, VEC3 *out)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void GetMtx(MATRIX43 *out, const AMtx *m)
{
    GetRow((const FRow *)&m->row[0], &out->row[0]);
    GetRow((const FRow *)&m->row[1], &out->row[1]);
    GetRow((const FRow *)&m->row[2], &out->row[2]);
    GetRow((const FRow *)&m->row[3], &out->row[3]);
}

static __inline__ AMtx *CopyMtx(AMtx *out, const AMtx *m)
{
    out->row[0] = m->row[0];
    out->row[1] = m->row[1];
    out->row[2] = m->row[2];
    out->row[3] = m->row[3];
    return out;
}

static __inline__ void GetLocal(AMtx *out, const ApeBone *bone)
{
    PreScale__4AMtxRC5AVec3(CopyMtx(out, bone->matrix), bone->scale);
}

/* The world matrix of a bone, its scale included. */
static __inline__ void GetBoneMatrix(MATRIX43 *out, const ApeBone *bones, int index, const MATRIX43 *world)
{
    AMtx result;
    AMtx parent;
    AMtx local;
    const ApeBone *bone;

    SetMtx(&parent, world);
    bone = &bones[index];
    GetLocal(&local, bone);
    Mul__4AMtxRC4AMtxT1(&result, &local, &parent);
    GetMtx(out, &result);
}

void GCSENEMY_TurretUpdate__FP15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T4PC15LWANIM_InstanceP15ApeGeomInstance(
    GCSENEMY_Turret *self, const GCSENEMY_TurretForm *form, const struct GCSENEMY_TurretTransform *transform,
    const struct GCSENEMY_TurretConfig *config, const MATRIX43 *matrix, const MATRIX43 *animMatrix,
    const struct LWANIM_Instance *anim, ApeGeomInstance *geom)
{
    int count;
    float interval;
    float time;
    float fireTime;
    float nextTime;
    int i;

    if (!self->active) {
        return;
    }
    if (self->wandering) {
        self->wanderTime -= 1.0f;
        if (self->wanderTime < 0.0f) {
            self->wanderTime = Random(form->wanderTimeMin, form->wanderTimeMax);
            self->wanderYaw = RandomSigned(form->wanderYawMin, form->wanderYawMax);
            self->wanderPitch = Random(form->wanderPitchMin, form->wanderPitchMax);
        }
        GCSENEMY_TurretAim__FPfT0PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43PC4VEC3(
            &self->yawTarget, &self->pitchTarget, self, form, transform, config, matrix, &D_L24_003A2EC8);
        DampAngle(&self->yaw, &self->yawSpeed, self->yawTarget, form->wanderYawRate, form->wanderYawDecay);
        Damp(&self->pitch, &self->pitchSpeed, self->pitchTarget, form->wanderPitchRate, form->wanderPitchDecay);
    } else {
        GCSENEMY_TurretAim__FPfT0PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43PC4VEC3(
            &self->yawTarget, &self->pitchTarget, self, form, transform, config, matrix, &D_L24_003A2EC8);
        DampAngle(&self->yaw, &self->yawSpeed, self->yawTarget, form->yawRate, form->yawDecay);
        Damp(&self->pitch, &self->pitchSpeed, self->pitchTarget, form->pitchRate, form->pitchDecay);
    }
    count = form->burstCount;
    fireTime = self->fireTime;
    nextTime = fireTime - 1.0f;
    interval = form->burstInterval;
    time = interval * (float)(count - 1);
    for (i = 0; i < count; i++) {
        if (nextTime <= time && time < fireTime) {
            MATRIX43 barrel;

            if (geom && GetSkeleton(geom)) {
                GetBoneMatrix(&barrel, GetSkeleton(geom)->bones, form->barrelBone, matrix);
            } else {
                LWANIM_InstanceGetBoneWorldMatrix__FP8MATRIX43PC15LWANIM_InstanceiPC8MATRIX43(&barrel, anim, form->barrelBone, animMatrix);
            }
            GCSENEMY_TurretShootAtTarget__FPC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43iPC4VEC3(
                self, form, transform, config, &barrel, i, &D_L24_003A2EC8);
        }
        time -= interval;
    }
    self->fireTime = nextTime;
    if (nextTime <= 0.0f) {
        self->fireTime = nextTime + self->firePeriod;
    }
}
