/* GCS_PlayerMissileActorRender__FP12ACTOR_Troupe -- 1588 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the player's missiles: places the render object of each one at a fixed
 * size, shown only while its bounding sphere is in view, then packs an instance
 * for each visible missile and renders the packed instances together.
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

static __inline__ void SetAll(AVec3 *v, float s)
{
    v->v.x = s;
    v->v.y = s;
    v->v.z = s;
}

typedef struct Sphere {
    VEC3 center;                        /* 0x00 */
    float radius;                       /* 0x0C */
} Sphere;

typedef struct Missile {
    MATRIX43 matrix;                    /* 0x00 */
    char pad_30[0x58];
    ApeObj *object;                     /* 0x88 */
} Missile;

typedef struct MissileBlock {
    struct MissileBlock *next;          /* 0x00 */
    char pad_04[8];
    Missile *missiles;                  /* 0x0C */
    int count;                          /* 0x10 */
} MissileBlock;

typedef struct Settings {
    char pad_00[0xC];
    float radius;                       /* 0x0C */
    float radiusScale;                  /* 0x10 */
} Settings;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    MissileBlock *blocks;               /* 0x08 */
    char pad_0C[0x10];
    void *model;                        /* 0x1C */
    char material[4];                   /* 0x20 */
    Settings *settings;                 /* 0x24 */
    char pad_28[4];
    float scale;                        /* 0x2C */
} ACTOR_Troupe;

typedef struct UberBOG {
    unsigned int color;                 /* 0x00 */
} UberBOG;

extern UberBOG *G_UberBOG;
extern float D_L24_00226B18;
extern const Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *model, const void *geom);
extern char *LWMODEL_GetInstanceBuffer__Fv(void);
extern int LWMODEL_GetInstanceSpace__Fv(void);
extern void SetVisible__6ApeObjbT1(ApeObj *object, int visible, int children);
extern int DISPLAY_IsSphereVisible__FPC6Sphere(const Sphere *sphere);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(char *out, const void *model, const MATRIX43 *mtx, unsigned int color);
extern void LWMODEL_PushInstances__Fi(int count);
extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(int stage, char *instances, int count, const void *model, const void *material, int a, int b);

static __inline__ void SetSize(Missile *missile, float s)
{
    AVec3 scale;

    SetAll(&scale, s);
    SetScale(missile->object, &scale);
}

static __inline__ void ScaleMatrix(MATRIX43 *out, const MATRIX43 *in, float s)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, s, s, s);
}

void GCS_PlayerMissileActorRender__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    Sphere bounds;
    const void *model = self->model;
    const void *material = self->material;
    const Sphere *sphere = LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(model, 0);
    float scale = self->scale;
    unsigned int color;
    char *first;
    char *end;
    char *inst;
    MissileBlock *block;
    int count;

    bounds.radius = self->settings->radius * self->settings->radiusScale;
    color = G_UberBOG->color;
    first = LWMODEL_GetInstanceBuffer__Fv();
    end = first + LWMODEL_GetInstanceSpace__Fv();
    inst = first;
    if (inst < end) {
        for (block = self->blocks; block != 0; block = block->next) {
            Missile *missile = block->missiles;
            Missile *last = missile + block->count;

            for (; missile != last; missile++) {
                MATRIX43 mtx;

                ScaleMatrix(&mtx, &missile->matrix, scale);
                VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&bounds.center, &mtx, &sphere->center);
                if (missile->object != 0) {
                    SetVisible__6ApeObjbT1(missile->object, DISPLAY_IsSphereVisible__FPC6Sphere(&bounds), 0);
                    SetObjectMatrix43(missile->object, &missile->matrix);
                    SetSize(missile, D_L24_00226B18);
                }
                if (DISPLAY_IsSphereVisible__FPC6Sphere(&bounds)) {
                    LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(inst, model, &mtx, color);
                    inst++;
                    if (inst == end)
                        break;
                }
            }
        }
        count = inst - first;
        LWMODEL_PushInstances__Fi(count);
        if (count > 0)
            LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(0, first, count, model, material, 0, 0);
    }
}
