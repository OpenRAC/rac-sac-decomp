/* RoboRatchet_PostAnimCallback__FP4Moby -- 1392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the animation of Robo Ratchet: updates its states and effects, holds the carried
 * moby at the hand, and keeps Klunk's target position up to date.
 */

/* Vector, matrix and object types, and the placement of an object by a world matrix. */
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

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 29;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ AVec3 *Row(const AMtx *self, int i)
{
    return (AVec3 *)&self->row[i];
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void SetFrom(AVec3 *out, const VEC4 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix(AMtx *out, const MATRIX4 *in)
{
    SetFrom(Row(out, 0), &in->row[0]);
    SetFrom(Row(out, 1), &in->row[1]);
    SetFrom(Row(out, 2), &in->row[2]);
    SetFrom(Row(out, 3), &in->row[3]);
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const AVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const AMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

/* Splits the length of the axes from the matrix: the object keeps the two apart. */
static __inline__ void PlaceObject(ApeObj *self, const MATRIX4 *world)
{
    AVec3 scale;
    AMtx matrix;
    AMtx copy;
    int scaled = 0;

    SetMatrix(&copy, world);
    CopyMatrix(&matrix, &copy);
    scale.v.x = Dot(Row(&matrix, 0), Row(&matrix, 0));
    scale.v.y = Dot(Row(&matrix, 1), Row(&matrix, 1));
    scale.v.z = Dot(Row(&matrix, 2), Row(&matrix, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Unit(Row(&matrix, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Unit(Row(&matrix, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Unit(Row(&matrix, 2));
    }
    if (scaled) {
        SetScale(self, &scale);
    } else if (self->def->kind == 0x6B11F90E) {
        SetScale(self, &_10AVec3Const$ONE);
    }
    SetObjectMatrix(self, &matrix);
}

typedef struct Skeleton {
    char pad_00[0x28];
    unsigned long unk_28 : 56;      /* 0x28 */
    unsigned long dirty : 1;
    unsigned long unk_2F : 7;
} Skeleton;

typedef struct VtEntry {
    short delta;
    short index;
    Skeleton *(*fn)(void *self);
} VtEntry;

typedef struct Vtable {
    VtEntry entries[8];
} Vtable;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[8];
    ApeObj *object;                 /* 0x4C */
    int unk_50;                     /* 0x50 */
    struct RoboRatchetParams *params; /* 0x54 */
    struct RoboRatchet *vars;       /* 0x58 */
} Moby;

typedef struct RoboRatchetParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
} RoboRatchetParams;

typedef struct RoboRatchet {
    char pad_00[0x44];
    char states[0xB4];              /* 0x44 */
    Moby *carried;                  /* 0xF8 */
    unsigned char suitActive;       /* 0xFC */
    unsigned char suitActivating;   /* 0xFD */
    char pad_FE[0xA];
    char effects[4];                /* 0x108 */
} RoboRatchet;

extern void PostAnimCallback__12StateMachineP4Moby(void *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);
extern void Sync__6ApeObjbT1(ApeObj *self, int a, int b);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int scaled, int unit);
extern void FinalBossFightController_SetupKlunkDesiredPosition__FP4Moby(Moby *moby);

static __inline__ Skeleton *GetSkeleton(ApeObj *object)
{
    Vtable *vtable = object->vtable;

    return vtable->entries[7].fn((char *)object + vtable->entries[7].delta);
}

static __inline__ void SyncBones(Moby *moby)
{
    if (moby->object != 0) {
        Dirty__6ApeObj(moby->object);
        GetSkeleton(moby->object)->dirty = 1;
        Sync__6ApeObjbT1(moby->object, 0, 1);
    }
}

static __inline__ void PlaceMoby(Moby *moby)
{
    if (moby != 0 && moby->object != 0) {
        PlaceObject(moby->object, &moby->mat);
    }
}

static __inline__ int IsSuitActive(const RoboRatchet *v) { return v->suitActive; }
static __inline__ int IsSuitActivating(const RoboRatchet *v) { return v->suitActivating; }

void RoboRatchet_PostAnimCallback__FP4Moby(Moby *moby)
{
    RoboRatchet *vars = moby->vars;

    PostAnimCallback__12StateMachineP4Moby(vars->states, moby);
    PostAnimCallback__21EffectCallbackManagerP4Moby(vars->effects, moby);
    if (vars->carried != 0 && vars->carried->type->id == 0x6086A9FD) {
        SyncBones(moby);
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &vars->carried->mat, 0x21, 0, 0);
        PlaceMoby(vars->carried);
    }
    if (IsSuitActive(vars) || IsSuitActivating(vars)) {
        FinalBossFightController_SetupKlunkDesiredPosition__FP4Moby(moby->params->controller);
    }
}
