/* GCSASTEROID_ActorRender__FP12ACTOR_Troupe -- 1756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the asteroids of a troupe: gives the object of each asteroid its matrix, hides the ones that
 * are too far away, fades the far ones out, packs one instance for every visible asteroid, as far as
 * the instance buffer has room, and submits them together.
 *
 * The retail code also tests the object of an asteroid again for its bounding sphere, copies the
 * fourth component of the four rows of the object matrix without setting it, and stores two more
 * copies of the size of the bounding box that nothing reads. That the note about the scale of
 * a matrix is cleared again at the end is ours: nothing reads it there and no instruction is left of
 * it, but without it two saved registers are exchanged.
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

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem {
    vfreg v;
} VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef union PVec3 {
    u128 q;
    VEC3 v;
} PVec3;

typedef struct PMtx {
    PVec3 row[4];                   /* 0x00 */
} PMtx;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    PMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    PVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
} ApeObj;

extern const PVec3 _10AVec3Const$ONE;
extern PVec3 *__aml__5AVec3f(PVec3 *self, float scale);
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ PVec3 *Row(const PMtx *self, int i)
{
    return (PVec3 *)&self->row[i];
}

static __inline__ void SetVector(PVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void CopyMatrix(PMtx *out, const PMtx *in)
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

static __inline__ float Dot(const PVec3 *a, const PVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(PVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* A flag kept in one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const PVec3 *a, const PVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const PVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const PMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

static __inline__ void SetFrom3(PVec3 *out, const VEC3 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix43(PMtx *out, const MATRIX43 *in)
{
    SetFrom3(Row(out, 0), &in->row[0]);
    SetFrom3(Row(out, 1), &in->row[1]);
    SetFrom3(Row(out, 2), &in->row[2]);
    SetFrom3(Row(out, 3), &in->row[3]);
}

/* Places a render object by a matrix whose axes may carry a scale. */
static __inline__ void PlaceObject43(ApeObj *self, const MATRIX43 *world)
{
    PVec3 scale;
    PMtx matrix;
    PMtx copy;
    int scaled = 0;

    SetMatrix43(&copy, world);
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
    }
    SetObjectMatrix(self, &matrix);
    scaled = 0;
}

typedef struct ApeAABox {
    AVec3 lo;                       /* 0x00 */
    AVec3 hi;                       /* 0x10 */
} ApeAABox;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct AsteroidShape {
    char pad_00[0x4C];
    float scale;                    /* 0x4C */
} AsteroidShape;

typedef struct AsteroidActor {
    MATRIX43 mtx;                   /* 0x00 */
    char pad_30[0xC];
    const AsteroidShape *shape;     /* 0x3C */
    float time;                     /* 0x40 */
    char pad_44[0x10];
    ApeObj *object;                 /* 0x54 */
} AsteroidActor;

typedef struct ActorBlock {
    struct ActorBlock *next;        /* 0x00 */
    char pad_04[8];
    AsteroidActor *actors;          /* 0x0C */
    int count;                      /* 0x10 */
} ActorBlock;

typedef struct ACTOR_Troupe {
    char pad_00[0x08];
    ActorBlock *blocks;             /* 0x08 */
    char pad_0C[0x14];
    char model[0x14];               /* 0x20 */
    char material[4];               /* 0x34 */
} ACTOR_Troupe;

typedef struct UberBOG {
    unsigned int color;             /* 0x00 */
} UberBOG;

typedef struct CurveTime {
    int curve[3];                   /* 0x00 */
    int interpolator[1];            /* 0x0C */
} CurveTime;

extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recursive);
extern UberBOG *G_UberBOG;
extern CurveTime D_L24_0035EE7C;
extern float g_tweak_gcsworld_fog_farDist;
extern const AVec3 _10AVec3Const$ZERO;
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern float GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(const void *curve, const void *interpolator);
extern float GCSWORLD_GetCameraFarDistance__Fv(void);
extern char *LWMODEL_GetInstanceBuffer__Fv(void);
extern int LWMODEL_GetInstanceSpace__Fv(void);
extern float sqrtf(float x);
extern int DISPLAY_IsSphereVisible__FPC4VEC3f(const VEC3 *center, float radius);
extern ApeAABox *CalcBBox__C6ApeObjR8ApeAABox(const ApeObj *self, ApeAABox *box);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(char *out, const void *model, const MATRIX43 *mtx, unsigned int color);
extern void LWMODEL_PushInstances__Fi(int count);
extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(int stage, char *instances, int count, const void *model, const void *material, int a, int b);

static __inline__ ApeObj *GetObject(const AsteroidActor *actor)
{
    return actor->object;
}

/* Gives the object of an asteroid its matrix, if there is an object. */
static __inline__ void PlaceSource(AsteroidActor *actor, const MATRIX43 *mtx)
{
    if (GetObject(actor) != 0) {
        PlaceObject43(GetObject(actor), mtx);
    }
}

static __inline__ void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

/* Half the length of the diagonal of a box. */
static __inline__ float BoxRadius(const ApeAABox *box)
{
    AVec3 a;
    AVec3 b;
    AVec3 size;

    EeVuStore(&size, EeVuSub(EeVuLoad(&box->hi), EeVuLoad(&box->lo)));
    EeVuStore(&b, EeVuLoad(&size));
    EeVuStore(&a, EeVuLoad(&b));
    return EeSqrt(EeDot3(a.x, a.y, a.z, a.x, a.y, a.z)) * 0.5f;
}

static __inline__ void SetZero(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

/* The sphere around the object of an asteroid, or an empty one. */
static __inline__ void GetSphere(const AsteroidActor *actor, Sphere *sphere)
{
    if (actor->object != 0) {
        ApeAABox box;

        SetZero(&sphere->center);
        VecCopy(&box.lo, &_10AVec3Const$ZERO);
        VecCopy(&box.hi, &_10AVec3Const$ZERO);
        CalcBBox__C6ApeObjR8ApeAABox(actor->object, &box);
        sphere->radius = BoxRadius(&box);
    } else {
        SetZero(&sphere->center);
        sphere->radius = 0.0f;
    }
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const VEC3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

void GCSASTEROID_ActorRender__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    const void *model = self->model;
    const void *material = self->material;
    MATRIX43 mtx;
    float scale;
    float time;
    unsigned int color;
    float farDistance;
    float fogDistance;
    float fade;
    char *first;
    char *end;
    char *inst;
    ActorBlock *block;
    AsteroidActor *actor;
    AsteroidActor *last;
    int count;

    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(model, 0);
    time = GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(D_L24_0035EE7C.curve, D_L24_0035EE7C.interpolator);
    color = G_UberBOG->color & 0xFFFFFF;
    farDistance = GCSWORLD_GetCameraFarDistance__Fv();
    fogDistance = g_tweak_gcsworld_fog_farDist;
    fade = 255.9f / (farDistance - fogDistance);
    first = LWMODEL_GetInstanceBuffer__Fv();
    end = first + LWMODEL_GetInstanceSpace__Fv();
    inst = first;
    if (inst < end) {
        for (block = self->blocks; block != 0; block = block->next) {
            actor = block->actors;
            last = actor + block->count;
            for (; actor != last; actor++) {
                MatrixScale(&mtx, &actor->mtx, scale);
                PlaceSource(actor, &mtx);
                {
                    Sphere sphere;

                    GetSphere(actor, &sphere);
                    {
                        VEC3 center;
                        float radius;
                        float distance;

                        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&center, &actor->mtx, &sphere.center);
                        radius = actor->shape->scale * sphere.radius;
                        distance = Length(&center) - radius;
                        if (distance > farDistance) {
                            if (actor->object != 0) {
                                SetVisible__6ApeObjbT1(actor->object, 0, 0);
                            }
                        } else if (DISPLAY_IsSphereVisible__FPC4VEC3f(&center, radius)) {
                            int alpha;

                            if (actor->object != 0) {
                                SetVisible__6ApeObjbT1(actor->object, 1, 0);
                            }
                            alpha = distance < fogDistance ? 0xFF : (int)((farDistance - distance) * fade);
                            actor->time = time;
                            LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(inst, model, &mtx, color | alpha << 24);
                            inst++;
                            if (inst == end) {
                                break;
                            }
                        }
                    }
                }
            }
        }
        count = inst - first;
        LWMODEL_PushInstances__Fi(count);
        if (count > 0) {
            LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(0, first, count, model, material, 0, 0);
        }
    }
}
