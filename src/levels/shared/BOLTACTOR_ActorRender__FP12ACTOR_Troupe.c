/* BOLTACTOR_ActorRender__FP12ACTOR_Troupe -- 1704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the bolts of a troupe. The first pass sorts the visible ones by kind of model and moves their
 * scene nodes; the second packs one instance for each. Distant ones are translucent, packed from the end.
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

typedef struct BoltActor {
    char model[0x10];               /* 0x00 */
    ApeObj *obj;                    /* 0x10 */
    char pad14[2];
    unsigned short kind;            /* 0x16 */
    MATRIX43 mtx;                   /* 0x18 */
    float distance;                 /* 0x48 */
    char pad4C[0x50];
} BoltActor;

typedef struct ACTOR_Block { struct ACTOR_Block *next; char pad04[8]; BoltActor *actors; int count; } ACTOR_Block;
typedef struct ACTOR_Troupe { char pad00[8]; ACTOR_Block *blocks; } ACTOR_Troupe;
typedef struct BoltKind { int list; char pad04[0x28]; } BoltKind;
typedef struct Sphere { VEC3f center; float radius; } Sphere;
typedef struct LWMODEL_Material { int words[1]; } LWMODEL_Material;
typedef struct LWMODEL_PackedInstance { unsigned char data; } LWMODEL_PackedInstance;
typedef struct UberBOG { unsigned color; } UberBOG;
extern BoltKind D_L01_002AAAA8[];
extern UberBOG *G_UberBOG;
extern void *memset(void *dst, int value, unsigned size);
extern const Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *model, const void *geom);
extern int DISPLAY_IsSphereVisible__FPC4VEC3f(const VEC3f *center, float radius);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(LWMODEL_Material *material, unsigned a, unsigned b, int c);
extern LWMODEL_PackedInstance *LWMODEL_GetHeadInstance__Fv(void);
extern LWMODEL_PackedInstance *LWMODEL_GetTailInstance__Fv(void);
extern void LWMODEL_PushInstances__FP22LWMODEL_PackedInstanceT0(LWMODEL_PackedInstance *head, LWMODEL_PackedInstance *tail);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern void MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX3fff(void *out, int op, const void *in, float x, float y, float z);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(LWMODEL_PackedInstance *instance, const void *model, const MATRIX43 *m, unsigned color);

void BOLTACTOR_ActorRender__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    BoltActor *lists[3][256];
    int counts[3];
    ACTOR_Block *block;
    LWMODEL_Material material;

    memset(counts, 0, sizeof(counts));
    for (block = troupe->blocks; block; block = block->next) {
        BoltActor *actor = block->actors;
        BoltActor *end = actor + block->count;

        do {
            if (actor->distance < 35.0f) {
                int list = D_L01_002AAAA8[actor->kind].list;
                const Sphere *sphere = LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(actor, 0);

                if (DISPLAY_IsSphereVisible__FPC4VEC3f(&actor->mtx.pos, sphere->radius)) {
                    if (counts[list] == 256)
                        break;
                    lists[list][counts[list]++] = actor;
                    if (actor->obj) {
                        SetVisible__6ApeObjbT1(actor->obj, 1, 0);
                        PlaceObjOnPacked(actor->obj, &actor->mtx);
                    }
                } else {
                    if (actor->obj)
                        SetVisible__6ApeObjbT1(actor->obj, 0, 0);
                }
            }
        } while (++actor != end);
    }

    {
        unsigned color = G_UberBOG->color & 0xFFFFFF;
        int i;

        LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&material, 0xFFFFFFFF, 0xFFFFFFFF, 1);
        for (i = 0; i != 3; i++) {
            int count = counts[i];
            LWMODEL_PackedInstance *head;
            LWMODEL_PackedInstance *tail;
            int room;
            BoltActor **p;
            BoltActor **end;

            if (count == 0)
                continue;
            head = LWMODEL_GetHeadInstance__Fv();
            tail = LWMODEL_GetTailInstance__Fv();
            room = tail - head;
            if (room < count) {
                count = room;
                if (room == 0)
                    break;
            }
            p = lists[i];
            end = p + count;
            do {
                BoltActor *actor = *p;
                MATRIX43 m;
                LWMODEL_PackedInstance *instance;
                int alpha;
                float scale;

                scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(actor, 0);
                MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX3fff(&m, 0, &actor->mtx, scale, scale, scale);
                m.pos = actor->mtx.pos;
                if (actor->distance < 30.0f) {
                    instance = head++;
                    alpha = 0xFF;
                } else {
                    instance = --tail;
                    alpha = (1.0f - (actor->distance - 30.0f) * 0.2f) * 255.9f;
                }
                if (actor->obj)
                    actor->obj->opacity = alpha;
                LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(instance, actor, &m, color | alpha << 24);
            } while (++p != end);
            LWMODEL_GetHeadInstance__Fv();
            LWMODEL_GetTailInstance__Fv();
            LWMODEL_PushInstances__FP22LWMODEL_PackedInstanceT0(head, tail);
        }
    }
}
