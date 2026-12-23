/* CreateWeightsFromDecl__14AglSubMeshBase -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the skinning weights of the sub-mesh from the bone index and weight elements
 * of its vertices, if it has any.
 */

typedef struct AgxBuffer {
    char *data;                     /* 0x00 */
    unsigned int sizeFlags;         /* 0x04: low 28 bits size, top 4 bits flags */
} AgxBuffer;

typedef struct AgxVertexElement {
    char pad_00[8];
    unsigned char offset;           /* 0x08 */
} AgxVertexElement;

typedef struct AgxVertexDecl {
    char pad_00[4];
    unsigned short stride : 15;     /* 0x04 */
    unsigned short flag : 1;
} AgxVertexDecl;

typedef struct VertexWeights {
    unsigned char bone;             /* 0x00 */
    char pad_01[3];
    unsigned char weight[4];        /* 0x04 */
} VertexWeights;

typedef struct AglSubMeshBase {
    char pad_00[0x18];
    AgxBuffer vertices;             /* 0x18 */
    unsigned int numVerts;          /* 0x20 */
    char pad_24[0xC];
    AgxVertexDecl *decl;            /* 0x30 */
    VertexWeights *weights;         /* 0x34 */
} AglSubMeshBase;

enum {
    USAGE_BLEND_WEIGHT = 1,
    USAGE_BLEND_INDICES = 7
};

extern AgxVertexElement *FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(
    AgxVertexDecl *self, int usage, unsigned int index);
extern int CreateWeights__14AglSubMeshBase(AglSubMeshBase *self);

extern void SyncDCache(void *start, void *end);

static __inline__ void *Lock(AgxBuffer *self, unsigned int lockType)
{
    self->sizeFlags = (self->sizeFlags & 0x8FFFFFFF) | (lockType << 28);
    return self->data;
}

/* Writes a buffer that was locked for writing back to memory. */
static __inline__ void Unlock(AgxBuffer *self)
{
    unsigned int sizeFlags = self->sizeFlags;

    if ((sizeFlags >> 28) & 2)
        SyncDCache(self->data, self->data + (sizeFlags & 0x0FFFFFFF));
}

void CreateWeightsFromDecl__14AglSubMeshBase(AglSubMeshBase *self)
{
    AgxVertexElement *indexElement =
        FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(self->decl, USAGE_BLEND_INDICES, 0);
    AgxVertexElement *weightElement =
        FindElement__13AgxVertexDecl18AgxVertexDeclUsageUi(self->decl, USAGE_BLEND_WEIGHT, 0);

    if (indexElement != 0) {
        unsigned char *vertices = Lock(&self->vertices, 1);

        if (vertices != 0) {
            unsigned char *bones;
            unsigned char *weights;
            unsigned int boneStride;
            unsigned int weightStride;
            unsigned short i;

            CreateWeights__14AglSubMeshBase(self);
            bones = vertices + indexElement->offset;
            weights = vertices + weightElement->offset;
            weightStride = self->decl->stride;
            boneStride = self->decl->stride;
            for (i = 0; i < self->numVerts; i++) {
                unsigned char *bone = bones + i * boneStride;
                unsigned char *weight = weights + i * weightStride;

                self->weights[i].bone = bone[0];
                self->weights[i].weight[0] = weight[0];
                self->weights[i].weight[1] = weight[1];
                self->weights[i].weight[2] = weight[2];
                self->weights[i].weight[3] = weight[3];
            }
            Unlock(&self->vertices);
        }
    }
}
