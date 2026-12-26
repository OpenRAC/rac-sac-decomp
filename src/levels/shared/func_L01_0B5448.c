/* func_L01_0B5448 -- 1908 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every piece of a shrapnel troupe: ages it, runs its ball physics and spin,
 * lets a piece that rests sink into the ground, and places its render object. A piece
 * that is too old or has sunk out of sight is removed and the last one takes its slot.
 * The surface information that the simulation fills in is not read.
 * The retail code also calls the bounding sphere function once without using its result.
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

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct BALLPHYSICS_Dispatcher BALLPHYSICS_Dispatcher;

typedef struct BALLPHYSICS_Config {
    float gravity;                  /* 0x00 */
    float spinDamping;              /* 0x04 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;            /* 0x00 */
    char pad_01[3];
    VEC3 velocity;                  /* 0x04 */
    VEC3 axis;                      /* 0x10 */
    float sine;                     /* 0x1C */
    float cosine;                   /* 0x20 */
    char pad_24[0x10];
    float groundTimer;              /* 0x34 */
} BALLPHYSICS_Body;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct LWSHRAPNEL_Form {
    char model[0x18];               /* 0x00 */
    float radius;                   /* 0x18 */
    char pad_1C[0x18];
} LWSHRAPNEL_Form;

typedef struct LWSHRAPNEL_Actor {
    MATRIX43 matrix;                /* 0x00 */
    BALLPHYSICS_Body body;          /* 0x30 */
    float age;                      /* 0x68 */
    float scale;                    /* 0x6C */
    float fade;                     /* 0x70 */
    float sinkTime;                 /* 0x74 */
    float restHeight;               /* 0x78 */
    int form;                       /* 0x7C */
    ApeObj *object;                 /* 0x80 */
} LWSHRAPNEL_Actor;

typedef struct LWSHRAPNEL_Config {
    float life;                     /* 0x00 */
    char pad_04[0x18];
    float sinkDelay;                /* 0x1C */
    float sinkGravity;              /* 0x20 */
    char pad_24[4];
    BALLPHYSICS_Config physics;     /* 0x28 */
} LWSHRAPNEL_Config;

struct LWSHRAPNEL_Troupe;

typedef struct LWSHRAPNEL_VTable {
    void (*onBounce)(struct LWSHRAPNEL_Troupe *troupe, const VEC3 *pos, const VEC3 *velocity);
} LWSHRAPNEL_VTable;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;       /* 0x00 */
    char pad_04[8];
    LWSHRAPNEL_Actor *actors;       /* 0x0C */
    int count;                      /* 0x10 */
} ACTOR_Block;

typedef struct LWSHRAPNEL_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;            /* 0x08 */
    char pad_0C[0x10];
    const LWSHRAPNEL_Config *config;    /* 0x1C */
    const LWSHRAPNEL_Form *forms;   /* 0x20 */
    const LWSHRAPNEL_VTable *vtable;    /* 0x24 */
} LWSHRAPNEL_Troupe;

extern BALLPHYSICS_Dispatcher g_lwshrapnel;
extern float sqrtf(float x);
extern void func_L01_0B5400(LWSHRAPNEL_Actor *actor);
extern const Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *model, const ApeGeomDef *def);

extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out, const MATRIX3 *m, int op,
    float x, float y, float z, float s, float c);

extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos, CollSurfaceInfo *surface,
    const BALLPHYSICS_Config *config, float radius, float timeLeft);

static __inline__ unsigned char IsBouncing(const BALLPHYSICS_Body *body)
{
    Bool b;

    b.value = (body->flags & 0x15) == 0x10 && body->groundTimer <= 1.0f;
    return b.value;
}

/* Turns the rotation back towards none and makes the pair a unit vector again. */
static __inline__ void DampSpin(LWSHRAPNEL_Actor *actor, const BALLPHYSICS_Config *config)
{
    float c = actor->body.cosine * config->spinDamping + (1.0f - config->spinDamping);
    float s = actor->body.sine * config->spinDamping;
    float scale = 1.0f / sqrtf(c * c + s * s);

    actor->body.cosine = c * scale;
    actor->body.sine = s * scale;
}

/* Moves a body that flies, and only slows the spin of one that rests. */
static __inline__ void UpdateBody(LWSHRAPNEL_Actor *actor, BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos,
                                  const BALLPHYSICS_Config *config, float radius, float timeLeft)
{
    if (actor->body.flags & 4) {
        DampSpin(actor, config);
    } else {
        CollSurfaceInfo surface;

        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, pos, &surface, config, radius, timeLeft);
    }
}

static __inline__ void RotateAroundAxis(MATRIX3 *matrix, const VEC3 *axis, float sine, float cosine)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(matrix, matrix, 0, axis->x, axis->y, axis->z, sine,
        cosine);
}

void func_L01_0B5448(LWSHRAPNEL_Troupe *troupe)
{
    const LWSHRAPNEL_Config *config = troupe->config;
    void (*onBounce)(LWSHRAPNEL_Troupe *troupe, const VEC3 *pos, const VEC3 *velocity) = troupe->vtable->onBounce;
    float life = config->life;
    ACTOR_Block *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        LWSHRAPNEL_Actor *actor = block->actors;
        LWSHRAPNEL_Actor *end = actor + block->count;

        do {
            const LWSHRAPNEL_Form *form;
            float radius;
            float age;
            float fade;
            BALLPHYSICS_Body *body;

            age = actor->age + 1.0f;
            if (age > life)
                goto remove;
            actor->age = age;
            fade = actor->fade - 1.0f;
            if (fade < 0.0f)
                goto remove;
            actor->fade = fade;

            body = &actor->body;
            if (onBounce != 0 && IsBouncing(&actor->body))
                onBounce(troupe, &actor->matrix.row[3], &actor->body.velocity);

            form = &troupe->forms[actor->form];
            radius = form->radius * actor->scale;
            UpdateBody(actor, body, &g_lwshrapnel, &actor->matrix.row[3], &config->physics, radius,
                config->life - actor->age);
            RotateAroundAxis((MATRIX3 *)&actor->matrix, &actor->body.axis, body->sine, body->cosine);

            if (actor->body.flags & 4) {
                float time;

                if (actor->sinkTime == 1e30f) {
                    actor->sinkTime = -config->sinkDelay;
                    LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(form->model, 0);
                    actor->restHeight = actor->matrix.row[3].y;
                }
                time = actor->sinkTime + 1.0f;
                if (time > 0.0f) {
                    float offset = config->sinkGravity * 0.5f * time * time;
                    const Sphere *sphere = LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(form->model, 0);

                    if (offset < -(radius + actor->scale * (sphere->radius * 2.0f + 1.0f)))
                        goto remove;
                    actor->matrix.row[3].y = actor->restHeight + offset;
                }
                actor->sinkTime = time;
            }
            SetObjectMatrix43(actor->object, &actor->matrix);
            actor++;
            continue;

remove:
            func_L01_0B5400(actor);
            *actor = *--end;
        } while (actor != end);
        block->count = end - block->actors;
    }
}
