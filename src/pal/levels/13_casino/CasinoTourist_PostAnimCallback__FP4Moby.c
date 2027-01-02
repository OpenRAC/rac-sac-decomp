/* CasinoTourist_PostAnimCallback__FP4Moby -- 3320 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * After the animation of a casino tourist, updates the two objects it plays with. While it plays cards, the first
 * one is turned to follow a bone of the hand at the time it reaches out, keeping its size, and the second one spins
 * in place from the time it is thrown.
 *
 * As in the retail code, the fourth components of the matrix rows and of the scale copied to a node are never set.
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

/* An aligned matrix from the x, y and z of four full rows. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Gives a node the matrix of four full rows, its scale kept apart from its axes. When the rows are not scaled,
   one class of nodes gets its scale back to one. */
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

/* An object of the scenery; its first four rows are its matrix. */
typedef struct Shrub {
    VEC4 mtx[4];                    /* 0x00 */
    int unk_40[2];
    ApeObj *obj;                    /* 0x48 */
} Shrub;

typedef struct CasinoTouristParams {
    char pad_00[0x40];
    Shrub *lever;                   /* 0x40 */
    Shrub *wheel;                   /* 0x44 */
} CasinoTouristParams;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct CasinoTouristContent {
    char pad_00[0x64];
    State *current;                 /* 0x064 */
    char pad_68[0x24];
    State playCards;                /* 0x08C */
    char pad_98[0x100];
    int effects;                    /* 0x198 */
} CasinoTouristContent;

typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *self);

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *self, MATRIX4 *out, unsigned int bone, int a,
                                                            int b);

extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(VEC4 *m, float x, float y, float z, float angle);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(int *effects, Moby *self);

static __inline__ void CopyVec(VEC3f *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetRow(VEC4 *out, const VEC3f *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3f *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3f *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void ScaleRow(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void NormalizeVec(VEC3f *v)
{
    float inverse = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    Scale(v, inverse);
}

/* Returns the length the row had, or zero when it was too short to be changed. */
static __inline__ float NormalizeRow(VEC4 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (squared < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(squared);
    ScaleRow(v, 1.0f / length);
    return length;
}

static __inline__ void CrossRows(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void ScaleRows(VEC4 *m, float scale)
{
    ScaleRow(&m[0], scale);
    ScaleRow(&m[1], scale);
    ScaleRow(&m[2], scale);
}

static __inline__ void SetAffine(VEC4 *m)
{
    m[0].w = 0.0f;
    m[1].w = 0.0f;
    m[2].w = 0.0f;
    m[3].w = 1.0f;
}

/* Turns the first object to the hand. */
static __inline__ void TurnToHand(Moby *self, CasinoTouristParams *params)
{
    MATRIX4 hand;
    VEC3f toHand;
    float length;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &hand, 12, 1, 0);
    Subtract(&toHand, &hand.row[3], &params->lever->mtx[3]);
    NormalizeVec(&toHand);
    length = NormalizeRow(&params->lever->mtx[0]);
    SetRow(&params->lever->mtx[1], &toHand);
    CrossRows(&params->lever->mtx[2], &params->lever->mtx[0], &params->lever->mtx[1]);
    ScaleRows(params->lever->mtx, length);
    SetAffine(params->lever->mtx);
}

/* Turns the second object around its own axis. */
static __inline__ void Spin(CasinoTouristParams *params)
{
    VEC3f pos;
    VEC3f axis;

    CopyVec(&pos, &params->wheel->mtx[3]);
    CopyVec(&axis, &params->wheel->mtx[2]);
    NormalizeVec(&axis);
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(params->wheel->mtx, axis.x, axis.y, axis.z, 1.0f);
    SetRow(&params->wheel->mtx[3], &pos);
    SetAffine(params->wheel->mtx);
}

void CasinoTourist_PostAnimCallback__FP4Moby(Moby *self)
{
    CasinoTouristParams *params = self->params;
    CasinoTouristContent *content = self->content;

    if (content->current == &content->playCards && params->lever != 0) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(self);

        if (time >= 49.0f * (1.0f / 25.0f) && time <= 66.0f * (1.0f / 25.0f)) {
            TurnToHand(self, params);
        }
        if (time >= 58.0f * (1.0f / 25.0f)) {
            Spin(params);
        }
    }
    if (params->lever != 0)
        PlaceObjKindOnRows(params->lever->obj, params->lever->mtx);
    if (params->wheel != 0)
        PlaceObjKindOnRows(params->wheel->obj, params->wheel->mtx);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&content->effects, self);
}
