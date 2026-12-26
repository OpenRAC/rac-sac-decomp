/* Lvl04PistonBoss_Update__FP4Mobyf -- 7576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the two halves of the piston boss for one frame. Each mode is one step of the
 * attack: they wait, slam together from both sides, start to spin, keep on spinning,
 * roll along their curve, slow down, rest and draw apart again. Once tangled in a
 * blossom they only keep the player out of the area they block.
 *
 * As in the retail code, the fourth components of the matrix rows and of the scale copied to the
 * render object are never set, and the two terms of each easing curve whose factors are zero are
 * worked out and added all the same.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

/* A vector of the engine: four floats in one quadword. */
typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } v;
} AVec3;

typedef struct AMtx { AVec3 row[4]; } AMtx;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                  /* 0x60 */
} ApeGeomDef;

typedef struct ObjectColor {
    unsigned char c[4];
} ObjectColor;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                           /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                        /* 0x90 */
    unsigned long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long scaled : 1;
    unsigned long unk_A0_35 : 6;
    unsigned long opacity : 8;
    unsigned long unk_A0_49 : 15;
    char pad_A8[0x24];
    ApeGeomDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    unsigned int hiddenParts;           /* 0x118 */
    char pad_11C[0x14];
    ObjectColor color;                  /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ AVec3 *Row(AMtx *m, int index)
{
    return &m->row[index];
}

static __inline__ void SetVec(AVec3 *a, const VEC4 *b)
{
    float x = b->x;
    float y = b->y;
    float z = b->z;

    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* The bool a comparison gives: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool near;

    near.value = EeAbs(a - b) < epsilon;
    return near;
}

static __inline__ Bool IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = IsNear(a->v.x, b->v.x, epsilon).value && IsNear(a->v.y, b->v.y, epsilon).value
        && IsNear(a->v.z, b->v.z, epsilon).value;
    return equal;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void SetMatrix(ApeObj *object, const AMtx *m)
{
    CopyMtx(&object->mtx, m);
    Dirty__6ApeObj(object);
}

static __inline__ void ToAMtx(AMtx *out, const MATRIX4 *m)
{
    AMtx t;

    SetVec(Row(&t, 0), &m->row[0]);
    SetVec(Row(&t, 1), &m->row[1]);
    SetVec(Row(&t, 2), &m->row[2]);
    SetVec(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

/* Places a render object by a matrix whose axes may carry a scale. */
static __inline__ void SetObjectMatrix(ApeObj *object, const MATRIX4 *matrix)
{
    AVec3 scale;
    AMtx m;
    int scaled;

    if (object == 0)
        return;
    ToAMtx(&m, matrix);
    scaled = 0;
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled) {
        SetScale(object, &scale);
    } else if (object->def->hash == 0x6B11F90E) {
        SetScale(object, &_10AVec3Const$ONE);
    }
    SetMatrix(object, &m);
}

struct Moby;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                       /* 0x04 */
    char pad_08[0xC];
    unsigned char numPoints;            /* 0x14 */
} Curve;

typedef struct PistonBossParams {
    float halfGap;                      /* 0x00 */
    float waitTime;                     /* 0x04 */
    float openRate;                     /* 0x08 */
    float closeRate;                    /* 0x0C */
    float maxSpin;                      /* 0x10 */
    float field_14;                     /* 0x14 */
    float spinTime;                     /* 0x18 */
    float restTime;                     /* 0x1C */
    struct Moby *other;                 /* 0x20 */
    Curve *curve;                       /* 0x24 */
    float speed;                        /* 0x28 */
    char pad_2C[8];
    float squashDamage;                 /* 0x34 */
    struct Moby *target;                /* 0x38 */
    char pad_3C[8];
    void *blockTrigger;                 /* 0x44 */
    void *hideTrigger;                  /* 0x48 */
} PistonBossParams;

typedef struct PistonBossState {
    char pad_00[0x18];
    MATRIX4 start;                      /* 0x18 */
    MATRIX4 otherStart;                 /* 0x58 */
    VEC3 center;                        /* 0x98 */
    VEC3 lowStart;                      /* 0xA4 */
    VEC3 highStart;                     /* 0xB0 */
    VEC3 lowEnd;                        /* 0xBC */
    VEC3 highEnd;                       /* 0xC8 */
    float progress;                     /* 0xD4 */
    float spin;                         /* 0xD8 */
    float angle;                        /* 0xDC */
    float spinUp;                       /* 0xE0 */
    char pad_E4[4];
    unsigned int spinSound;             /* 0xE8 */
    unsigned char segment;              /* 0xEC */
    unsigned char destroyAtEnd;         /* 0xED */
} PistonBossState;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[5];
    unsigned char mode;                 /* 0x45 */
    char pad_46[6];
    ApeObj *object;                     /* 0x4C */
    char pad_50[4];
    PistonBossParams *params;           /* 0x54 */
    PistonBossState *state;             /* 0x58 */
    char pad_5C[8];
    int flags;                          /* 0x64 */
    char pad_68[8];
    float time;                         /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
} PLAYER;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int hash;
    unsigned int index;
} SOUND_ASSET_HANDLE;

#define POS(moby) ((VEC3 *)&(moby)->matrix.row[3])

extern PLAYER *g_pActivePlayer;

extern const SOUND_ASSET_HANDLE D_L11_003CA648;
extern const SOUND_ASSET_HANDLE D_L11_003CA650;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(void *trigger, float *x, float *z);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC4 *position);
extern void SetVisible__6ApeObjbT1(ApeObj *object, int visible, int a);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float f0, float f1, float f2, float f3, float f4, float f5);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float c, unsigned char d, int e);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const Curve *curve, unsigned char *segment, float distance, int forward, VEC3 *direction, float *t, int loop);
extern void Lvl04PistonBoss_GoToNextState__FP4Moby(Moby *self);
extern void Lvl04PistonBoss_CollideWithClank__FP4Mobyb(Moby *self, int push);
extern int Lvl04PistonBoss_CheckForBlossom__FP4Moby(Moby *self);
extern void Lvl04PistonBoss_CheckSquash__FP4Mobyf(Moby *self, float damage);
extern int Lvl04PistonBoss_Spin__FP4Mobyb(Moby *self, int stop);
extern void Lvl04PistonBoss_ShootSparks__FP4MobyUi(Moby *self, unsigned int count);
extern void Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(MATRIX4 *matrix, float angle, float alpha);
extern void Lvl04PistonBoss_Moved__FP4Moby(Moby *self);

/* Third degree polynomial. */
static __inline__ float Cubic(float a, float b, float c, float d, float t)
{
    float t2 = t * t;

    return a * t2 * t + b * t2 + c * t + d;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *from, const VEC3 *to, float s)
{
    out->x = from->x + (to->x - from->x) * s;
    out->y = from->y + (to->y - from->y) * s;
    out->z = from->z + (to->z - from->z) * s;
}

/* Point between two others that is approached ever faster. */
static __inline__ void EaseIn(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    Lerp(out, from, to, Cubic(-1.0f, 2.0f, 0.0f, 0.0f, t));
}

/* Point between two others, slow at both ends. */
static __inline__ void EaseInOut(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    Lerp(out, from, to, Cubic(-2.0f, 3.0f, 0.0f, 0.0f, t));
}

static __inline__ void UpdateRenderMatrix(Moby *moby)
{
    SetObjectMatrix(moby->object, &moby->matrix);
}

static __inline__ void SetVec4(VEC4 *out, const VEC3 *v, float w)
{
    CopyVec((VEC3 *)out, v);
    out->w = w;
}

void Lvl04PistonBoss_Update__FP4Mobyf(Moby *self, float dt)
{
    PistonBossParams *params = self->params;
    PistonBossState *state = self->state;
    float alpha;

    if (params->hideTrigger != 0) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->hideTrigger, &g_pActivePlayer->pos)) {
            self->flags |= 0x20;
            params->other->flags |= 0x20;
            if (params->other->object != 0)
                SetVisible__6ApeObjbT1(params->other->object, 0, 0);
        } else {
            self->flags &= ~0x20;
            params->other->flags &= ~0x20;
            if (params->other->object != 0)
                SetVisible__6ApeObjbT1(params->other->object, 1, 0);
        }
    }
    SetVisible__6ApeObjbT1(params->other->object, 0, 0);
    switch (self->mode) {
    case 0:
        self->time += 1.0f;
        if (self->time >= params->waitTime)
            Lvl04PistonBoss_GoToNextState__FP4Moby(self);
        Lvl04PistonBoss_CollideWithClank__FP4Mobyb(self, 0);
        break;
    case 1:
        state->progress += params->closeRate;
        if (state->progress < 1.0f) {
            EaseIn(POS(self), &state->lowStart, &state->center, state->progress);
            EaseIn(POS(params->other), &state->highStart, &state->center, state->progress);
            UpdateRenderMatrix(params->other);
        } else {
            CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(POS(self), 0.0f, 100.0f, 0.0f, 15.0f, 20.0f, 0.35f);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CA648, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            Lvl04PistonBoss_ShootSparks__FP4MobyUi(self, 60);
            Lvl04PistonBoss_GoToNextState__FP4Moby(self);
            Lvl04PistonBoss_CheckForBlossom__FP4Moby(self);
        }
        Lvl04PistonBoss_CollideWithClank__FP4Mobyb(self, 1);
        if (params->target != 0)
            Lvl04PistonBoss_CheckSquash__FP4Mobyf(self, params->squashDamage);
        break;
    case 2:
        if (!Lvl04PistonBoss_CheckForBlossom__FP4Moby(self)) {
            if (state->spinSound == 0)
                state->spinSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CA650, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            if (state->spin < params->maxSpin)
                state->spin += state->spinUp;
            else
                Lvl04PistonBoss_GoToNextState__FP4Moby(self);
            Lvl04PistonBoss_CollideWithClank__FP4Mobyb(self, 1);
            Lvl04PistonBoss_Spin__FP4Mobyb(self, 0);
            Lvl04PistonBoss_ShootSparks__FP4MobyUi(self, (unsigned int)(state->spin * 12.0f + 1.0f));
            alpha = state->spin;
            alpha /= params->maxSpin;
            Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(&self->matrix, state->angle, alpha);
            Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(&params->other->matrix, state->angle, alpha);
            UpdateRenderMatrix(params->other);
        }
        break;
    case 3:
        if (!Lvl04PistonBoss_CheckForBlossom__FP4Moby(self)) {
            if (state->spinSound == 0)
                state->spinSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CA650, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->time += 1.0f;
            if (self->time >= params->spinTime)
                Lvl04PistonBoss_GoToNextState__FP4Moby(self);
            Lvl04PistonBoss_CollideWithClank__FP4Mobyb(self, 1);
            Lvl04PistonBoss_Spin__FP4Mobyb(self, 0);
            alpha = 1.0f;
            Lvl04PistonBoss_ShootSparks__FP4MobyUi(self, (unsigned int)(state->spin * 12.0f + 1.0f));
            Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(&self->matrix, state->angle, alpha);
            Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(&params->other->matrix, state->angle, alpha);
            UpdateRenderMatrix(params->other);
        }
        break;
    case 4:
        if (state->spinSound == 0)
            state->spinSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CA650, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(POS(self), params->curve, &state->segment, params->speed, 1, 0, 0, 1))
            Lvl04PistonBoss_GoToNextState__FP4Moby(self);
        CopyVec(POS(params->other), POS(self));
        Lvl04PistonBoss_CollideWithClank__FP4Mobyb(self, 1);
        Lvl04PistonBoss_Spin__FP4Mobyb(self, 0);
        alpha = 1.0f;
        Lvl04PistonBoss_ShootSparks__FP4MobyUi(self, (unsigned int)(state->spin * 12.0f + 1.0f));
        Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(&self->matrix, state->angle, alpha);
        Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(&params->other->matrix, state->angle, alpha);
        UpdateRenderMatrix(params->other);
        break;
    case 5:
        if (!Lvl04PistonBoss_CheckForBlossom__FP4Moby(self)) {
            if (state->spinSound == 0)
                state->spinSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CA650, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            if (state->spin > 0.025f) {
                state->spin -= state->spinUp;
                Lvl04PistonBoss_Spin__FP4Mobyb(self, 0);
            } else {
                state->spin = 0.025f;
                if (Lvl04PistonBoss_Spin__FP4Mobyb(self, 1))
                    Lvl04PistonBoss_GoToNextState__FP4Moby(self);
            }
            Lvl04PistonBoss_CollideWithClank__FP4Mobyb(self, 0);
            Lvl04PistonBoss_ShootSparks__FP4MobyUi(self, (unsigned int)(state->spin * 12.0f + 1.0f));
            alpha = state->spin;
            alpha /= params->maxSpin;
            Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(&self->matrix, state->angle, alpha);
            Lvl04PistonBoss_RenderCyl__FP7MATRIX4ff(&params->other->matrix, state->angle, alpha);
            UpdateRenderMatrix(params->other);
        }
        break;
    case 6:
        if (!Lvl04PistonBoss_CheckForBlossom__FP4Moby(self)) {
            self->time += 1.0f;
            if (self->time >= params->restTime)
                Lvl04PistonBoss_GoToNextState__FP4Moby(self);
        }
        break;
    case 7:
        state->progress += params->openRate;
        if (state->progress < 1.0f) {
            if (params->curve != 0) {
                unsigned char last = params->curve->numPoints - 1;

                EaseInOut(POS(self), (const VEC3 *)&params->curve->points[last], &state->lowEnd, state->progress);
                EaseInOut(POS(params->other), (const VEC3 *)&params->curve->points[last], &state->highEnd, state->progress);
            } else {
                EaseInOut(POS(self), &state->center, &state->lowEnd, state->progress);
                EaseInOut(POS(params->other), &state->center, &state->highEnd, state->progress);
            }
            UpdateRenderMatrix(params->other);
        } else if (state->destroyAtEnd) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        } else {
            Lvl04PistonBoss_GoToNextState__FP4Moby(self);
        }
        Lvl04PistonBoss_CollideWithClank__FP4Mobyb(self, 0);
        break;
    case 8:
        if (params->blockTrigger != 0) {
            VEC4 pos;

            SetVec4(&pos, (const VEC3 *)&g_pActivePlayer->pos, 1.0f);
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->blockTrigger, &pos)) {
                TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->blockTrigger, &pos.x, &pos.z);
                PLAYER_SetPosition__FPC4VEC3(&pos);
            }
        }
        break;
    }
    Lvl04PistonBoss_Moved__FP4Moby(self);
}
