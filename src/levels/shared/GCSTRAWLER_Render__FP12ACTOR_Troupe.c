/* GCSTRAWLER_Render__FP12ACTOR_Troupe -- 1448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the trawlers of the troupe: gives the model of each its matrix, then draws the visible ones
 * in the scene colour scaled with their own shade.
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

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

/* Three axes and a position, without padding. */
typedef struct MATRIX43 {
    VEC3 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long long flags;       /* 0xA0 */
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ Bool8 IsNear(float a, float b, float tolerance)
{
    Bool8 near;

    near.value = EeAbs(a - b) < tolerance;
    return near;
}

static __inline__ Bool8 AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value
        && IsNear(a->v.z, b->v.z, tolerance).value;
    return near;
}

static __inline__ void SetFlag(unsigned long long *flags, int bit, unsigned long long on)
{
    unsigned long long old = *flags;

    *flags = (old & ~(1ULL << bit)) | on << bit;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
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

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *mtx)
{
    CopyMatrix(&object->mtx, mtx);
    Dirty__6ApeObj(object);
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const VEC3 *row)
{
    AVec3_Set(v, row->x, row->y, row->z);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i];
}

/* A plain matrix as an aligned one. */
static __inline__ void AMtx_FromMatrix43(AMtx *m, const MATRIX43 *src)
{
    AVec3_FromRow(Row(m, 0), &src->row[0]);
    AVec3_FromRow(Row(m, 1), &src->row[1]);
    AVec3_FromRow(Row(m, 2), &src->row[2]);
    AVec3_FromRow(Row(m, 3), &src->pos);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* Gives the model the matrix, its scale kept apart from its axes when it has one. */
static __inline__ void Object_SetScaledMatrix43(ApeObj *object, const MATRIX43 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix43(&tmp, src);
    CopyMatrix(&m, &tmp);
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
    if (scaled)
        Object_SetScale(object, &scale);
    Object_SetMatrix(object, &m);
}

typedef struct Actor {
    struct Actor *next;                     /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[2];
    unsigned char visible;                  /* 0x00A */
    char pad_00B[0x101];
    MATRIX43 matrix;                        /* 0x10C */
    MATRIX43 modelMatrix;                   /* 0x13C */
    char pad_16C[0x134];
    float scale;                            /* 0x2A0 */
    char pad_2A4[0xC];
    float shade;                            /* 0x2B0 */
    char pad_2B4[0x98];
    struct LWANIM_Instance *anim;           /* 0x34C */
    char pad_350[0x190];
    ApeObj *object;                         /* 0x4E0 */
} Actor;

typedef struct ActorList {
    Actor *first;                           /* 0x00 */
} ActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    ActorList *actors;                      /* 0x0C */
} ActorBlock;

typedef struct LWMODEL_Material {
    int handle;                             /* 0x00 */
} LWMODEL_Material;

typedef struct LWMODEL_File {
    char pad_00[0x1C];
} LWMODEL_File;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
    char pad_0C[0x10];
    LWMODEL_Material material;              /* 0x1C */
    LWMODEL_File model;                     /* 0x20 */
} ACTOR_Troupe;

extern unsigned int *G_UberBOG;

extern void LWMODEL_RenderAnimatedInstancesBegin__FP12LWMODEL_FileP16LWMODEL_Material(
    LWMODEL_File *model, LWMODEL_Material *material);

extern unsigned char DISPLAY_IsShellVisible__FPC4VEC3ff(const VEC3 *pos, float inner, float outer);
extern struct LWMODEL_PackedInstance *LWMODEL_AllocInstances__FUi(unsigned int count);

extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
    struct LWMODEL_PackedInstance *instance, const LWMODEL_File *model, const MATRIX43 *matrix,
    unsigned int colour);

extern void LWMODEL_RenderAnimatedInstances__FP22LWMODEL_PackedInstanceiP12LWMODEL_FileP16LWMODEL_MaterialP15LWANIM_Instancei(
    struct LWMODEL_PackedInstance *instances, int count, LWMODEL_File *model,
    LWMODEL_Material *material, struct LWANIM_Instance *anim, int flags);

extern void LWMODEL_RenderAnimatedInstancesEnd__FP12LWMODEL_FileP16LWMODEL_Material(
    LWMODEL_File *model, LWMODEL_Material *material);

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ void UpdateObject(Actor *actor)
{
    const MATRIX43 *matrix = &actor->matrix;
    ApeObj *object = actor->object;

    if (object != 0)
        Object_SetScaledMatrix43(object, matrix);
}

void GCSTRAWLER_Render__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    unsigned int scene = *G_UberBOG;
    float red = (int)(scene & 0xFF) - 255;
    float green = (scene >> 8) & 0xFF;
    float blue = (scene >> 16) & 0xFF;
    ActorBlock *block;
    Actor *actor;

    LWMODEL_RenderAnimatedInstancesBegin__FP12LWMODEL_FileP16LWMODEL_Material(
        &troupe->model, &troupe->material);
    for (block = troupe->blocks; block != 0; block = block->next) {
        for (actor = block->actors->first; actor != 0; actor = actor->next) {
            if (actor->object != 0) {
                SetVisible__6ApeObjbT1(actor->object, 1, 0);
                UpdateObject(actor);
            }
            actor->visible = DISPLAY_IsShellVisible__FPC4VEC3ff(&actor->matrix.pos,
                actor->scale * 4.5f, actor->scale * 10.0f);
            if (actor->visible & 1) {
                int green8 = green * actor->shade;
                int blue8 = blue * actor->shade;
                int red8 = red * actor->shade + 255.0f;
                unsigned int opaqueGreen = (green8 << 8) | 0xFF000000;
                unsigned int colour = (blue8 << 16) | opaqueGreen | red8;
                struct LWMODEL_PackedInstance *instance = LWMODEL_AllocInstances__FUi(1);

                LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
                    instance, &troupe->model, &actor->modelMatrix, colour);
                LWMODEL_RenderAnimatedInstances__FP22LWMODEL_PackedInstanceiP12LWMODEL_FileP16LWMODEL_MaterialP15LWANIM_Instancei(
                    instance, 1, &troupe->model, &troupe->material, actor->anim, 0);
            }
        }
    }
    LWMODEL_RenderAnimatedInstancesEnd__FP12LWMODEL_FileP16LWMODEL_Material(
        &troupe->model, &troupe->material);
}
