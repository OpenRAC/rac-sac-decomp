/* SpikeActor_Update__FP12ACTOR_Troupe -- 1272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the phase of a troupe of spikes: every spike makes its step, then its model follows it;
 * when all of them report that they are done, the troupe rests again.
 */

#define DOM_W4_H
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
typedef struct MATRIX43 { VEC3f axis[3]; VEC3f pos; } MATRIX43;

/* The one-byte bool of C++, which comes back in a register of its own size. */
typedef struct Bool { unsigned char value; } Bool;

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

static __inline__ void PutAxis(AVec3 *d, const VEC3f *s)
{
    SetXyz(d, s->x, s->y, s->z);
}

/* A matrix of the scene graph from a packed matrix. */
static __inline__ void MtxFromPacked(AMtx *m, const MATRIX43 *src)
{
    PutAxis(Row(m, 0), &src->axis[0]);
    PutAxis(Row(m, 1), &src->axis[1]);
    PutAxis(Row(m, 2), &src->axis[2]);
    PutAxis(Row(m, 3), &src->pos);
}

/* Places a scene node: the scale is taken out of the matrix and goes to the node's own scale. */
static __inline__ void PlaceOnPacked(ApeObj *obj, const MATRIX43 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx t;
    int scaled;

    MtxFromPacked(&t, src);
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
    SetLtm(obj, &m);
}

/* The same for an object that may be missing. */
static __inline__ void PlaceObjOnPacked(ApeObj *obj, const MATRIX43 *src)
{
    if (obj)
        PlaceOnPacked(obj, src);
}

typedef struct SpikeActorTroupe SpikeActorTroupe;

typedef struct SpikeActor {
    MATRIX43 mtx;                   /* 0x00 */
    char pad30[0x20];
    ApeObj *obj;                    /* 0x50 */
} SpikeActor;

typedef struct SpikeBlock {
    struct SpikeBlock *next;        /* 0x00 */
    char pad04[8];
    SpikeActor *actors;             /* 0x0C */
    int count;                      /* 0x10 */
} SpikeBlock;

struct SpikeActorTroupe {
    char pad00[8];
    SpikeBlock *blocks;             /* 0x08 */
    char pad0C[0xC];
    int count;                      /* 0x18 */
    char pad1C[8];
    int phase;                      /* 0x24 */
};

typedef int (*SpikeStep)(SpikeActor *actor, SpikeActorTroupe *troupe);
extern int SpikeActor_StartLowering__FP10SpikeActorP16SpikeActorTroupe(SpikeActor *, SpikeActorTroupe *);
extern int SpikeActor_UpdateLowering__FP10SpikeActorP16SpikeActorTroupe(SpikeActor *, SpikeActorTroupe *);
extern int SpikeActor_StartRaising__FP10SpikeActorP16SpikeActorTroupe(SpikeActor *, SpikeActorTroupe *);
extern int SpikeActor_UpdateRaising__FP10SpikeActorP16SpikeActorTroupe(SpikeActor *, SpikeActorTroupe *);
extern void CAMSHAKE_RandomImpulse__Fff(float strength, float duration);

void SpikeActor_Update__FP12ACTOR_Troupe(SpikeActorTroupe *troupe)
{
    SpikeStep step;
    SpikeBlock *block;
    SpikeActor *actor;
    SpikeActor *end;
    int done;

    switch (troupe->phase) {
    case 3:
        step = SpikeActor_StartLowering__FP10SpikeActorP16SpikeActorTroupe;
        troupe->phase = 4;
        break;
    case 4:
        step = SpikeActor_UpdateLowering__FP10SpikeActorP16SpikeActorTroupe;
        break;
    case 1:
        CAMSHAKE_RandomImpulse__Fff(1.0f, 1.0f);
        step = SpikeActor_UpdateRaising__FP10SpikeActorP16SpikeActorTroupe;
        break;
    case 2:
        troupe->phase = 1;
        step = SpikeActor_StartRaising__FP10SpikeActorP16SpikeActorTroupe;
        break;
    case 0:
    default:
        return;
    }
    done = 0;
    for (block = troupe->blocks; block; block = block->next) {
        actor = block->actors;
        end = actor + block->count;
        do {
            if (step)
                done += step(actor, troupe);
            PlaceObjOnPacked(actor->obj, &actor->mtx);
            actor++;
        } while (actor != end);
        block->count = end - block->actors;
    }
    if (done == troupe->count && (troupe->phase == 1 || troupe->phase == 4))
        troupe->phase = 0;
}
