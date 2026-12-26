/* Lvl04PistonBoss_GoToNextState__FP4Moby -- 5296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the piston boss on to the next step of its cycle: puts its two halves where that step starts, stops or
 * starts the sound and sets how long the step waits. The fourth components of the measured scale and of the
 * matrix rows copied to the scene node are never set.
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

/* An aligned matrix from the four rows of a moby; the fourth components stay unset. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Places a node by a matrix whose axes may carry a scale, which goes to the scale of the node. Without one, a node of
 * one class gets its scale set back to one. */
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

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xC];
    unsigned char numPoints;        /* 0x14 */
} Curve;

typedef struct PistonBossParams {
    float halfGap;                  /* 0x00 */
    char pad_04[0xC];
    float pause;                    /* 0x10 */
    char pad_14[8];
    float endPause;                 /* 0x1C */
    Moby *other;                    /* 0x20 */
    Curve *curve;                   /* 0x24 */
} PistonBossParams;

typedef struct PistonBossState {
    char pad_00[0x98];
    VEC3f center;                   /* 0x98 */
    VEC3f lowStart;                 /* 0xA4 */
    VEC3f highStart;                /* 0xB0 */
    VEC3f lowEnd;                   /* 0xBC */
    VEC3f highEnd;                  /* 0xC8 */
    float time;                     /* 0xD4 */
    float wait;                     /* 0xD8 */
    char pad_DC[0xC];
    unsigned int sound;             /* 0xE8 */
} PistonBossState;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
extern const SOUND_ASSET_HANDLE D_L11_003CA640;

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *self, const SOUND_ASSET_HANDLE *sound,
                                                                          float a, float b, int flag, float c,
                                                                          unsigned char d, int e);

extern void MOBY_StopSound__FUi(unsigned int handle);

static __inline__ void CopyVec(VEC3f *out, const VEC3f *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void PlaySlam(Moby *self)
{
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L11_003CA640, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

/* Puts both halves at the end of the curve, or at the middle when there is no curve. */
static __inline__ void MoveToEnd(Moby *self, const PistonBossParams *params, const PistonBossState *state)
{
    if (params->curve) {
        unsigned char last = params->curve->numPoints - 1;

        CopyVec((VEC3f *)&self->mtx[3], (const VEC3f *)&params->curve->points[last]);
        CopyVec((VEC3f *)&params->other->mtx[3], (const VEC3f *)&params->curve->points[last]);
    } else {
        CopyVec((VEC3f *)&self->mtx[3], &state->center);
        CopyVec((VEC3f *)&params->other->mtx[3], &state->center);
    }
}

void Lvl04PistonBoss_GoToNextState__FP4Moby(Moby *self)
{
    PistonBossState *state = self->content;
    PistonBossParams *params = self->params;

    self->timer = 0.0f;
    state->time = 0.0f;
    switch (self->state) {
    case 0:
        self->state = 1;
        PlaySlam(self);
        break;
    case 1:
        if (params->pause != 0.0f) {
            self->state = 2;
            state->wait = 0.0f;
        } else if (params->endPause != 0.0f) {
            self->state = 6;
        } else {
            self->state = 7;
            PlaySlam(self);
        }
        CopyVec((VEC3f *)&self->mtx[3], &state->center);
        CopyVec((VEC3f *)&params->other->mtx[3], &state->center);
        PlaceObjKindOnRows(params->other->obj, params->other->mtx);
        break;
    case 2:
        if (params->curve)
            self->state = 4;
        else
            self->state = 3;
        state->wait = params->pause;
        break;
    case 3:
    case 4:
        state->wait = params->pause;
        self->state = 5;
        break;
    case 5:
        if (state->sound)
            MOBY_StopSound__FUi(state->sound);
        MoveToEnd(self, params, state);
        PlaceObjKindOnRows(params->other->obj, params->other->mtx);
        state->wait = 0.0f;
        self->state = 6;
        break;
    case 6:
        MoveToEnd(self, params, state);
        PlaceObjKindOnRows(params->other->obj, params->other->mtx);
        self->state = 7;
        PlaySlam(self);
        break;
    case 7:
        CopyVec((VEC3f *)&self->mtx[3], &state->lowEnd);
        CopyVec((VEC3f *)&params->other->mtx[3], &state->highEnd);
        PlaceObjKindOnRows(params->other->obj, params->other->mtx);
        self->state = 0;
        break;
    }
}
