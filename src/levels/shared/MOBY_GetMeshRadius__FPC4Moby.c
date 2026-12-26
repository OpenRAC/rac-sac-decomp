/* MOBY_GetMeshRadius__FPC4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the radius of the box around the object of a moby, or 1 with a warning when the moby has no
 * object or an empty one.
 */

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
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

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

typedef struct MeshVtEntry {
    short delta;
    short index;
    const char *(*fn)(const void *self);
} MeshVtEntry;

typedef struct ApeObj {
    char pad_00[0xC];
    const MeshVtEntry *vtable;      /* 0x0C */
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object;                 /* 0x4C */
} Moby;

extern const AVec3 _10AVec3Const$ZERO;
extern const char D_L01_00298478[];
extern const char D_L01_00298488[];
extern ApeAABox *CalcBBox__C6ApeObjR8ApeAABox(const ApeObj *self, ApeAABox *box);
extern void Warn__6ApeLogPCce(const char *format, ...);

/* Half the length of the diagonal of a box. The size is built in a temporary and copied twice; the retail
   code stores all three and reads only one of them. */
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

float MOBY_GetMeshRadius__FPC4Moby(const Moby *moby)
{
    if (moby->object != 0) {
        ApeAABox box;
        float radius;

        VecCopy(&box.lo, &_10AVec3Const$ZERO);
        VecCopy(&box.hi, &_10AVec3Const$ZERO);
        CalcBBox__C6ApeObjR8ApeAABox(moby->object, &box);
        radius = BoxRadius(&box);
        if (radius > 0.0f) {
            return radius;
        }
        Warn__6ApeLogPCce(D_L01_00298478, moby->object->vtable[3].fn((const char *)moby->object + moby->object->vtable[3].delta));
    } else {
        Warn__6ApeLogPCce(D_L01_00298488);
    }
    return 1.0f;
}
