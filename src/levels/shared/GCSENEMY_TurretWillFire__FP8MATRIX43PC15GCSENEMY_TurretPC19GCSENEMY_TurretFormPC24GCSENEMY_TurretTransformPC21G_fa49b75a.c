/* GCSENEMY_TurretWillFire__FP8MATRIX43PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T5PC15LWANIM_InstanceP15ApeGeomInstance -- 1232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a turret will fire on this frame. The aim is advanced by one step on a copy
 * of its angles; when one of the shots of the burst is due, the world matrix of the barrel is
 * returned and the answer is yes.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;
typedef struct AVec3 { int lanes __attribute__((mode(TI), aligned(16))); } AVec3;
typedef struct AMtx { AVec3 row[4]; } AMtx;

/* A row of a 4x4 matrix seen as plain floats. */
typedef struct FRow { float x, y, z, w; } FRow;

typedef struct Spring {
    float value;                            /* 0x00 */
    float speed;                            /* 0x04 */
    float target;                           /* 0x08 */
} Spring;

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
extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *scale);
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
extern void LWANIM_InstanceGetBoneWorldMatrix__FP8MATRIX43PC15LWANIM_InstanceiPC8MATRIX43(MATRIX43 *out, const struct LWANIM_Instance *anim, int bone, const MATRIX43 *world);

extern void GCSENEMY_TurretAim__FPfT0PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43PC4VEC3(
    float *yaw, float *pitch, const GCSENEMY_Turret *turret, const GCSENEMY_TurretForm *form,
    const struct GCSENEMY_TurretTransform *transform, const struct GCSENEMY_TurretConfig *config, const MATRIX43 *matrix,
    const VEC3 *target);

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
    float offset = *value - target;
    float v;
    float next;
    float angle;

    if (offset > 3.1415927f) {
        offset -= 6.2831855f;
    } else if (offset < -3.1415927f) {
        offset += 6.2831855f;
    }
    v = (*speed + offset * rate) * decay;
    next = v + offset * decay;
    *speed = v - next * rate;
    angle = next + target;
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    *value = angle;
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

static __inline__ float GetX(const FRow *r) { return r->x; }
static __inline__ float GetY(const FRow *r) { return r->y; }
static __inline__ float GetZ(const FRow *r) { return r->z; }

static __inline__ void GetRow(const FRow *in, VEC3 *out)
{
    out->x = GetX(in);
    out->y = GetY(in);
    out->z = GetZ(in);
}

static __inline__ void GetMtx(MATRIX43 *out, const AMtx *m)
{
    GetRow(RowOf((AMtx *)m, 0), &out->row[0]);
    GetRow(RowOf((AMtx *)m, 1), &out->row[1]);
    GetRow(RowOf((AMtx *)m, 2), &out->row[2]);
    GetRow(RowOf((AMtx *)m, 3), &out->row[3]);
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

static __inline__ void DampYaw(Spring *s, float rate, float decay) { DampAngle(&s->value, &s->speed, s->target, rate, decay); }
static __inline__ void DampPitch(Spring *s, float rate, float decay) { Damp(&s->value, &s->speed, s->target, rate, decay); }
static __inline__ void Aim(float *yaw, float *pitch, const GCSENEMY_Turret *self, const GCSENEMY_TurretForm *form, const struct GCSENEMY_TurretTransform *transform, const struct GCSENEMY_TurretConfig *config, const MATRIX43 *matrix) { GCSENEMY_TurretAim__FPfT0PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43PC4VEC3(yaw, pitch, self, form, transform, config, matrix, &D_L24_003A2EC8); }

int GCSENEMY_TurretWillFire__FP8MATRIX43PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T5PC15LWANIM_InstanceP15ApeGeomInstance(
    MATRIX43 *barrel, const GCSENEMY_Turret *self, const GCSENEMY_TurretForm *form,
    const struct GCSENEMY_TurretTransform *transform, const struct GCSENEMY_TurretConfig *config,
    const MATRIX43 *matrix, const MATRIX43 *animMatrix, const struct LWANIM_Instance *anim, ApeGeomInstance *geom)
{
    int count = form->burstCount;
    float fireTime = self->fireTime;
    float nextTime = fireTime - 1.0f;
    float interval = form->burstInterval;
    float time = interval * (float)(count - 1);
    int i;

    for (i = 0; i < count; i++) {
        if (nextTime <= time && time < fireTime) {
            Spring yaw;
            Spring pitch;

            yaw.value = self->yaw;
            yaw.speed = self->yawSpeed;
            pitch.value = self->pitch;
            pitch.speed = self->pitchSpeed;
            Aim(&yaw.target, &pitch.target, self, form, transform, config, matrix);
            if (self->wandering) {
                DampYaw(&yaw, form->wanderYawRate, form->wanderYawDecay);
                DampPitch(&pitch, form->wanderPitchRate, form->wanderPitchDecay);
            } else {
                DampYaw(&yaw, form->yawRate, form->yawDecay);
                DampPitch(&pitch, form->pitchRate, form->pitchDecay);
            }
            if (geom && GetSkeleton(geom)) {
                GetBoneMatrix(barrel, GetSkeleton(geom)->bones, form->barrelBone, matrix);
            } else {
                LWANIM_InstanceGetBoneWorldMatrix__FP8MATRIX43PC15LWANIM_InstanceiPC8MATRIX43(barrel, anim, form->barrelBone, animMatrix);
            }
            return 1;
        }
        time -= interval;
    }
    return 0;
}
