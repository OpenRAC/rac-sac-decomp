/* DEBUGDRAW_DrawTrigger__FPC7TriggerUi -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shape of a trigger in a colour. The drawing itself is not in the retail code: the
 * box only gives the radius of the sphere, and the sphere and the colour are set and never read.
 * The w of each point is never set, and is copied and subtracted with the rest, as in the retail code.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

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

typedef struct ApeAABox {
    AVec3 lo;                   /* 0x00 */
    AVec3 hi;                   /* 0x10 */
} ApeAABox;

typedef struct ApeSphere {
    float x;                    /* 0x00: center */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float radius;               /* 0x0C */
} __attribute__((aligned(16))) ApeSphere;

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Trigger {
    char pad00[0x88];
    unsigned char shape;            /* 0x88 */
} Trigger;

typedef struct ApeRGBA { unsigned char c[4]; } ApeRGBA;
extern void TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(const Trigger *trigger, VEC3 *lo, VEC3 *hi);
extern void TRIGGER_GetCenterPoint__FPC7TriggerP4VEC4(const Trigger *trigger, VEC4 *center);
extern void SetCenter__9ApeSphereRC5AVec3(ApeSphere *self, const AVec3 *center);
extern void SetRadius__9ApeSpheref(ApeSphere *self, float radius);
extern void SetARGB__7ApeRGBAUi(ApeRGBA *self, unsigned int argb);

static __inline__ void SetPoint(AVec3 *out, float x, float y, float z)
{
    AVec3 point;

    point.x = x;
    point.y = y;
    point.z = z;
    VecCopy(out, &point);
}

/* The in-place operator. The retail code also stores the difference in the temporary and in the value that
   the operator returns, and reads neither; it overwrites the first value of vec before reading it from memory. */
static __inline__ void Subtract(AVec3 *vec, const AVec3 *b)
{
    AVec3 value;
    AVec3 result;

    VecDifference(&result, vec, b);
    VecCopy(&value, &result);
    VecCopy(vec, &result);
}

static __inline__ void SetSphere(ApeSphere *sphere, const AVec3 *center, float radius)
{
    SetCenter__9ApeSphereRC5AVec3(sphere, center);
    SetRadius__9ApeSpheref(sphere, radius);
}

static __inline__ void SetColor(unsigned int argb)
{
    ApeRGBA color;

    SetARGB__7ApeRGBAUi(&color, argb);
}

static __inline__ void ShowSphere(const VEC4 *center, float radius, unsigned int argb)
{
    ApeSphere sphere;
    AVec3 point;

    SetPoint(&point, center->x, center->y, center->z);
    SetSphere(&sphere, &point, radius);
    SetColor(argb);
}

void DEBUGDRAW_DrawTrigger__FPC7TriggerUi(const Trigger *trigger, unsigned int argb)
{
    VEC4 center;
    VEC3 lo;
    VEC3 hi;
    ApeAABox box;
    AVec3 size;

    TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(trigger, &lo, &hi);
    SetPoint(&box.lo, lo.x, lo.y, lo.z);
    SetPoint(&box.hi, hi.x, hi.y, hi.z);
    VecCopy(&size, &box.hi);
    Subtract(&size, &box.lo);
    TRIGGER_GetCenterPoint__FPC7TriggerP4VEC4(trigger, &center);
    switch (trigger->shape) {
    case 1:
        ShowSphere(&center, size.x * 0.5f, argb);
        break;
    case 0:
    case 2:
        SetColor(argb);
        break;
    }
}
