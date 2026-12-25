/* GCSMEGAROCK_Render__FP12ACTOR_Troupe -- 1524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the megarocks of a troupe: gives each one's matrix, with its scale split
 * off, to its render object, culls it against the view and draws each visible
 * one, tinted by its damage flash, as an animated instance.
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
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;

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
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
    char pad_A8[0x24];
    ApeGeomDef *def;                    /* 0xCC */
    char pad_D0[0x60];
    ObjectColor color;                  /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ AVec3 *Row(AMtx *m, int index)
{
    return &m->row[index];
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(EeAbs(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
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

static __inline__ void SetVec3(AVec3 *a, const VEC3 *b)
{
    float x = b->x;
    float y = b->y;
    float z = b->z;

    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ void ToAMtx43(AMtx *out, const MATRIX43 *m)
{
    AMtx t;

    SetVec3(Row(&t, 0), &m->row[0]);
    SetVec3(Row(&t, 1), &m->row[1]);
    SetVec3(Row(&t, 2), &m->row[2]);
    SetVec3(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

/* The same for a matrix of four plain vectors. */
static __inline__ void SetObjectMatrix43(ApeObj *object, const MATRIX43 *matrix)
{
    AVec3 scale;
    AMtx m;
    int scaled;

    if (object == 0)
        return;
    ToAMtx43(&m, matrix);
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
    }
    SetMatrix(object, &m);
}

typedef struct Actor {
    struct Actor *next;                 /* 0x000 */
    char pad_004[6];
    unsigned char visible;              /* 0x00A */
    char pad_00B[0x1FD];
    MATRIX43 world;                     /* 0x208 */
    MATRIX43 model;                     /* 0x238 */
    char pad_268[0x138];
    float scale;                        /* 0x3A0 */
    char pad_3A4[0xC];
    float flash;                        /* 0x3B0 */
    char pad_3B4[0x21C];
    struct LWANIM_Instance *animation;  /* 0x5D0 */
    char pad_5D4[0x3F0];
    ApeObj *object;                     /* 0x9C4 */
} Actor;

typedef struct ActorList {
    Actor *first;                       /* 0x00 */
} ActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;            /* 0x00 */
    char pad_04[8];
    ActorList *actors;                  /* 0x0C */
} ActorBlock;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                 /* 0x08 */
    char pad_0C[0x10];
    char material[4];                   /* 0x1C */
    char model[4];                      /* 0x20 */
} ACTOR_Troupe;

typedef struct UberBOG {
    unsigned int color;                 /* 0x00 */
} UberBOG;

extern UberBOG *G_UberBOG;
extern void LWMODEL_RenderAnimatedInstancesBegin__FP12LWMODEL_FileP16LWMODEL_Material(void *model, void *material);
extern void SetVisible__6ApeObjbT1(ApeObj *object, int visible, int children);
extern unsigned char DISPLAY_IsShellVisible__FPC4VEC3ff(const VEC3 *pos, float inner, float outer);
extern char *LWMODEL_AllocInstances__FUi(unsigned int count);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(char *out, const void *model, const MATRIX43 *mtx, unsigned int color);
extern void LWMODEL_RenderAnimatedInstances__FP22LWMODEL_PackedInstanceiP12LWMODEL_FileP16LWMODEL_MaterialP15LWANIM_Instancei(char *instances, int count, void *model, void *material, struct LWANIM_Instance *animation, int flags);
extern void LWMODEL_RenderAnimatedInstancesEnd__FP12LWMODEL_FileP16LWMODEL_Material(void *model, void *material);

static __inline__ void Unpack(ObjectColor *out, unsigned int color)
{
    out->c[0] = color;
    out->c[1] = color >> 8;
    out->c[2] = color >> 16;
    out->c[3] = color >> 24;
}

static __inline__ void SetActorColor(Actor *actor, const ObjectColor *in)
{
    ObjectColor color = *in;

    actor->object->color = color;
}

void GCSMEGAROCK_Render__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    unsigned int scene = G_UberBOG->color;
    float red = (int)(scene & 0xFF) - 255;
    float green = (scene >> 8) & 0xFF;
    float blue = (scene >> 16) & 0xFF;
    ActorBlock *block;
    Actor *actor;

    LWMODEL_RenderAnimatedInstancesBegin__FP12LWMODEL_FileP16LWMODEL_Material(troupe->model, troupe->material);
    for (block = troupe->blocks; block != 0; block = block->next) {
        for (actor = block->actors->first; actor != 0; actor = actor->next) {
            if (actor->object != 0) {
                SetVisible__6ApeObjbT1(actor->object, 1, 0);
                SetObjectMatrix43(actor->object, &actor->world);
            }
            actor->visible = DISPLAY_IsShellVisible__FPC4VEC3ff(&actor->world.row[3], actor->scale * 4.5f, actor->scale * 10.0f);
            if (actor->visible & 1) {
                int green8 = green * actor->flash;
                int blue8 = blue * actor->flash;
                int red8 = red * actor->flash + 255.0f;
                unsigned int opaqueGreen = (green8 << 8) | 0xFF000000;
                unsigned int color = (blue8 << 16) | opaqueGreen | red8;
                char *instance;

                if (actor->object != 0) {
                    ObjectColor unpacked;

                    Unpack(&unpacked, color);
                    SetActorColor(actor, &unpacked);
                }
                instance = LWMODEL_AllocInstances__FUi(1);
                LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(instance, troupe->model, &actor->model, color);
                LWMODEL_RenderAnimatedInstances__FP22LWMODEL_PackedInstanceiP12LWMODEL_FileP16LWMODEL_MaterialP15LWANIM_Instancei(
                    instance, 1, troupe->model, troupe->material, actor->animation, 0);
            }
        }
    }
    LWMODEL_RenderAnimatedInstancesEnd__FP12LWMODEL_FileP16LWMODEL_Material(troupe->model, troupe->material);
}
