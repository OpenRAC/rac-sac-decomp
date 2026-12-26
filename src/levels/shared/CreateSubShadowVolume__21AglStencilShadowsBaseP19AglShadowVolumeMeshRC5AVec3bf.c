/* CreateSubShadowVolume__21AglStencilShadowsBaseP19AglShadowVolumeMeshRC5AVec3bf -- 1044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the sides of the shadow volume of a mesh. The triangles that face the
 * light are found first; every edge between a lit and an unlit triangle then
 * gives two triangles that stretch from the edge along the light, with their
 * corners in the order that keeps the sides facing outward. The retail code
 * negates the flag of the first triangle before it tests it. It also stores the
 * displacement twice, and a second copy of each moved corner, in temporaries
 * that it never reads.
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

/* The assignments: the result is built in a temporary, then copied to out. */
static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

static __inline__ void VecSetScaled(AVec3 *out, const AVec3 *a, float scale)
{
    AVec3 result;

    EeVuStore(&result, EeVuMulX(EeVuLoad(a), EeVuFromFloat(scale)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct Vertex { float x, y, z; } Vertex;

typedef struct AglSubMesh {
    char pad_00[0x34];
    void *weights;                          /* 0x34 */
} AglSubMesh;

/* An edge: the first corner of the triangle on each side, and which of the
   three corners of the first triangle the edge joins. */
typedef struct ShadowEdge {
    unsigned int first : 14;
    unsigned int second : 14;
    unsigned int to : 2;
    unsigned int from : 2;
} ShadowEdge;

typedef struct AglShadowMeshBase {
    AglSubMesh *mesh;                       /* 0x0000 */
    ShadowEdge edges[0x2000];               /* 0x0004 */
    char pad_8004[4];
    unsigned short edgeCount;               /* 0x8008 */
    AVec3 *vertices;                        /* 0x800C */
    AVec3 *skinnedVertices;                 /* 0x8010 */
    unsigned short *indices;                /* 0x8014 */
} AglShadowMeshBase;

typedef struct AglShadowVolumeMesh {
    AglShadowMeshBase *base;                /* 0x00 */
    unsigned short triangleCount;           /* 0x04 */
} AglShadowVolumeMesh;

typedef struct AglStencilShadowsBase {
    Vertex *cursor;                         /* 0x00 */
    char pad_04[0x2C];
    signed char *facing;                    /* 0x30 */
    char pad_34[8];
    float length;                           /* 0x3C */
    unsigned char open;                     /* 0x40 */
    Vertex *start;                          /* 0x44 */
    const struct ShadowsVtbl *vtbl;         /* 0x48 */
} AglStencilShadowsBase;

typedef struct ShadowsVtbl {
    char pad_00[8];
    short delta;                            /* 0x08 */
    short index;
    void (*calculateNormals)(void *self, AglShadowVolumeMesh *mesh, const AVec3 *light); /* 0x0C */
} ShadowsVtbl;

/* The sign bit of the stored cosine: set when the triangle faces the light. */
static __inline__ int IsLit(const AglStencilShadowsBase *self, unsigned int triangle)
{
    return (unsigned long)(self->facing[triangle] & 0x80) >> 7;
}

static __inline__ void AddVertex(AglStencilShadowsBase *self, const AVec3 *v)
{
    float x = v->x;
    float y;
    float z;

    self->cursor->x = x;
    y = v->y;
    self->cursor->y = y;
    z = v->z;
    self->cursor->z = z;
    self->cursor++;
}

void CreateSubShadowVolume__21AglStencilShadowsBaseP19AglShadowVolumeMeshRC5AVec3bf(
    AglStencilShadowsBase *self, AglShadowVolumeMesh *mesh, const AVec3 *light, int open)
{
    AglShadowMeshBase *base = mesh->base;
    const AVec3 *vertices = base->mesh->weights ? base->skinnedVertices : base->vertices;
    const unsigned short *indices = base->indices;
    unsigned short i;

    self->start = self->cursor;
    self->open = open;
    self->vtbl->calculateNormals((char *)self + self->vtbl->delta, mesh, light);
    for (i = 0; i < base->edgeCount; i++) {
        unsigned int first = base->edges[i].first;
        unsigned int second = base->edges[i].second;
        int lit = IsLit(self, first / 3);
        int otherLit = IsLit(self, second / 3);
        int negated = -lit;     /* the retail code negates the flag before it tests it */
        AVec3 offset;

        VecSetScaled(&offset, light, self->length);
        if (lit != otherLit) {
            const AVec3 *to = &vertices[indices[base->edges[i].first + base->edges[i].to]];
            const AVec3 *from = &vertices[indices[base->edges[i].first + base->edges[i].from]];
            AVec3 farTo;

            VecSetSum(&farTo, to, &offset);
            {
                AVec3 farFrom;

                VecSetSum(&farFrom, from, &offset);
                if (!negated) {
                    AddVertex(self, to);
                    AddVertex(self, &farFrom);
                    AddVertex(self, &farTo);
                    AddVertex(self, to);
                    AddVertex(self, from);
                    AddVertex(self, &farFrom);
                } else {
                    AddVertex(self, from);
                    AddVertex(self, &farTo);
                    AddVertex(self, &farFrom);
                    AddVertex(self, from);
                    AddVertex(self, to);
                    AddVertex(self, &farTo);
                }
            }
        }
    }
    mesh->triangleCount = (self->cursor - self->start) / 3;
    self->cursor = self->start;
}
