/* NunBus_Update__FP4Mobyf -- 3988 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the bus of the nuns to its target once it is released: it first straightens up while it gathers speed, then
 * turns to the target, with a jet behind it. When it is there it shrinks and goes away.
 * The retail code also copies the position of the bus into the matrix of the jet, where the place of the jet
 * overwrites it before it is read, and stores each partial sum of that place. It copies the fourth components of
 * that matrix, which it never reads. The rows and the scale of the scene object are copied with fourth components
 * that were never set. It adds zero to the power of the jet in the first phase. While the bus straightens up, it
 * tests the same time against both ends again for each component of the up axis. When it looks for the end of the
 * shrinking, it builds a truth value, tests that to build a second one, and tests the second one to act.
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

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef struct AMtxQ { u128 r[4]; } AMtxQ;
typedef struct VEC3f { float x, y, z; } VEC3f;
typedef struct VEC4 { float x, y, z, w; } VEC4;

/* The one-byte bool of C++, which comes back in a register of its own size. */
typedef struct Bool { unsigned char value; } Bool;

typedef struct RGBA8 { unsigned char r, g, b, a; } RGBA8;

/* A node of the scene graph. */
typedef struct ApeObj {
    char pad00[0x10];
    AMtx ltm;                         /* 0x10 */
    char pad50[0x40];
    AVec3 scale;                      /* 0x90 */
    unsigned long long flagsLow : 34; /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long flagsMid : 6;
    unsigned long long opacity : 8;
    unsigned long long flagsHigh : 15;
    char padA8[0x24];
    struct ApeClass *cls;             /* 0xCC */
    char padD0[0x48];
    int texture;                      /* 0x118 */
    char pad11C[0x14];
    RGBA8 tint;                       /* 0x130 */
} ApeObj;

typedef struct ApeClass { char pad00[0x60]; unsigned id; } ApeClass;
extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *self);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool near;

    near.value = EeAbs(a - b) < epsilon;
    return near;
}

static __inline__ Bool SameVec(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool same;

    same.value = 0;
    if (IsNear(a->x, b->x, epsilon).value && IsNear(a->y, b->y, epsilon).value && IsNear(a->z, b->z, epsilon).value)
        same.value = 1;
    return same;
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->r[i];
}

static __inline__ void CopyMtx4(AMtx *dst, const AMtx *src)
{
    u128 a = ((const AMtxQ *)src)->r[0];
    u128 b = ((const AMtxQ *)src)->r[1];
    u128 c = ((const AMtxQ *)src)->r[2];
    u128 d = ((const AMtxQ *)src)->r[3];

    ((AMtxQ *)dst)->r[0] = a;
    ((AMtxQ *)dst)->r[1] = b;
    ((AMtxQ *)dst)->r[2] = c;
    ((AMtxQ *)dst)->r[3] = d;
}

static __inline__ void SetScale(ApeObj *obj, const AVec3 *s)
{
    *(u128 *)&obj->scale = *(const u128 *)s;
    obj->scaled = !SameVec(&obj->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(obj);
}

static __inline__ void SetLtm(ApeObj *obj, const AMtx *m)
{
    CopyMtx4(&obj->ltm, m);
    Dirty__6ApeObj(obj);
}

static __inline__ void SetXyz(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void PutPos(AVec3 *d, const VEC4 *s)
{
    SetXyz(d, s->x, s->y, s->z);
}

/* Copies the four rows of a matrix; their fourth components stay unset. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Places a node by a world matrix, its scale kept apart from its axes. When the matrix has no scale, one
   class of nodes also gets its own scale back to one. */
static __inline__ void PlaceKindOnRows(ApeObj *obj, const VEC4 *row)
{
    AVec3 scale;
    AMtx m;
    AMtx t;
    int scaled;

    MtxFromRows(&t, row);
    CopyMtx4(&m, &t);
    scaled = 0;
    scale.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.x = EeSqrt(scale.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.y = EeSqrt(scale.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.z = EeSqrt(scale.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        SetScale(obj, &scale);
    else if (obj->cls->id == 0x6B11F90E)
        SetScale(obj, &_10AVec3Const$ONE);
    SetLtm(obj, &m);
}

static __inline__ void PlaceObjKindOnRows(ApeObj *obj, const VEC4 *row)
{
    if (obj)
        PlaceKindOnRows(obj, row);
}

typedef struct Moby Moby;
typedef struct MobyClass MobyClass;

/* A game object; its first four rows are its matrix. */
struct Moby {
    VEC4 mtx[4];                    /* 0x00 */
    MobyClass *cls;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad47;
    void *owner;                    /* 0x48 */
    ApeObj *obj;                    /* 0x4C */
    struct MobyType *type;          /* 0x50 */
    void *params;                   /* 0x54 */
    void *content;                  /* 0x58 */
    unsigned uid;                   /* 0x5C */
    char pad60[4];
    int flags;                      /* 0x64 */
    unsigned color;                 /* 0x68 */
    unsigned tint;                  /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short texture;         /* 0x74 */
    char pad76;
    unsigned char updateDist;       /* 0x77 */
    char pad78[3];
    unsigned char group;            /* 0x7B */
};

typedef struct MATRIX4 { VEC4 left, up, forward, pos; } MATRIX4;

typedef struct FLARE_ClusterConfig {
    float baseSize;                 /* 0x00 */
} FLARE_ClusterConfig;

typedef struct JET_Effect {
    char flares[0x30];              /* 0x00 */
    VEC3f previousPos;              /* 0x30 */
    VEC3f previousDirection;        /* 0x3C */
    VEC3f pos;                      /* 0x48 */
    VEC3f direction;                /* 0x54 */
    char pad_60[8];
} JET_Effect;

typedef struct JET_EffectConfig {
    int field_00;                   /* 0x00 */
    unsigned int texture;           /* 0x04 */
    float minSize;                  /* 0x08 */
    float sizeRange;                /* 0x0C */
    FLARE_ClusterConfig flares;     /* 0x10 */
} JET_EffectConfig;

typedef struct NunBusParams {
    Moby *target;                   /* 0x00 */
} NunBusParams;

typedef struct NunBusState {
    JET_Effect jet;                 /* 0x00 */
    VEC3f turn;                     /* 0x68 */
    float scale;                    /* 0x74 */
    unsigned int sound;             /* 0x78 */
} NunBusState;

typedef struct SoundHandle { unsigned int id; } SoundHandle;
typedef struct SpringParams SpringParams;
extern const VEC3f G_UpVector;
extern const VEC3f g_zeroVec3;
extern const SoundHandle G_invalidSoundHandle;
extern const SpringParams D_L23_002442F0;
extern const VEC3f D_L23_00244300;
extern const JET_EffectConfig D_L23_003405F0;
extern float sqrtf(float x);

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC4 *pos, float a,
                                                         float b, int flag, float c, float d, float e);

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC4 *pos);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int a);

extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *self, float *speed, float *angle,
                                                                        const VEC4 *target, const SpringParams *spring);

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *self, int a, int b, int c);

extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *effect, const JET_EffectConfig *config,
                                                                  float power);

extern void *FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    void *vertices, const void *cluster, const FLARE_ClusterConfig *config, int count, float size, const VEC4 *left,
    const VEC4 *up, const VEC4 *forward, const VEC3f *pos, unsigned int texture);

static __inline__ void CopyVec(VEC3f *out, const VEC3f *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void NegateVec(VEC3f *out, const VEC3f *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

/* Eases from one value to another, slow at both ends. */
static __inline__ float SmoothStep(const float *from, const float *to, float t)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    return (*to - *from) * (t * t * -2.0f * t + t * t * 3.0f) + *from;
}

static __inline__ void SmoothStepVec(VEC4 *out, const VEC3f *from, const VEC3f *to, float t)
{
    out->x = SmoothStep(&from->x, &to->x, t);
    out->y = SmoothStep(&from->y, &to->y, t);
    out->z = SmoothStep(&from->z, &to->z, t);
}

static __inline__ float Lerp(float from, float to, float t)
{
    return t * (to - from) + from;
}

static __inline__ Bool IsNearlyEqual(float a, float b)
{
    Bool result;

    result.value = __builtin_fabsf(a - b) <= 0.00001f;
    return result;
}

/* Moves a timer on and stops it at its end. */
static __inline__ void Advance(float *timer, float step)
{
    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
}

/* Eases a value while its timer runs, and tells when that is over. */
static __inline__ unsigned char EaseTo(float *value, float from, float to, float *timer, float step)
{
    Advance(timer, step);
    *value = SmoothStep(&from, &to, *timer);
    if (IsNearlyEqual(*timer, 1.0f).value)
        return 1;
    return 0;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void ScaleRow(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void NormalizeRow(VEC4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 9.5367431640625e-07f)
        return;
    ScaleRow(v, 1.0f / sqrtf(squared));
}

/* Makes the axes of a matrix perpendicular again, keeping its up axis. */
static __inline__ void Straighten(VEC4 *m)
{
    Cross(&m[0], &m[1], &m[2]);
    NormalizeRow(&m[0]);
    Cross(&m[2], &m[0], &m[1]);
    NormalizeRow(&m[2]);
}

/* Copies a matrix one number at a time. */
static __inline__ void CopyAxes(MATRIX4 *out, const VEC4 *m)
{
    out->forward.x = m[2].x;
    out->forward.y = m[2].y;
    out->forward.z = m[2].z;
    out->forward.w = m[2].w;
    out->left.x = m[0].x;
    out->left.y = m[0].y;
    out->left.z = m[0].z;
    out->left.w = m[0].w;
    out->up.x = m[1].x;
    out->up.y = m[1].y;
    out->up.z = m[1].z;
    out->up.w = m[1].w;
    out->pos.x = m[3].x;
    out->pos.y = m[3].y;
    out->pos.z = m[3].z;
    out->pos.w = m[3].w;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *base, const VEC4 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

/* Takes a point from the space of a moby to the world. */
static __inline__ void LocalToWorld(VEC4 *out, const Moby *moby, const VEC3f *v)
{
    AddScaled(out, &moby->mtx[3], &moby->mtx[0], v->x);
    AddScaled(out, out, &moby->mtx[1], v->y);
    AddScaled(out, out, &moby->mtx[2], v->z);
}

/* Moves a jet and remembers where it was before. */
static __inline__ void MoveJet(JET_Effect *effect, const JET_EffectConfig *config, const VEC3f *pos,
                               const VEC3f *direction, float power)
{
    CopyVec(&effect->previousPos, &effect->pos);
    CopyVec(&effect->previousDirection, &effect->direction);
    CopyVec(&effect->pos, pos);
    CopyVec(&effect->direction, direction);
    JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(effect, config, power);
}

static __inline__ void DrawJet(const JET_Effect *effect, const JET_EffectConfig *config, const MATRIX4 *m, float power)
{
    FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
        0, effect->flares, &config->flares, 2, config->minSize + config->sizeRange * power, &m->left, &m->up,
        &m->forward, &effect->pos, config->texture);
}

static __inline__ float DistanceSqXZ(const VEC4 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static __inline__ void StopSound(NunBusState *state)
{
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 0);
        state->sound = G_invalidSoundHandle.id;
    }
}

void NunBus_Update__FP4Mobyf(Moby *self, float dt)
{
    NunBusParams *params = self->params;
    NunBusState *state = self->content;

    if (self->state == 1) {
        float power = 0.0f;
        float speed = 0.0f;
        MATRIX4 axes;

        if (self->phase == 0) {
            Advance(&self->timer, 1.0f / (1.5f * 25.0f));
            power = Lerp(0.0f, 0.4f, self->timer);
            {
                float from = 4.0f * (1.0f / 25.0f);
                float to = 10.0f * (1.0f / 25.0f);

                speed = SmoothStep(&from, &to, self->timer);
            }
            SmoothStepVec(&self->mtx[1], &state->turn, &G_UpVector, self->timer);
            Straighten(self->mtx);
            if (self->timer >= 1.0f) {
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x945316C5, &self->mtx[3], 1.0f, 1.0f, 1,
                                                              1.0f, 1.0f, 1.0f);
                CopyVec(&state->turn, &g_zeroVec3);
                self->phase = 1;
                self->timer = 0.0f;
            }
        } else if (self->phase == 1) {
            Advance(&self->timer, 1.0f / (1.5f * 25.0f));
            power = Lerp(0.6f, 1.0f, self->timer);
            {
                float from = 20.0f * (1.0f / 25.0f);
                float to = 25.0f * (1.0f / 25.0f);

                speed = SmoothStep(&from, &to, self->timer);
            }
            GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(self, &state->turn.x, &state->turn.z,
                                                                       &params->target->mtx[3], &D_L23_002442F0);
        }
        CopyAxes(&axes, self->mtx);
        NegateVec((VEC3f *)&axes.forward, (VEC3f *)&axes.forward);
        NegateVec((VEC3f *)&axes.left, (VEC3f *)&axes.left);
        LocalToWorld(&axes.pos, self, &D_L23_00244300);
        MoveJet(&state->jet, &D_L23_003405F0, (VEC3f *)&axes.pos, (VEC3f *)&axes.forward, power);
        DrawJet(&state->jet, &D_L23_003405F0, &axes, power);
        AddScaled(&self->mtx[3], &self->mtx[3], &self->mtx[2], speed);
        if (SOUND_IsHandleValid__FUi(state->sound))
            SOUND_SetPosition__FUiPC4VEC3(state->sound, &self->mtx[3]);
        if (DistanceSqXZ(&params->target->mtx[3], &self->mtx[3]) <= 1.0f) {
            StopSound(state);
            state->scale = 1.0f;
            self->state = 2;
            self->timer = 0.0f;
        }
    } else if (self->state == 2) {
        float scale;
        float ratio;

        if (EaseTo(&scale, 1.0f, 0.01f, &self->timer, 1.0f / (3.0f * 25.0f))) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        ratio = scale / state->scale;
        ScaleRow(&self->mtx[0], ratio);
        ScaleRow(&self->mtx[1], ratio);
        ScaleRow(&self->mtx[2], ratio);
        state->scale = scale;
    }
    PlaceObjKindOnRows(self->obj, self->mtx);
}
