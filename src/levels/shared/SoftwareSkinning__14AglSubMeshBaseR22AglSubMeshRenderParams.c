/* SoftwareSkinning__14AglSubMeshBaseR22AglSubMeshRenderParams -- 1520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the vertices of a skinned mesh with the matrices of its bones and
 * writes the positions and normals to the shared render buffer, whose place
 * is returned. A mesh far from the camera only follows the first bone of each
 * vertex; a near one mixes three bones by their weights. The bones go through
 * the bone list of the mesh when it has one.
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

static __inline__ void VecDifference(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    EeVuStore(out, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
}

static __inline__ float VecDot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

typedef struct VertexElement {
    char pad_00[8];
    unsigned char offset;                   /* 0x08 */
} VertexElement;

typedef struct VertexDecl {
    char pad_00[4];
    unsigned short stride : 15;             /* 0x04 */
    unsigned short last : 1;
} VertexDecl;

typedef struct VertexBuffer {
    char *data;                             /* 0x00 */
    unsigned int sizeAndLock;               /* 0x04, the size in 28 bits, then the lock mode in 3 */
    unsigned int count;                     /* 0x08 */
} VertexBuffer;

typedef struct SkinWeights {
    unsigned char bone[4];                  /* 0x00 */
    unsigned char weight[4];                /* 0x04 */
} SkinWeights;

typedef struct BoneList {
    unsigned char count;                    /* 0x00 */
    unsigned char bone[1];                  /* 0x01 */
} BoneList;

typedef struct AglSubMeshBase {
    char pad_00[0x18];
    VertexBuffer vertices;                  /* 0x18 */
    char pad_24[0xC];
    const VertexDecl *decl;                 /* 0x30 */
    const SkinWeights *weights;             /* 0x34 */
    char pad_38[8];
    const BoneList *bones;                  /* 0x40 */
} AglSubMeshBase;

typedef struct AglSubMeshRenderParams {
    AMtx world;                             /* 0x00 */
    char pad_40[0x10];
    const AMtx *matrices;                   /* 0x50 */
} AglSubMeshRenderParams;

typedef struct RenderBuffers {
    char pad_00[0x28];
    char *cursor;                           /* 0x28 */
} RenderBuffers;

extern RenderBuffers _15AglRenderBuffer$s_renderBuf;
extern AMtx D_FE_00225780;
extern const VertexElement *FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(const VertexDecl *self, int usage, unsigned int index);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern AVec3 *Mul__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *v, const AMtx *m);
extern AVec3 *Mul33__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *v, const AMtx *m);
extern AMtx *Mul__4AMtxRC4AMtxf(AMtx *self, const AMtx *m, float scale);
extern AMtx *MAdd__4AMtxRC4AMtxf(AMtx *self, const AMtx *m, float scale);
extern void SyncDCache(void *begin, void *end);

static __inline__ float DistanceSquared(const AVec3 *a, const AVec3 *b)
{
    AVec3 delta;

    VecDifference(&delta, a, b);
    return VecDot(&delta, &delta);
}

static __inline__ void SetVec(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ const AVec3 *Row(const AMtx *self, int i)
{
    return &self->r[i];
}

static __inline__ const AMtx *MatrixAt(const AMtx *matrices, int i)
{
    return (const AMtx *)(i * sizeof(AMtx) + (unsigned int)matrices);
}

static __inline__ const AMtx *Matrix(const AglSubMeshRenderParams *self, int i)
{
    return MatrixAt(self->matrices, i);
}

static __inline__ char *Reserve(unsigned int size)
{
    char *place = _15AglRenderBuffer$s_renderBuf.cursor;

    _15AglRenderBuffer$s_renderBuf.cursor = place + size;
    return place;
}

static __inline__ char *Lock(VertexBuffer *self)
{
    self->sizeAndLock = (self->sizeAndLock & 0x8FFFFFFF) | 0x10000000;
    return self->data;
}

static __inline__ void Unlock(VertexBuffer *self)
{
    if ((self->sizeAndLock >> 28) & 2) {
        SyncDCache(self->data, self->data + (self->sizeAndLock & 0x0FFFFFFF));
    }
}

static __inline__ void MulPoint(AVec3 *out, const AVec3 *v, const AMtx *m)
{
    Mul__5AVec3RC5AVec3RC4AMtx(out, v, m);
}

static __inline__ void MulVector(AVec3 *out, const AVec3 *v, const AMtx *m)
{
    Mul33__5AVec3RC5AVec3RC4AMtx(out, v, m);
}

void *SoftwareSkinning__14AglSubMeshBaseR22AglSubMeshRenderParams(AglSubMeshBase *const self, AglSubMeshRenderParams *params)
{
    const VertexDecl *decl = self->decl;
    unsigned int positionOffset = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(decl, 0, 0)->offset;
    unsigned int normalOffset = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(decl, 2, 0)->offset;
    void *result = Reserve(ApeAlign__H1ZUi_X01Ui_X01(self->vertices.count * 24, 0x40) + 0x40);
    float *out = result;
    const char *data = Lock(&self->vertices);
    const char *position = data + positionOffset;
    unsigned int count = self->vertices.count;
    unsigned int stride = decl->stride;
    const BoneList *bones = self->bones;
    const SkinWeights *weights = self->weights;
    const char *normal = data + normalOffset;
    AVec3 newPosition;
    AVec3 newNormal;

    if (DistanceSquared(Row(&params->world, 3), Row(&D_FE_00225780, 3)) > 64.0f) {
        if (bones != 0) {
            do {
                AVec3 p;
                AVec3 n;
                const AMtx *matrix;

                SetVec(&p, ((const float *)position)[0], ((const float *)position)[1], ((const float *)position)[2]);
                position += stride;
                SetVec(&n, ((const float *)normal)[0], ((const float *)normal)[1], ((const float *)normal)[2]);
                normal += stride;
                matrix = Matrix(params, bones->bone[weights->bone[0]]);
                weights++;
                MulPoint(&newPosition, &p, matrix);
                MulVector(&newNormal, &n, matrix);
                *out++ = newPosition.x;
                *out++ = newPosition.y;
                *out++ = newPosition.z;
                *out++ = newNormal.x;
                *out++ = newNormal.y;
                *out++ = newNormal.z;
            } while (--count != 0);
        } else {
            do {
                AVec3 p;
                AVec3 n;
                const AMtx *matrix;

                SetVec(&p, ((const float *)position)[0], ((const float *)position)[1], ((const float *)position)[2]);
                position += stride;
                SetVec(&n, ((const float *)normal)[0], ((const float *)normal)[1], ((const float *)normal)[2]);
                normal += stride;
                matrix = Matrix(params, weights->bone[0]);
                weights++;
                MulPoint(&newPosition, &p, matrix);
                MulVector(&newNormal, &n, matrix);
                *out++ = newPosition.x;
                *out++ = newPosition.y;
                *out++ = newPosition.z;
                *out++ = newNormal.x;
                *out++ = newNormal.y;
                *out++ = newNormal.z;
            } while (--count != 0);
        }
    } else {
        if (bones != 0) {
            do {
                AVec3 p;
                AVec3 n;
                AMtx mixed;
                const AMtx *matrices;

                SetVec(&p, ((const float *)position)[0], ((const float *)position)[1], ((const float *)position)[2]);
                position += stride;
                SetVec(&n, ((const float *)normal)[0], ((const float *)normal)[1], ((const float *)normal)[2]);
                normal += stride;
                matrices = params->matrices;
                Mul__4AMtxRC4AMtxf(&mixed, MatrixAt(matrices, bones->bone[weights->bone[0]]), weights->weight[0] * (1.0f / 255.0f));
                MAdd__4AMtxRC4AMtxf(&mixed, MatrixAt(matrices, bones->bone[weights->bone[1]]), weights->weight[1] * (1.0f / 255.0f));
                MAdd__4AMtxRC4AMtxf(&mixed, MatrixAt(matrices, bones->bone[weights->bone[2]]), weights->weight[2] * (1.0f / 255.0f));
                weights++;
                MulPoint(&newPosition, &p, &mixed);
                MulVector(&newNormal, &n, &mixed);
                *out++ = newPosition.x;
                *out++ = newPosition.y;
                *out++ = newPosition.z;
                *out++ = newNormal.x;
                *out++ = newNormal.y;
                *out++ = newNormal.z;
            } while (--count != 0);
        } else {
            do {
                AVec3 p;
                AVec3 n;
                AMtx mixed;
                const AMtx *matrices;

                SetVec(&p, ((const float *)position)[0], ((const float *)position)[1], ((const float *)position)[2]);
                position += stride;
                SetVec(&n, ((const float *)normal)[0], ((const float *)normal)[1], ((const float *)normal)[2]);
                normal += stride;
                matrices = params->matrices;
                Mul__4AMtxRC4AMtxf(&mixed, MatrixAt(matrices, weights->bone[0]), weights->weight[0] * (1.0f / 255.0f));
                MAdd__4AMtxRC4AMtxf(&mixed, MatrixAt(matrices, weights->bone[1]), weights->weight[1] * (1.0f / 255.0f));
                MAdd__4AMtxRC4AMtxf(&mixed, MatrixAt(matrices, weights->bone[2]), weights->weight[2] * (1.0f / 255.0f));
                weights++;
                MulPoint(&newPosition, &p, &mixed);
                MulVector(&newNormal, &n, &mixed);
                *out++ = newPosition.x;
                *out++ = newPosition.y;
                *out++ = newPosition.z;
                *out++ = newNormal.x;
                *out++ = newNormal.y;
                *out++ = newNormal.z;
            } while (--count != 0);
        }
    }
    Unlock(&self->vertices);
    return result;
}
