/* CreateDiscShadowVolume__21AglStencilShadowsBaseP19AglShadowVolumeMeshRC5AVec3f -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the shadow volume of a disc: a cone of eight triangles from a fixed point above the disc to
 * its rim moved along the light. The fourth element of corner is never used: only the retail stack
 * frame shows it. The fourth component of the fixed point is never set; it is copied with the others.
 * The retail code also stores every step of the computation in temporaries that it never reads.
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

/* Every component of a times a float: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

/* The operators that return a vector: the result is written through out. */
static __inline__ void VecSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

typedef struct Vertex { float x, y, z; } Vertex;

typedef struct AglStencilShadowsBase {
    Vertex *cursor;                 /* 0x00 */
    char pad04[0x38];
    float length;                   /* 0x3C */
    char pad40[4];
    Vertex *start;                  /* 0x44 */
} AglStencilShadowsBase;

typedef struct AglShadowVolumeMesh { char pad00[4]; unsigned short triangleCount; } AglShadowVolumeMesh;
extern const AVec3 _23AglStencilShadowMgrBase$s_discPoints[8];

static __inline__ void VecProduct(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulX(EeVuLoad(a), EeVuFromFloat(scale)));
}

static __inline__ void AddVertex(AglStencilShadowsBase *self, const AVec3 *v)
{
    self->cursor->x = v->x;
    self->cursor->y = v->y;
    self->cursor->z = v->z;
    self->cursor++;
}

void CreateDiscShadowVolume__21AglStencilShadowsBaseP19AglShadowVolumeMeshRC5AVec3f(
    AglStencilShadowsBase *self, AglShadowVolumeMesh *mesh, const AVec3 *light, float radius)
{
    AVec3 corner[4];
    AVec3 offset;
    AVec3 top;
    Vertex *start = self->cursor;
    unsigned short i;

    self->start = start;
    top.x = 0.0f;
    top.y = 2.0f;
    top.z = 0.0f;
    VecCopy(&corner[0], &top);
    for (i = 0; i < 8; i++) {
        AVec3 scaled;
        AVec3 sum;

        VecProduct(&scaled, light, self->length);
        VecCopy(&offset, &scaled);
        VecScaled(&scaled, &_23AglStencilShadowMgrBase$s_discPoints[i], radius);
        VecSum(&sum, &offset, &scaled);
        VecCopy(&corner[1], &sum);
        VecScaled(&scaled, &_23AglStencilShadowMgrBase$s_discPoints[(i + 1) % 8], radius);
        VecSum(&sum, &offset, &scaled);
        VecCopy(&corner[2], &sum);
        AddVertex(self, &corner[0]);
        AddVertex(self, &corner[1]);
        AddVertex(self, &corner[2]);
    }
    mesh->triangleCount = (self->cursor - start) / 3;
    self->cursor = start;
}
