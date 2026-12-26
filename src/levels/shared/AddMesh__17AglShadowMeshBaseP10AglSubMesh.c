/* AddMesh__17AglShadowMeshBaseP10AglSubMesh -- 1036 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shadow data of a mesh: its vertices, its radius and its faces, without the triangles
 * of a strip that have no surface. The fourth components of the two corners of the bounding box are
 * never set, but the retail code reads them with the others.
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

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ float VecLength(const AVec3 *a)
{
    return EeSqrt(VecDot(a, a));
}

typedef struct AglBuffer {
    char *data;                     /* 0x00 */
    unsigned size : 28;             /* 0x04 */
    unsigned lock : 3;
    unsigned unk_31 : 1;
} AglBuffer;

typedef struct AgxVertexElement { int unk_00; int type; unsigned char offset; } AgxVertexElement;
typedef struct AgxVertexDecl { int unk_00; unsigned short stride : 15; unsigned short unk_15 : 1; } AgxVertexDecl;

typedef struct AglSubMesh {
    char pad00[0x18];
    AglBuffer vertices;             /* 0x18 */
    unsigned short vertexCount;     /* 0x20 */
    AglBuffer indices;              /* 0x24 */
    int indexCount;                 /* 0x2C */
    AgxVertexDecl *decl;            /* 0x30 */
    void *weights;                  /* 0x34 */
    int primitive;                  /* 0x38: 3 list, 4 strip */
} AglSubMesh;

typedef struct AglShadowMeshBase {
    AglSubMesh *mesh;               /* 0x0000 */
    char pad04[0x8000];
    AVec3 *normals;                 /* 0x8004 */
    char pad8008[4];
    AVec3 *vertices;                /* 0x800C */
    AVec3 *skinnedVertices;         /* 0x8010 */
    void *faces;                    /* 0x8014 */
    unsigned short faceCount;       /* 0x8018 */
    unsigned short vertexCount;     /* 0x801A */
    char pad801C[4];
    float radius;                   /* 0x8020 */
} AglShadowMeshBase;

extern AgxVertexElement *FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(AgxVertexDecl *self, int usage, unsigned index);
extern void CreateWeightsFromDecl__14AglSubMeshBase(AglSubMesh *self);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned size, int pool, int align);
extern void SyncDCache(void *start, void *end);
extern void AddFace__17AglShadowMeshBasePUsUsb(AglShadowMeshBase *self, unsigned short *indices, unsigned short first, unsigned char flip);

static __inline__ void *Lock(AglBuffer *buffer, int mode)
{
    buffer->lock = mode;
    return buffer->data;
}

static __inline__ void Unlock(AglBuffer *buffer)
{
    if (buffer->lock & 2)
        SyncDCache(buffer->data, buffer->data + buffer->size);
}

static __inline__ void SetVec(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Raise(AVec3 *out, int i, float b)
{
    float *v = (float *)out;

    v[i] = b <= v[i] ? v[i] : b;
}

static __inline__ float Min(float a, float b)
{
    return a <= b ? a : b;
}

void AddMesh__17AglShadowMeshBaseP10AglSubMesh(AglShadowMeshBase *self, AglSubMesh *mesh)
{
    AVec3 hi;
    AVec3 lo;
    AVec3 extent;
    AgxVertexDecl *decl;
    char *data;
    unsigned char offset;
    AgxVertexElement *element;
    unsigned short *indices;
    unsigned stride;
    unsigned short count;
    unsigned short i;
    int primitive;
    unsigned indexCount;
    unsigned char flip;

    data = Lock(&mesh->vertices, 1);
    if (data == 0)
        return;
    decl = mesh->decl;
    element = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(decl, 0, 0);
    SetVec(&hi, -9999.0f, -9999.0f, -9999.0f);
    SetVec(&lo, 9999.0f, 9999.0f, 9999.0f);
    CreateWeightsFromDecl__14AglSubMeshBase(mesh);
    stride = decl->stride;
    count = mesh->vertexCount;
    offset = element->offset;
    self->vertices = _Alloc__6ApeMemUi10ApeMemPooli(count * sizeof(AVec3), 0, 0x10);
    if (mesh->weights)
        self->skinnedVertices = _Alloc__6ApeMemUi10ApeMemPooli(count * sizeof(AVec3), 0, 0x10);
    self->vertexCount = count;
    if (element->type == 2) {
        const char *first = data + offset;
        unsigned short i;

        for (i = 0; i < count; i++) {
            const float *v = (const float *)(first + i * stride);

            Raise(&hi, 0, v[0]);
            Raise(&hi, 1, v[1]);
            Raise(&hi, 2, v[2]);
            lo.x = Min(lo.x, v[0]);
            lo.y = Min(lo.y, v[1]);
            lo.z = Min(lo.z, v[2]);
            self->vertices[i].x = v[0];
            self->vertices[i].y = v[1];
            self->vertices[i].z = v[2];
        }
    }
    Unlock(&mesh->vertices);
    VecDifference(&extent, &hi, &lo);
    self->radius = VecLength(&extent) * 0.5f;

    self->mesh = mesh;
    primitive = mesh->primitive;
    indices = Lock(&mesh->indices, 1);
    indexCount = mesh->indexCount;
    self->faceCount = 0;
    self->faces = _Alloc__6ApeMemUi10ApeMemPooli(indexCount * 6, 0, 0x10);
    if (mesh->weights)
        self->normals = 0;
    else
        self->normals = _Alloc__6ApeMemUi10ApeMemPooli(indexCount * sizeof(AVec3), 0, 0x10);
    flip = 1;
    for (i = 0; i < indexCount - 2; i++) {
        if (primitive == 4) {
            if (indices[i] == indices[i + 1] || indices[i] == indices[i + 2] || indices[i + 1] == indices[i + 2]) {
                flip = flip ^ 1;
                continue;
            }
        }
        AddFace__17AglShadowMeshBasePUsUsb(self, indices, i, flip);
        {
            unsigned char next;

            if (primitive == 4)
                next = flip ^ 1;
            else
                next = flip;
            flip = next;
        }
        if (primitive == 3)
            i += 2;
    }
    Unlock(&mesh->indices);
}
