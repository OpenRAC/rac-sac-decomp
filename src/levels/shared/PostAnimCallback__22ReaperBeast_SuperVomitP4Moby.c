/* PostAnimCallback__22ReaperBeast_SuperVomitP4Moby -- 1888 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the reaper beast vomits, keeps the target point on the floor and inside the
 * cone in front of the beast, sprays dust from the mouth towards that point and
 * moves the vomit projectile there.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
} Moby;

typedef struct SuperVomitData {
    char pad_00[0x20];
    VEC3 target;                            /* 0x20 */
    Moby *projectile;                       /* 0x2C */
    float sprayTime;                        /* 0x30 */
    float mistTime;                         /* 0x34 */
    unsigned char fired;                    /* 0x38 */
} SuperVomitData;

typedef struct StateContext {
    char pad_00[0xC];
    SuperVomitData *data;                   /* 0x0C */
} StateContext;

typedef struct ReaperBeast_SuperVomit {
    int unk_00;                             /* 0x00 */
    StateContext *context;                  /* 0x04 */
} ReaperBeast_SuperVomit;

typedef struct DUST_ConeEmitter {
    MATRIX43 matrix;                        /* 0x00: right, up, forward, position */
    char pad_30[0x20];
} DUST_ConeEmitter;

extern const VEC3 G_UpVector;
extern float D_L03_003D75D8;
extern int D_L03_00294FC8;
extern int D_L03_00294FCC;
extern DUST_ConeEmitter D_L03_00294FD0;
extern DUST_ConeEmitter D_L03_00295020;

extern float sqrtf(float x);
extern float floorf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *matrix, unsigned int bone, int flag, int t);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float start, float step);
extern void PostAnimCallback__19ArenaFireProjectileP4Moby(ReaperBeast_SuperVomit *self, Moby *moby);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void VEC_ScaleBy(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ float VEC_Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void VEC_Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Returns the length; a vector that is too short gives the fallback direction. */
static __inline__ float VEC_NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float len2 = VEC_Dot(v, v);
    float len;
    float inv;

    if (len2 < 9.5367431640625e-7f) {
        VEC_Copy(out, fallback);
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    VEC_Scale(out, v, inv);
    return len;
}

static __inline__ void VEC_Normalize(VEC3 *v)
{
    float len2 = VEC_Dot(v, v);

    if (!(len2 < 9.5367431640625e-7f)) {
        float len = sqrtf(len2);
        float inv = 1.0f / len;

        VEC_ScaleBy(v, inv);
    }
}

/* The helpers below work in the horizontal plane and leave the height alone. */
static __inline__ float FlatDot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float FlatCross(const VEC3 *a, const VEC3 *b)
{
    return a->z * b->x - a->x * b->z;
}

static __inline__ void FlatCopy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void FlatScale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->z = s * a->z;
}

static __inline__ void FlatScaleBy(VEC3 *v, float s)
{
    v->x *= s;
    v->z *= s;
}

static __inline__ void FlatNormalize(VEC3 *out, const VEC3 *v)
{
    float len = sqrtf(FlatDot(v, v));
    float inv = 1.0f / len;

    FlatScale(out, v, inv);
}

static __inline__ float FlatNormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float len2 = FlatDot(v, v);
    float len;
    float inv;

    if (len2 < 9.5367431640625e-7f) {
        FlatCopy(out, fallback);
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    FlatScale(out, v, inv);
    return len;
}

/* Completes a matrix whose third row is the forward direction. */
static __inline__ void CompleteBasis(MATRIX43 *m, const VEC3 *up)
{
    VEC_Cross(&m->row[0], up, &m->row[2]);
    VEC_Normalize(&m->row[0]);
    VEC_Cross(&m->row[1], &m->row[2], &m->row[0]);
}

/* Emits as many particles as fit in the time gathered so far, and keeps the rest. */
static __inline__ void EmitOverTime(int system, const DUST_ConeEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

void PostAnimCallback__22ReaperBeast_SuperVomitP4Moby(ReaperBeast_SuperVomit *self, Moby *moby)
{
    SuperVomitData *data = self->context->data;

    if (data->fired) {
        MATRIX4 mouth;
        VEC3 toTarget;
        VEC3 flat;
        VEC3 facing;
        float distance;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &mouth, 7, 1, 0);
        GU_ClampToFloor__FP4VEC3fPfb(&data->target, 10.0f, 0, 1);
        VEC_Sub(&toTarget, &data->target, (const VEC3 *)&mouth.row[3]);
        VEC_Set(&flat, toTarget.x, 0.0f, toTarget.z);
        FlatNormalize(&facing, (const VEC3 *)&moby->matrix.row[2]);
        distance = FlatNormalizeOr(&flat, &flat, &toTarget);
        if (FlatDot(&flat, &facing) < D_L03_003D75D8) {
            const VEC3 *forward = (const VEC3 *)&moby->matrix.row[2];

            VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&flat, forward,
                FlatCross(&flat, forward) < 0.0f ? -0.7853982f : 0.7853982f);
            FlatScaleBy(&flat, distance);
            FlatCopy(&toTarget, &flat);
            VEC_Add(&data->target, &toTarget, (const VEC3 *)&mouth.row[3]);
        }
        VEC_NormalizeOr(&toTarget, &toTarget, (const VEC3 *)&mouth.row[0]);
        VEC_Copy(&D_L03_00294FD0.matrix.row[3], (const VEC3 *)&mouth.row[3]);
        VEC_Copy(&D_L03_00294FD0.matrix.row[2], &toTarget);
        CompleteBasis(&D_L03_00294FD0.matrix, &G_UpVector);
        VEC_Copy(&D_L03_00295020.matrix.row[3], (const VEC3 *)&mouth.row[3]);
        VEC_Copy(&D_L03_00295020.matrix.row[2], &toTarget);
        CompleteBasis(&D_L03_00295020.matrix, &G_UpVector);
        EmitOverTime(D_L03_00294FC8, &D_L03_00294FD0, &data->sprayTime, 1.0f);
        EmitOverTime(D_L03_00294FCC, &D_L03_00295020, &data->mistTime, 1.0f);
        VEC_Copy((VEC3 *)&data->projectile->matrix.row[3], &data->target);
        if (data->projectile != 0) {
            GU_ClampToFloor__FP4VEC3fPfb((VEC3 *)&data->projectile->matrix.row[3], 4.0f, 0, 1);
        }
    }
    PostAnimCallback__19ArenaFireProjectileP4Moby(self, moby);
}
