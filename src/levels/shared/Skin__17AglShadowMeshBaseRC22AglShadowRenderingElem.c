/* Skin__17AglShadowMeshBaseRC22AglShadowRenderingElem -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Transforms the scaled positions by the matrix of each vertex's first bone,
 * looked up through the bone palette when the mesh has one.
 */

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct AgxBuffer {
    unsigned char *data;            /* 0x0 */
    unsigned int size : 28;         /* 0x4 */
    unsigned int lock : 3;
    unsigned int dynamic : 1;
} AgxBuffer;

typedef struct SkinVertex {
    unsigned char bones[4];
    unsigned char weights[4];
} SkinVertex;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct BonePalette {
    unsigned char count;            /* 0x0 */
    unsigned char bones[0];         /* 0x1: variable length */
} BonePalette;

typedef struct AgxVertexDecl AgxVertexDecl;

typedef struct AglSubMesh {
    char pad_00[0x18];
    AgxBuffer vertexBuffer;         /* 0x18 */
    int numVertices;                /* 0x20 */
    AgxBuffer indexBuffer;          /* 0x24 */
    unsigned int numIndices;        /* 0x2C */
    AgxVertexDecl *vertexDecl;      /* 0x30 */
    SkinVertex *skin;               /* 0x34 */
    int primType;                   /* 0x38 */
    char pad_3C[4];
    BonePalette *palette;           /* 0x40 */
} AglSubMesh;

typedef struct AglShadowMeshBase {
    AglSubMesh *subMesh;            /* 0x0000 */
    char pad_0004[0x8000];
    void *facePlanes;               /* 0x8004 */
    unsigned short unk_8008;        /* 0x8008 */
    char pad_800A[2];
    AVec3 *positions;               /* 0x800C */
    AVec3 *skinnedPositions;        /* 0x8010 */
    unsigned short *faces;          /* 0x8014 */
    unsigned short numFaces;        /* 0x8018 */
    unsigned short numVertices;     /* 0x801A */
    char pad_801C[4];
    float radius;                   /* 0x8020 */
} AglShadowMeshBase;

typedef struct AglShadowRenderingElem {
    char pad_00[0x50];
    float scale;                    /* 0x50 */
    char pad_54[4];
    AMtx *matrices;                 /* 0x58 */
} AglShadowRenderingElem;

/* The C++ function takes the matrix by const reference; a struct this large passed by value travels as the same address. */
extern void Mul__5AVec3RC5AVec3RC4AMtx(AVec3 *out, const AVec3 *v, AMtx m);

static __inline__ void Scale(AVec3 *out, const AVec3 *v, float s)
{
    float x = v->x * s;
    float y = v->y * s;
    float z = v->z * s;

    out->x = x;
    out->y = y;
    out->z = z;
}

void Skin__17AglShadowMeshBaseRC22AglShadowRenderingElem(AglShadowMeshBase *self, const AglShadowRenderingElem *elem)
{
    AglSubMesh *sub = self->subMesh;
    float scale = elem->scale;
    int count = sub->numVertices;
    SkinVertex *skin = sub->skin;
    BonePalette *palette = sub->palette;
    AVec3 out;
    AVec3 pos;

    if (palette != 0) {
        int i;

        for (i = 0; i < count; i++) {
            Scale(&pos, &self->positions[i], scale);
            Mul__5AVec3RC5AVec3RC4AMtx(&out, &pos, elem->matrices[palette->bones[skin->bones[0]]]);
            self->skinnedPositions[i].x = out.x;
            self->skinnedPositions[i].y = out.y;
            self->skinnedPositions[i].z = out.z;
            skin++;
        }
    } else {
        int i;

        for (i = 0; i < count; i++) {
            Scale(&pos, &self->positions[i], scale);
            Mul__5AVec3RC5AVec3RC4AMtx(&out, &pos, elem->matrices[skin->bones[0]]);
            self->skinnedPositions[i].x = out.x;
            self->skinnedPositions[i].y = out.y;
            self->skinnedPositions[i].z = out.z;
            skin++;
        }
    }
}
