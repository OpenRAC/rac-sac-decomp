/* QWARK_GetHeroJoints__FP4Moby -- 1580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After Qwark's animation: reads the joints of both legs, runs the callbacks of his two state machines,
 * places the model of what he holds, then updates his effects and the position of one bone.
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
typedef struct VEC4 { float x, y, z, w; } VEC4;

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

static __inline__ void PutPos(AVec3 *d, const VEC4 *s)
{
    SetXyz(d, s->x, s->y, s->z);
}

/* The same from a matrix of four full rows. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* As PlaceOnPacked, from a matrix of full rows; one class of nodes also gets its scale back to one. */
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

/* A game object; its first four rows are its matrix. */
typedef struct Moby {
    VEC4 mtx[4];                    /* 0x00 */
    struct MobyClass *cls;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    char pad46[2];
    void *owner;                    /* 0x48 */
    ApeObj *obj;                    /* 0x4C */
    struct MobyType *type;          /* 0x50 */
    void *params;                   /* 0x54 */
    void *content;                  /* 0x58 */
    char pad5C[8];
    unsigned flags;                 /* 0x64 */
    unsigned color;                 /* 0x68 */
    char pad6C[4];
    float timer;                    /* 0x70 */
    char pad74[3];
    unsigned char updateDist;       /* 0x77 */
    char pad78[3];
    unsigned char group;            /* 0x7B */
} Moby;

typedef struct IKLEG_State { char pad00[0x18C]; } IKLEG_State;
typedef struct StateMachine { char pad00[0x100]; } StateMachine;
typedef struct EffectCallbackManager { char pad00[0x208]; } EffectCallbackManager;

typedef struct QwarkHero {
    VEC4 mtx[4];                    /* 0x000 */
    char pad040[0x260];
    float scale;                    /* 0x2A0 */
    char pad2A4[0xA0];
    int mode;                       /* 0x344 */
    char pad348[0x6C];
    Moby *held;                     /* 0x3B4 */
    char pad3B8[0x1B8];
    EffectCallbackManager effects;  /* 0x570 */
    IKLEG_State leftLeg;            /* 0x778 */
    IKLEG_State rightLeg;           /* 0x904 */
    unsigned char jointsRead;       /* 0xA90 */
    char padA91[0x27];
    StateMachine moves;             /* 0xAB8 */
    VEC3f bonePos;                  /* 0xBB8 */
    char padBC4[0x7C];
    StateMachine actions;           /* 0xC40 */
} QwarkHero;

typedef struct QwarkOwner { char pad00[0xB8]; QwarkHero *hero; } QwarkOwner;
extern void IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f(IKLEG_State *leg, Moby *moby, float a, VEC4 *mtx, float scale);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern void MOBY_GetBoneLocalPos__FPC4MobyP4VEC3Ui(const Moby *moby, VEC3f *out, unsigned bone);

void QWARK_GetHeroJoints__FP4Moby(Moby *self)
{
    QwarkHero *hero = ((QwarkOwner *)self->owner)->hero;

    IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f(&hero->leftLeg, self, 1.0f, hero->mtx, hero->scale);
    IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f(&hero->rightLeg, self, 1.0f, hero->mtx, hero->scale);
    hero->jointsRead = 1;
    PostAnimCallback__12StateMachineP4Moby(&hero->moves, self);
    PostAnimCallback__12StateMachineP4Moby(&hero->actions, self);
    if (hero->held) {
        PlaceObjKindOnRows(hero->held->obj, hero->held->mtx);
        if (hero->mode == 0x13) {
            AVec3 half;

            SetXyz(&half, 0.5f, 0.5f, 0.5f);
            SetScale(hero->held->obj, &half);
        }
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&hero->effects, self);
    MOBY_GetBoneLocalPos__FPC4MobyP4VEC3Ui(self, &hero->bonePos, 0x2E);
}
