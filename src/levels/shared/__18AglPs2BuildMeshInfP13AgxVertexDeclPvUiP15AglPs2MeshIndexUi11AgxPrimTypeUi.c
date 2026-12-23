/* __18AglPs2BuildMeshInfP13AgxVertexDeclPvUiP15AglPs2MeshIndexUi11AgxPrimTypeUi -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the PS2 mesh build helper: keeps the vertices and indices,
 * makes a plain index list when none is given, and looks up the elements of the
 * vertex declaration.
 */

struct AgxVertexDecl;
struct AgxVertexElement;
struct ApeMemStack;

typedef struct AglPs2MeshIndex {
    unsigned short vert : 15;
    unsigned short restart : 1;
} AglPs2MeshIndex;

typedef struct AglPs2BuildMeshInf {
    void *buffer;                           /* 0x00 */
    void *packet;                           /* 0x04 */
    void *vertices;                         /* 0x08 */
    AglPs2MeshIndex *indices;               /* 0x0C */
    unsigned char ownsIndices;              /* 0x10 */
    struct AgxVertexDecl *decl;             /* 0x14 */
    struct AgxVertexElement *position;      /* 0x18 */
    struct AgxVertexElement *color;         /* 0x1C */
    struct AgxVertexElement *texCoord;      /* 0x20 */
    struct AgxVertexElement *normal;        /* 0x24 */
    struct AgxVertexElement *boneIndices;   /* 0x28 */
    struct AgxVertexElement *boneWeights;   /* 0x2C */
    unsigned int numVertices;               /* 0x30 */
    unsigned int numIndices;                /* 0x34 */
    unsigned int numSent;                   /* 0x38 */
    unsigned char field_3C;                 /* 0x3C */
    unsigned char field_3D;                 /* 0x3D */
    unsigned int vuAddress;                 /* 0x40 */
    unsigned int firstVert;                 /* 0x44 */
    unsigned int packetVerts;               /* 0x48 */
    int field_4C;                           /* 0x4C */
    int primType;                           /* 0x50 */
    unsigned int field_54;                  /* 0x54 */
    int field_58;                           /* 0x58 */
} AglPs2BuildMeshInf;

extern void *memset(void *dst, int value, unsigned int size);
extern struct ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(struct ApeMemStack *self, unsigned int size);
extern struct AgxVertexElement *FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(
    struct AgxVertexDecl *self, int usage, unsigned int index);

AglPs2BuildMeshInf *
__18AglPs2BuildMeshInfP13AgxVertexDeclPvUiP15AglPs2MeshIndexUi11AgxPrimTypeUi(
    AglPs2BuildMeshInf *self, struct AgxVertexDecl *decl, void *vertices, unsigned int numVertices,
    AglPs2MeshIndex *indices, unsigned int numIndices, int primType, unsigned int field_54)
{
    memset(self, 0, sizeof(AglPs2BuildMeshInf));
    self->vertices = vertices;
    self->numIndices = numIndices;
    self->numVertices = numVertices;
    self->indices = indices;
    if (indices == 0) {
        unsigned int i;

        self->ownsIndices = 1;
        self->numIndices = numVertices;
        self->indices = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(),
                                               self->numIndices * sizeof(AglPs2MeshIndex));
        i = self->numIndices;
        while (i--) {
            self->indices[i].vert = i;
            self->indices[i].restart = 0;
        }
    }
    self->decl = decl;
    self->position = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(self->decl, 0, 0);
    self->color = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(self->decl, 3, 0);
    self->texCoord = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(self->decl, 8, 0);
    self->normal = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(self->decl, 2, 0);
    self->boneIndices = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(self->decl, 7, 0);
    self->boneWeights = FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(self->decl, 1, 0);
    self->primType = primType;
    self->field_54 = field_54;
    self->firstVert = 0;
    self->packetVerts = 0;
    self->field_3C = 0;
    self->field_3D = 0;
    return self;
}
