/* LoadVtxIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chunk callback: reads the vertex data of a submesh into a new buffer and
 * writes the data cache back.
 */

struct IFF7CReader;

typedef struct AgxBuffer {
    void *data;                             /* 0x00 */
    unsigned int size : 28;                 /* 0x04 */
    unsigned int flags : 3;
    unsigned int : 1;
} AgxBuffer;

typedef struct AglSubMesh {
    char pad_00[0x18];
    AgxBuffer vertices;                     /* 0x18 */
} AglSubMesh;

extern AglSubMesh *ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern unsigned int GetChunkSize__CQ23IFF7CReader(const struct IFF7CReader *self);
extern void Alloc__9AgxBufferUiUi(AgxBuffer *self, unsigned int size, unsigned int alignment);
extern unsigned int Read__Q23IFF7CReaderPvUi(struct IFF7CReader *self, void *data, unsigned int size);
extern void SyncDCache(void *start, void *end);

static __inline__ void AllocBuffer(AgxBuffer *self, unsigned int size, unsigned int alignment, unsigned int flags)
{
    Alloc__9AgxBufferUiUi(self, size, alignment);
    self->flags = flags;
}

static __inline__ void FlushBuffer(AgxBuffer *self)
{
    if (self->flags & 2) {
        SyncDCache(self->data, (char *)self->data + self->size);
    }
}

int LoadVtxIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(struct IFF7CReader *reader, void *object)
{
    AglSubMesh *mesh = ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(object, 2);
    unsigned int size = GetChunkSize__CQ23IFF7CReader(reader);

    AllocBuffer(&mesh->vertices, size, 0x40, 2);
    Read__Q23IFF7CReaderPvUi(reader, mesh->vertices.data, size);
    FlushBuffer(&mesh->vertices);
    return 1;
}
