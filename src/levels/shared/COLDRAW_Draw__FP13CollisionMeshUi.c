/* COLDRAW_Draw__FP13CollisionMeshUi -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every triangle of a collision mesh in orange with the default
 * material.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

/* A vector that can also be copied as one 128-bit value. */
typedef union AVEC3 {
    struct {
        float x, y, z;
    } v;
    u128 quad;
} AVEC3;

typedef struct AglVtxRGBA {
    unsigned char red, green, blue, alpha;
} AglVtxRGBA;

typedef struct ApeRGBA {
    unsigned char red, green, blue, alpha;
} ApeRGBA;

typedef struct AglVertex {
    float x, y, z;                  /* 0x00 */
    AglVtxRGBA color;               /* 0x0C */
    float u, v;                     /* 0x10 */
} AglVertex;

typedef struct AglPrimVertices {
    AglVertex *vertex;              /* 0x0 */
    unsigned short count;           /* 0x4 */
    unsigned short used;            /* 0x6 */
} AglPrimVertices;

typedef struct CollisionTriangle {
    unsigned short vertex[3];       /* 0x00 */
    char pad_06[0x46];
} CollisionTriangle;

typedef struct CollisionMesh {
    char pad_00[0x4];
    unsigned int triangleCount;     /* 0x04 */
    const VEC3 *vertices;           /* 0x08 */
    const CollisionTriangle *triangles; /* 0x0C */
} CollisionMesh;

typedef struct AglPrimCmndBuf AglPrimCmndBuf;
typedef struct AglMaterial AglMaterial;

extern AglPrimCmndBuf *_10AglPrimMgr$s_pCmndBuf;
extern const ApeRGBA _12ApeRGBAConst$ORANGE;

extern AglMaterial *GetDefaultMaterial__10AglPrimMgrb(int enable);
extern void AddMaterial__14AglPrimCmndBufP11AglMaterial(AglPrimCmndBuf *self, AglMaterial *material);
extern void Set__10AglVtxRGBARC7ApeRGBA(AglVtxRGBA *self, const ApeRGBA *color);
/* The writer is returned through the first argument. */
extern void BeginVertices__14AglPrimCmndBuf11AgxPrimTypei(AglPrimVertices *result,
    AglPrimCmndBuf *self, int type, int count);
extern void EndVertices__14AglPrimCmndBuf(AglPrimCmndBuf *self);

static __inline__ void SetVector(AVEC3 *out, float x, float y, float z)
{
    AVEC3 packed;

    packed.v.x = x;
    packed.v.y = y;
    packed.v.z = z;
    out->quad = packed.quad;
}

static __inline__ void SetPosition(AglPrimVertices *writer, const AVEC3 *pos)
{
    writer->vertex->x = pos->v.x;
    writer->vertex->y = pos->v.y;
    writer->vertex->z = pos->v.z;
}

static __inline__ void SetTexCoord(AglPrimVertices *writer, float u, float v)
{
    writer->vertex->u = u;
    writer->vertex->v = v;
}

static __inline__ void CopyColor(AglVtxRGBA *self, const AglVtxRGBA *other)
{
    self->red = other->red;
    self->green = other->green;
    self->blue = other->blue;
    self->alpha = other->alpha;
}

static __inline__ void NextVertex(AglPrimVertices *writer)
{
    writer->vertex++;
    writer->used++;
}

static __inline__ void PutVertex(AglPrimVertices *writer, const VEC3 *v, const AglVtxRGBA *color)
{
    AVEC3 pos;

    SetVector(&pos, v->x, v->y, v->z);
    SetPosition(writer, &pos);
    SetTexCoord(writer, 0.0f, 0.0f);
    CopyColor(&writer->vertex->color, color);
    NextVertex(writer);
}

void COLDRAW_Draw__FP13CollisionMeshUi(const CollisionMesh *mesh, unsigned int flags)
{
    AglPrimCmndBuf *buffer = _10AglPrimMgr$s_pCmndBuf;
    AglVtxRGBA color;
    const VEC3 *vertices;
    unsigned int i;

    AddMaterial__14AglPrimCmndBufP11AglMaterial(buffer, GetDefaultMaterial__10AglPrimMgrb(0));
    Set__10AglVtxRGBARC7ApeRGBA(&color, &_12ApeRGBAConst$ORANGE);
    vertices = mesh->vertices;
    for (i = 0; i < mesh->triangleCount; i++) {
        const CollisionTriangle *triangle = &mesh->triangles[i];
        AglPrimVertices writer;

        BeginVertices__14AglPrimCmndBuf11AgxPrimTypei(&writer, buffer, 1, 3);
        PutVertex(&writer, &vertices[triangle->vertex[0]], &color);
        PutVertex(&writer, &vertices[triangle->vertex[1]], &color);
        PutVertex(&writer, &vertices[triangle->vertex[2]], &color);
        EndVertices__14AglPrimCmndBuf(buffer);
    }
}
