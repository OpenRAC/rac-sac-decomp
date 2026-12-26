/* SpikeActor_Set__FP10SpikeActorP9BaseActorP4VEC3fb -- 3148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plants a spike and its base on the ground below a point, which is moved down to the ground:
 * both stand along the normal of the ground, turned at random around it, and get the same random
 * size; the spike is also made one and a half times longer along the normal. Its lowered and
 * raised places are kept for the moves. Returns 0 when there is no ground. As in the retail code,
 * the fourth components of the matrix rows and of the scales copied to the two models are never
 * set.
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
    unsigned long long unk_A0_35 : 6;
    unsigned long long opacity : 8;
    unsigned long long unk_A0_49 : 15;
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

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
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

/* Places an object by a matrix of four plain vectors: the scale is taken out of the matrix and goes to the
   object's own scale. */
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

typedef struct CollSurfaceInfo {
    VEC3 normal;                        /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

typedef struct BaseActor {
    MATRIX43 matrix;                    /* 0x00 */
    ApeObj *object;                     /* 0x30 */
} BaseActor;

typedef struct SpikeActor {
    MATRIX43 matrix;                    /* 0x00 */
    float speed;                        /* 0x30 */
    float progress;                     /* 0x34 */
    VEC3 lowered;                       /* 0x38 */
    VEC3 raised;                        /* 0x44 */
    ApeObj *object;                     /* 0x50 */
} SpikeActor;

extern int D_L23_00340D18[];
extern int D_L23_00340D30[];
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *surface, const VEC3 *start, float length, int a, int b);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *file, int part);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

/* Random value between low and high. */
static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return RandomUnit() * range + low;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float s)
{
    out->x = base->x + direction->x * s;
    out->y = base->y + direction->y * s;
    out->z = base->z + direction->z * s;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize3(VEC3 *out, const VEC3 *v)
{
    float lengthSq = LengthSq(v);
    float length;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        length = sqrtf(lengthSq);
        Scale(out, v, 1.0f / length);
    }
}

/* A copy of a matrix with its three axes scaled. */
static __inline__ void SetScaled(MATRIX43 *m, const MATRIX43 *from, float s)
{
    *m = *from;
    Scale(&m->row[0], &m->row[0], s);
    Scale(&m->row[1], &m->row[1], s);
    Scale(&m->row[2], &m->row[2], s);
}

int SpikeActor_Set__FP10SpikeActorP9BaseActorP4VEC3fb(SpikeActor *self, BaseActor *base, VEC3 *position, float scale, int raised)
{
    CollSurfaceInfo surface;
    MATRIX43 m;
    float distance;
    float angle;
    float size;
    VEC3 *normal;

    if (!MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &surface, position, 30.0f, 0x228, 0x200))
        return 0;
    position->y -= distance;
    normal = &surface.normal;
    angle = RandomUnit() * 2.0f * 3.1415927f;
    m.row[2].x = cosf(angle);
    m.row[2].z = sinf(angle);
    m.row[2].y = 0.0f;
    CopyVec(&m.row[1], normal);
    Cross(&m.row[0], normal, &m.row[2]);
    Normalize3(&m.row[0], &m.row[0]);
    Cross(&m.row[2], &m.row[0], normal);
    Normalize3(&m.row[2], &m.row[2]);
    CopyVec(&m.row[3], position);
    size = scale * RandomFloat(0.8f, 1.0f);

    SetScaled(&self->matrix, &m, LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L23_00340D18, 0) * size);
    Scale(&self->matrix.row[1], &self->matrix.row[1], 1.5f);
    if (!raised)
        AddScaled(&self->matrix.row[3], &self->matrix.row[3], normal, size * -7.76954f * 1.5f);
    AddScaled(&self->lowered, position, normal, size * -7.76954f * 1.5f);
    CopyVec(&self->raised, position);

    SetScaled(&base->matrix, &m, LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L23_00340D30, 0) * size);
    SetObjectMatrix43(self->object, &self->matrix);
    SetObjectMatrix43(base->object, &base->matrix);
    return 1;
}
