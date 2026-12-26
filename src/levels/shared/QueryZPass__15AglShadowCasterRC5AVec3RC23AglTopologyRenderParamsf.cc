/* QueryZPass__15AglShadowCasterRC5AVec3RC23AglTopologyRenderParamsf -- 1408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the simple way of counting shadow faces is reliable for an object: returns 1 when the near
 * side of the view cannot lie inside its shadow, and 0 when it can. The volume between the near rectangle and
 * the light is bounded by planes; the result is 1 when the sphere of the object lies wholly behind one of them.
 *
 * C++: the constructors of the points and planes are empty, but the compiler still counts over the
 * elements of the three arrays. One variable holds the distance of the light from the plane of the eye
 * and then the distances of the object from the planes. The vector operators build their result in a
 * temporary on the stack that nothing reads again, and work on fourth components that were never set.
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
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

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

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* A plane: its normal and its distance from the origin along the normal, negated. */
typedef struct APlane {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float d;                    /* 0x0C */
} __attribute__((aligned(16))) APlane;

extern "C" APlane *Mul__5AVec4f(APlane *self, float scale);

/* The same two types with their constructors, which leave the values unset. */
struct Point : AVec3 {
    Point() {}
};

struct Plane : APlane {
    Plane() {}

    /* Multiplies the normal and the distance by a number; -1 turns the plane round. */
    void operator*=(const float &scale) { Mul__5AVec4f(this, scale); }
};

struct Bool {
    unsigned char value;

    operator int() const { return value; }
};

static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ void VecSetDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ float VecLength(const AVec3 *a)
{
    return EeSqrt(VecDot(a, a));
}

/* Cross product. */
static __inline__ void VecSetCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

extern "C" AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

static __inline__ void VecNormalize(AVec3 *vec)
{
    __aml__5AVec3f(vec, EeRsqrt(1.0f, VecDot(vec, vec)));
}

typedef struct AglRenderTarget {
    char pad00[0x34];
    float fieldOfView;              /* 0x34 */
    float nearDistance;             /* 0x38 */
    char pad3C[0x14];
    float aspect;                   /* 0x50 */
    char pad54[0xAC];
    AMtx view;                      /* 0x100 */
    AMtx camera;                    /* 0x140 */
} AglRenderTarget;

typedef struct AglTopologyRenderParams {
    AMtx matrix;                    /* 0x00 */
} AglTopologyRenderParams;

extern "C" {
extern AglRenderTarget *_12AglRenderMgr$s_pRenderTarget;
extern float tanf(float x);
extern AVec3 *Mul33__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *vec, const AMtx *mtx);
extern AVec3 *Mul33__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);
extern AMtx *Transpose__4AMtx(AMtx *self);
extern AMtx *Inv__4AMtx(AMtx *self);
}

static __inline__ Bool IsZero(float a, float tolerance)
{
    Bool result;

    result.value = EeAbs(a) < tolerance;
    return result;
}

static __inline__ void MtxCopy(AMtx *out, const AMtx *in)
{
    vfreg r0 = *(const vfreg *)&in->r[0];
    vfreg r1 = *(const vfreg *)&in->r[1];
    vfreg r2 = *(const vfreg *)&in->r[2];
    vfreg r3 = *(const vfreg *)&in->r[3];

    EeVuStore(&out->r[0], r0);
    EeVuStore(&out->r[1], r1);
    EeVuStore(&out->r[2], r2);
    EeVuStore(&out->r[3], r3);
}

static __inline__ const AVec3 *Row(const AMtx *m, int i)
{
    return &m->r[i];
}

static __inline__ void SetVec(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetPlane(APlane *out, float x, float y, float z, float d)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->d = d;
}

static __inline__ void SetPlaneOn(APlane *out, const AVec3 *normal, const AVec3 *point)
{
    SetPlane(out, normal->x, normal->y, normal->z, -VecDot(normal, point));
}

/* Distance of a point from a plane, negative behind it. */
static __inline__ float PlaneDistance(const APlane *plane, const AVec3 *point)
{
    return plane->x * point->x + plane->y * point->y + plane->z * point->z + plane->d;
}

extern "C" int QueryZPass__15AglShadowCasterRC5AVec3RC23AglTopologyRenderParamsf(void *self, const AVec3 *light, const AglTopologyRenderParams *params, float radius)
{
    AMtx camera;
    AMtx view;
    Plane plane[5];
    Point corner[4];
    Point world[5];
    AVec3 direction;
    int count = 5;
    float nearDistance;
    float aspect;
    float tangent;
    float scale;
    float distance;

    MtxCopy(&view, &_12AglRenderMgr$s_pRenderTarget->view);
    aspect = _12AglRenderMgr$s_pRenderTarget->aspect;
    nearDistance = _12AglRenderMgr$s_pRenderTarget->nearDistance;
    tangent = tanf(_12AglRenderMgr$s_pRenderTarget->fieldOfView * 57.295776f * 0.5f * 0.017453294f);
    scale = aspect / tangent;
    Mul33__5AVec3RC5AVec3RC4AMtx(&direction, light, &view);
    distance = -direction.z;
    MtxCopy(&camera, &_12AglRenderMgr$s_pRenderTarget->camera);
    if (IsZero(distance, 0.00001f)) {
        count = 2;
        Transpose__4AMtx(&view);
        SetPlane(&plane[0], -Row(&view, 2)->x, -Row(&view, 2)->y, -Row(&view, 2)->z, -Row(&view, 3)->z - nearDistance);
        SetPlane(&plane[1], Row(&view, 2)->x, Row(&view, 2)->y, Row(&view, 2)->z, Row(&view, 3)->z + nearDistance);
    } else {
        SetVec(&corner[0], nearDistance / scale, aspect * nearDistance / scale, -nearDistance);
        SetVec(&corner[1], -nearDistance / scale, aspect * nearDistance / scale, -nearDistance);
        SetVec(&corner[2], -nearDistance / scale, -aspect * nearDistance / scale, -nearDistance);
        SetVec(&corner[3], nearDistance / scale, -aspect * nearDistance / scale, -nearDistance);
        for (int i = 0; i < 4; i++) {
            Mul33__5AVec3RC5AVec3RC4AMtx(&world[i], &corner[i], &camera);
            VecSetSum(&world[i], &camera.r[3], &world[i]);
        }
        for (int i = 0; i < 4; i++) {
            AVec3 edge;
            AVec3 normal;

            VecSetDifference(&edge, &world[i], &world[(i + 1) % 4]);
            VecSetCross(&normal, &edge, light);
            VecNormalize(&normal);
            SetPlaneOn(&plane[i], &normal, &world[i]);
            if (distance < 0.0f)
                plane[i] *= -1.0f;
        }
        Transpose__4AMtx(&view);
        SetPlane(&plane[4], -Row(&view, 2)->x, -Row(&view, 2)->y, -Row(&view, 2)->z, -Row(&view, 3)->z - nearDistance);
        if (distance < 0.0f)
            plane[4] *= -1.0f;
    }

    AMtx inverse;
    AVec3 extent;

    MtxCopy(&inverse, &params->matrix);
    Transpose__4AMtx(Inv__4AMtx(&inverse));
    SetVec(&extent, radius, 0.0f, 0.0f);
    float length = VecLength(Mul33__5AVec3RC4AMtx(&extent, &inverse));

    for (int i = 0; i < count; i++) {
        distance = PlaneDistance(&plane[i], &params->matrix.r[3]);
        if (distance < -length)
            return 1;
    }
    return 0;
}
