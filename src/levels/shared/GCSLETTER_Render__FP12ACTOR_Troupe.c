/* GCSLETTER_Render__FP12ACTOR_Troupe -- 1156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the model of every visible letter actor at the position and orientation of the actor,
 * until the instance buffer of the light-weight models is full.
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
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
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

typedef struct Letter {
    struct Letter *next;            /* 0x00 */
    char pad04[0xC8];
    MATRIX43 mtx;                   /* 0xCC */
    char padFC[0x138];
    float radius;                   /* 0x234 */
    char pad238[0x14];
    ApeObj *obj;                    /* 0x24C */
} Letter;

typedef struct LetterList { Letter *first; } LetterList;
typedef struct ACTOR_Block { struct ACTOR_Block *next; char pad04[8]; LetterList *list; } ACTOR_Block;
typedef struct ACTOR_Troupe { char pad00[8]; ACTOR_Block *blocks; char pad0C[0x14]; char model[4]; } ACTOR_Troupe;
typedef struct LetterVis { char pad00[0xFD]; unsigned char visible; } LetterVis;
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern unsigned LWMODEL_GetInstanceBuffer__Fv(void);
extern int LWMODEL_GetInstanceSpace__Fv(void);
extern int DISPLAY_IsShellVisible__FPC4VEC3ff(const VEC3f *pos, float radius, float range);

void GCSLETTER_Render__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    unsigned cur, end;
    ACTOR_Block *block;
    Letter *l;

    LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(troupe->model, 0);
    cur = LWMODEL_GetInstanceBuffer__Fv();
    end = cur + LWMODEL_GetInstanceSpace__Fv();
    if (cur >= end)
        return;
    for (block = troupe->blocks; block; block = block->next) {
        for (l = block->list->first; l; l = l->next) {
            if (l->obj) {
                SetVisible__6ApeObjbT1(l->obj, 1, 0);
                PlaceObjOnPacked(l->obj, &l->mtx);
            }
            ((LetterVis *)l)->visible = DISPLAY_IsShellVisible__FPC4VEC3ff(&l->mtx.pos, l->radius * 2.5f, l->radius * 5.0f);
            if (((LetterVis *)l)->visible & 1) {
                cur++;
                if (cur == end)
                    break;
            }
        }
    }
}
