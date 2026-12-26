/* CalculateNormals__21AglStencilShadowsBaseP19AglShadowVolumeMeshRC5AVec3 -- 580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds which triangles of a shadow mesh face the light, that is have a normal that points against
 * the direction in which the light travels, and adds those to the volume, with their copies moved
 * along the light unless the volume stays open. A mesh with weights goes to the method for skinned
 * meshes instead. The retail code also stores the displacement and every moved corner in
 * temporaries that it never reads.
 */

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

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

typedef struct AglShadowMeshBase {
    struct AglSubMesh *mesh;        /* 0x0000 */
    char pad04[0x8000];
    AVec3 *normals;                 /* 0x8004 */
    char pad8008[4];
    AVec3 *vertices;                /* 0x800C */
    AVec3 *skinnedVertices;         /* 0x8010 */
    unsigned short (*faces)[3];     /* 0x8014 */
    unsigned short indexCount;      /* 0x8018 */
} AglShadowMeshBase;

typedef struct AglSubMesh { char pad00[0x34]; void *weights; } AglSubMesh;
typedef struct AglShadowVolumeMesh { AglShadowMeshBase *base; } AglShadowVolumeMesh;

typedef struct AglStencilShadowsBase {
    char pad00[0x30];
    signed char *facing;            /* 0x30 */
    char pad34[8];
    float length;                   /* 0x3C */
    unsigned char open;             /* 0x40 */
    char pad41[7];
    const struct ShadowsVtbl *vtbl; /* 0x48 */
} AglStencilShadowsBase;

typedef struct ShadowsVtbl {
    char pad00[0x10];
    short delta;                    /* 0x10 */
    void (*calculateSkinned)(void *self, AglShadowVolumeMesh *mesh, const AVec3 *light); /* 0x14 */
} ShadowsVtbl;

extern void AddTriangle__21AglStencilShadowsBaseRC5AVec3N21(AglStencilShadowsBase *self, const AVec3 *a, const AVec3 *b, const AVec3 *c);

/* The address of a vertex: the retail code adds the start of the array to the scaled index, in this order. */
static __inline__ const AVec3 *VertexAt(unsigned index, const AVec3 *vertices)
{
    return (const AVec3 *)(index * sizeof(AVec3) + (unsigned)vertices);
}

void CalculateNormals__21AglStencilShadowsBaseP19AglShadowVolumeMeshRC5AVec3(
    AglStencilShadowsBase *self, AglShadowVolumeMesh *mesh, const AVec3 *light)
{
    AglShadowMeshBase *base = mesh->base;
    AVec3 *vertices = base->vertices;
    unsigned short (*faces)[3] = base->faces;
    unsigned short i, j, index;

    if (base->mesh->weights) {
        self->vtbl->calculateSkinned((char *)self + self->vtbl->delta, mesh, light);
        return;
    }
    for (i = 0, index = 0; index < base->indexCount; i++, index += 3)
        self->facing[i] = VecDot(&base->normals[i], light) * 127.0f;
    for (j = 0; j < base->indexCount / 3; j++) {
        if (self->facing[j] < 0) {
            const AVec3 *a = VertexAt(faces[j][0], vertices);
            const AVec3 *b = VertexAt(faces[j][1], vertices);
            const AVec3 *c = VertexAt(faces[j][2], vertices);

            AddTriangle__21AglStencilShadowsBaseRC5AVec3N21(self, a, b, c);
            if (!self->open) {
                AVec3 offset;
                AVec3 farA;
                AVec3 farB;
                AVec3 farC;

                VecSetScaled(&offset, light, self->length);
                VecSetSum(&farA, a, &offset);
                VecSetSum(&farB, b, &offset);
                VecSetSum(&farC, c, &offset);
                AddTriangle__21AglStencilShadowsBaseRC5AVec3N21(self, &farC, &farB, &farA);
            }
        }
    }
}
