/* ZillaBot_PostAnimCallback__FP4Moby -- 1756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the giant robot's animation: runs its effects, keeps the building it holds on its bone and, while it
 * is defeated, throws dust from every bone whose time in a table has passed, with sparks at one of them.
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

extern "C" {

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef struct AMtxQ { u128 r[4]; } AMtxQ;
typedef struct VEC3f { float x, y, z; } VEC3f;
typedef struct VEC4 { float x, y, z, w; } VEC4;

/* The one-byte result of the engine's tests, which comes back in a register of its own size. */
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

static __inline__ bool SameVec(const AVec3 *a, const AVec3 *b, float epsilon)
{
    return IsNear(a->x, b->x, epsilon).value && IsNear(a->y, b->y, epsilon).value && IsNear(a->z, b->z, epsilon).value;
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

/* Gives a scene node its scale. The retail code copies four components, although a scale has three. */
static __inline__ void SetScale(ApeObj *obj, const AVec3 *s)
{
    *(u128 *)&obj->scale = *(const u128 *)s;
    obj->scaled = !SameVec(&obj->scale, &_10AVec3Const$ONE, 0.00001f);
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

/* A matrix of the scene graph from a matrix of four full rows. The fourth components are not set. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Places a scene node by a matrix of full rows: the scale is taken out of the matrix and goes to the node's own
   scale. One class of nodes gets its scale back to one when the matrix has none. The retail code also copies the
   fourth components of the rows and of the scale, which are never set. */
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

/* Places a scene node that may be missing by a matrix of full rows. */
static __inline__ void PlaceObjKindOnRows(ApeObj *obj, const VEC4 *row)
{
    if (obj)
        PlaceKindOnRows(obj, row);
}

typedef struct Moby Moby;
typedef struct MobyClass MobyClass;

/* A game object; its first four rows are its matrix. */
struct Moby {
    VEC4 mtx[4];                    /* 0x00 */
    MobyClass *cls;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad47;
    void *owner;                    /* 0x48 */
    ApeObj *obj;                    /* 0x4C */
    struct MobyType *type;          /* 0x50 */
    void *params;                   /* 0x54 */
    void *content;                  /* 0x58 */
    unsigned uid;                   /* 0x5C */
    char pad60[4];
    int flags;                      /* 0x64 */
    unsigned color;                 /* 0x68 */
    unsigned tint;                  /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short texture;         /* 0x74 */
    char pad76;
    unsigned char updateDist;       /* 0x77 */
    char pad78[3];
    unsigned char group;            /* 0x7B */
};

typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;
typedef struct SparkConfig SparkConfig;

typedef struct ZillaBotContent {
    char pad000[0x94];
    VEC4 grip[4];                   /* 0x094 */
    char pad0D4[0xAC];
    Moby *building;                 /* 0x180 */
    char pad184[0x24];
    unsigned char holding;          /* 0x1A8 */
    char pad1A9[0xB];
    char effects[4];                /* 0x1B4 */
} ZillaBotContent;

typedef struct BoneTime { float time; unsigned bone; } BoneTime;

typedef struct SPARK_SphereSectionEmitter {
    VEC3f pos;                      /* 0x00 */
    float radius;                   /* 0x0C */
    float field_10;                 /* 0x10 */
    float minHeight;                /* 0x14 */
    float maxHeight;                /* 0x18 */
    float field_1C;                 /* 0x1C */
    const SparkConfig *config;      /* 0x20 */
} SPARK_SphereSectionEmitter;

extern const BoneTime D_L05_002390E0[9];
extern int D_L05_00203564;
extern int D_L05_00203558;
extern const GENPAR_UVColorRotVelGravConfig D_L05_002035D8;
extern const SparkConfig D_L05_002390B8;
extern unsigned g_frameCount;
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, VEC4 *out, unsigned bone, int a, int b);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3f *out, unsigned bone, int a, int b);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(VEC4 *out, const VEC4 *in);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(VEC4 *out, const VEC4 *a, const VEC4 *b);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(int system,
    const GENPAR_UVColorRotVelGravConfig *config, const VEC3f *volume, const VEC3f *velocity, int wanted, float time, float step);

extern void EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(int system, const SPARK_SphereSectionEmitter *emitter,
    int count, float first, float step);

static __inline__ Bool IsZero(const VEC4 *v, float epsilon)
{
    Bool zero;

    zero.value = __builtin_fabsf(v->x * v->x + v->y * v->y + v->z * v->z) <= epsilon;
    return zero;
}

static __inline__ void ScaleVec(VEC3f *out, const VEC4 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void CopyVec(VEC3f *out, const VEC3f *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ZillaBot_PostAnimCallback__FP4Moby(Moby *self)
{
    ZillaBotContent *content = (ZillaBotContent *)self->content;

    PostAnimCallback__21EffectCallbackManagerP4Moby(content->effects, self);
    if (content->holding) {
        Moby *building = content->building;
        VEC4 bone[4];

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, bone, 0x1F, 1, 0);
        if (IsZero(&content->grip[2], 0.00001f).value) {
            VEC4 inverse[4];

            VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(inverse, bone);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(content->grip, building->mtx, inverse);
            return;
        } else {
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(building->mtx, content->grip, bone);
            PlaceObjKindOnRows(content->building->obj, building->mtx);
        }
    }
    if (self->state == 12) {
        unsigned bones[9];
        unsigned count = 0;
        unsigned i, k;
        float time = MOBY_GetMobyAnimTime__FPC4Moby(self);

        for (k = 0; k < 9; k++) {
            if (time >= D_L05_002390E0[k].time)
                bones[count++] = D_L05_002390E0[k].bone;
        }
        if (count) {
            unsigned sparkling = g_frameCount % count;

            for (i = 0; i < count; i++) {
                VEC3f pos;
                VEC3f velocity;

                MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, bones[i], 1, 0);
                ScaleVec(&velocity, &self->mtx[0], -0.1f);
                GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC18GENPAR_PointVolumePC4VEC3iff(D_L05_00203564, &D_L05_002035D8, &pos, &velocity, 1, 0.0f, 0.0f);
                if (i == sparkling) {
                    SPARK_SphereSectionEmitter sparks;

                    sparks.config = &D_L05_002390B8;
                    CopyVec(&sparks.pos, &pos);
                    sparks.radius = 0.0f;
                    sparks.field_10 = 0.0f;
                    sparks.minHeight = 0.0f;
                    sparks.maxHeight = 1.0f;
                    sparks.field_1C = self->mtx[3].y;
                    EmitParticles__FiPC26SPARK_SphereSectionEmitteriff(D_L05_00203558, &sparks, 5, 0.0f, 0.0f);
                }
            }
        }
    }
}

}
