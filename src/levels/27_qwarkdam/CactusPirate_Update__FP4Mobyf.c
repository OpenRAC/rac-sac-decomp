/* CactusPirate_Update__FP4Mobyf -- 1720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a cactus pirate: in mode 3 its own size is taken out of its matrix while its state machine
 * runs, then put back. Its render object is then placed at twice its size. The fourth components of
 * the matrix rows and of the computed scales copied to the render object are never set, as in the
 * retail code.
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
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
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

static __inline__ void SetAll(AVec3 *v, float s)
{
    v->v.x = s;
    v->v.y = s;
    v->v.z = s;
}

struct Moby;
typedef void (*MobyCallback)(struct Moby *self);

typedef struct MobyAnim {
    char pad_00[0xB0];
    MobyCallback postAnim;              /* 0xB0 */
    MobyCallback modifyJoints;          /* 0xB4 */
} MobyAnim;

typedef struct ControllerMoby ControllerMoby;

typedef struct PirateParams {
    char navigate[0x31];                /* 0x00 */
    unsigned char navigateMode;         /* 0x31 */
    char pad_32[2];
    ControllerMoby *controller;         /* 0x34 */
    void *target;                       /* 0x38 */
    struct Moby *wave;                  /* 0x3C */
    char pad_40[8];
    unsigned char noWave;               /* 0x48 */
} PirateParams;

struct PirateData;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[5];
    unsigned char mode;                 /* 0x45 */
    char pad_46;
    unsigned char updateDistance;       /* 0x47 */
    MobyAnim *anim;                     /* 0x48 */
    ApeObj *object;                     /* 0x4C */
    char pad_50[4];
    PirateParams *params;               /* 0x54 */
    struct PirateData *data;            /* 0x58 */
    int door;                           /* 0x5C */
    char pad_60[4];
    unsigned int flags;                 /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;           /* 0x74 */
    char pad_76[2];
    unsigned int unk_78 : 16;           /* 0x78 */
    unsigned int navigateKind : 4;
    unsigned int unk_7A : 12;
} Moby;

/* A moving object's entry in the world grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[8];
    unsigned short attributes;          /* 0x0C */
    unsigned char kind;                 /* 0x0E */
    unsigned char grid;                 /* 0x0F */
    const Moby *owner;                  /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *owner;                        /* 0x10 */
} StateMachine;

/* One behaviour of an enemy. */
typedef struct State {
    int unk_00;                         /* 0x00 */
    int unk_04;                         /* 0x04 */
    const void *vtable;                 /* 0x08 */
} State;

typedef struct ReallyBasicGetHit {
    State state;                        /* 0x00 */
    const void *config;                 /* 0x0C */
    State *next;                        /* 0x10 */
} ReallyBasicGetHit;

typedef struct PirateData {
    float health;                       /* 0x000 */
    const void *vtable;                 /* 0x004 */
    WorldGridTransientLink link;        /* 0x008 */
    int navUserData;                    /* 0x020 */
    StateMachine machine;               /* 0x024 */
    State enter;                        /* 0x038 */
    State chase;                        /* 0x044 */
    char pad_50[4];
    ReallyBasicGetHit getHit;           /* 0x054 */
    State shootWall;                    /* 0x068 */
    char pad_74[4];
    State shootTarget;                  /* 0x078 */
    char pad_84[8];
    State grow;                         /* 0x08C */
    char pad_98[8];
    State dial;                         /* 0x0A0 */
    State knockback;                    /* 0x0AC */
    char pad_B8[0x3C];
    State charge;                       /* 0x0F4 */
    VEC3 spawnPos;                      /* 0x100 */
    unsigned int slot;                  /* 0x10C */
    char pad_110[4];
    float size;                         /* 0x114 */
    int unk_118;                        /* 0x118 */
    unsigned char side;                 /* 0x11C */
    char pad_11D[3];
    void *effects;                      /* 0x120 */
    char transient[4];                  /* 0x124 */
} PirateData;

extern void Update__12StateMachinef(StateMachine *self, float dt);

static __inline__ void ScaleRow(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void ScaleAxes(MATRIX4 *m, float s)
{
    ScaleRow(&m->row[0], s);
    ScaleRow(&m->row[1], s);
    ScaleRow(&m->row[2], s);
}

static __inline__ void SetSize(ApeObj *object, float s)
{
    AVec3 scale;

    SetAll(&scale, s);
    SetScale(object, &scale);
}

void CactusPirate_Update__FP4Mobyf(Moby *self, float dt)
{
    PirateData *data = self->data;

    if (self->mode == 3)
        ScaleAxes(&self->matrix, 1.0f / data->size);
    Update__12StateMachinef(&data->machine, dt);
    if (self->mode == 3)
        ScaleAxes(&self->matrix, data->size);
    if (self->object != 0) {
        SetObjectMatrix(self->object, &self->matrix);
        SetSize(self->object, data->size * 2.0f);
    }
}
