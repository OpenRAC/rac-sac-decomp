/* CalculatePolyNormal__21AglStencilShadowsBaseUsPUsP15AglShadowInVec3RC5AVec3P19AglShadowVolumeMesh -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the normal of the triangle that starts at an index, and keeps how much the triangle looks towards
 * the light as a signed byte. The result of every vector operation is also stored in a temporary that is never
 * read.
 *
 * The retail frame has room for one more vector, between the two edges, that no instruction uses. It is
 * declared here as a variable that nothing sets or reads; without it the values behind it have other places in
 * the frame.
 */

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

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The vector operators build their result in a temporary and copy it to out. The retail code stores the temporary
   and never reads it back. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ void Sub(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

static __inline__ void Cross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 t;

    EeVuStore(&t, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    Assign(out, &t);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct AglStencilShadowsBase {
    char pad_00[0x30];
    signed char *facing;                /* 0x30 */
} AglStencilShadowsBase;

typedef struct AglShadowVolumeMesh AglShadowVolumeMesh;

void CalculatePolyNormal__21AglStencilShadowsBaseUsPUsP15AglShadowInVec3RC5AVec3P19AglShadowVolumeMesh(
    AglStencilShadowsBase *self, unsigned short index, const unsigned short *indices,
    const AVec3 *vertices, const AVec3 *light, AglShadowVolumeMesh *mesh)
{
    AVec3 edgeA;
    AVec3 unused;
    AVec3 edgeC;
    AVec3 normal;
    const AVec3 *a = &vertices[indices[index]];
    const AVec3 *b = &vertices[indices[index + 1]];
    const AVec3 *c = &vertices[indices[index + 2]];

    Sub(&edgeA, a, b);
    Sub(&edgeC, c, b);
    Cross(&normal, &edgeA, &edgeC);
    Normalize(&normal);
    self->facing[index / 3u] = Dot(&normal, light) * 127.0f;
}
