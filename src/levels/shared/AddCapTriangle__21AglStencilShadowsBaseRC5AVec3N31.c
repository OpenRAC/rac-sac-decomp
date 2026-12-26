/* AddCapTriangle__21AglStencilShadowsBaseRC5AVec3N31 -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a triangle to the shadow volume and, unless the volume is closed without it, the same
 * triangle moved along the light direction with its corners in the opposite order.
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

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Every component of a times the x component of s. */
static __inline__ vfreg EeVuMulX(vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(s));
    return r;
}

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

/* The vector operators build their result in a temporary and assign it. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ void Scale(AVec3 *out, const AVec3 *a, float s)
{
    AVec3 t;

    EeVuStore(&t, EeVuMulX(EeVuLoad(a), EeVuFromFloat(s)));
    Assign(out, &t);
}

static __inline__ void Add(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

typedef struct AglStencilShadowsBase {
    char pad_00[0x3C];
    float length;                       /* 0x3C */
    unsigned char useZPass;             /* 0x40 */
} AglStencilShadowsBase;

extern void AddTriangle__21AglStencilShadowsBaseRC5AVec3N21(AglStencilShadowsBase *self, const AVec3 *a, const AVec3 *b, const AVec3 *c);

void AddCapTriangle__21AglStencilShadowsBaseRC5AVec3N31(AglStencilShadowsBase *self, const AVec3 *a, const AVec3 *b, const AVec3 *c, const AVec3 *direction)
{
    AddTriangle__21AglStencilShadowsBaseRC5AVec3N21(self, a, b, c);
    if (!self->useZPass) {
        AVec3 offset;
        AVec3 farA;
        AVec3 farB;
        AVec3 farC;

        Scale(&offset, direction, self->length);
        Add(&farA, a, &offset);
        Add(&farB, b, &offset);
        Add(&farC, c, &offset);
        AddTriangle__21AglStencilShadowsBaseRC5AVec3N21(self, &farC, &farB, &farA);
    }
}
