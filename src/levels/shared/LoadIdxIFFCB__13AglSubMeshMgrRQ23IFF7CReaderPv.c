/* LoadIdxIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the index chunk of a sub-mesh into a new index buffer and flushes it from
 * the data cache when the CPU has written it.
 */

typedef struct CReader CReader;

typedef struct AgxBuffer {
    void *data;                     /* 0x00 */
    unsigned int sizeFlags;         /* 0x04: low 28 bits size, top 4 bits flags */
} AgxBuffer;

typedef struct AglSubMesh {
    char pad_00[0x24];
    AgxBuffer indices;              /* 0x24 */
    int numIndices;                 /* 0x2C */
} AglSubMesh;

extern AglSubMesh *ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern unsigned int GetChunkSize__CQ23IFF7CReader(const CReader *self);
extern void Alloc__9AgxBufferUiUi(AgxBuffer *self, unsigned int size, unsigned int alignment);
extern unsigned int Read__Q23IFF7CReaderPvUi(CReader *self, void *data, unsigned int size);
extern void SyncDCache(void *start, void *end);

/* Marks the indices as being written by the CPU. */
static __inline__ void *LockIndices(AglSubMesh *mesh)
{
    AgxBuffer *buffer = &mesh->indices;

    buffer->sizeFlags = (buffer->sizeFlags & 0x8FFFFFFF) | 0x20000000;
    return mesh->indices.data;
}

/* Flushes the indices when the CPU has written them. */
static __inline__ void UnlockIndices(AglSubMesh *mesh)
{
    AgxBuffer *buffer = &mesh->indices;
    unsigned int sizeFlags = buffer->sizeFlags;

    if ((sizeFlags >> 28) & 2)
        SyncDCache(mesh->indices.data, (char *)mesh->indices.data + (sizeFlags & 0x0FFFFFFF));
}

int LoadIdxIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *object)
{
    AglSubMesh *mesh = ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(object, 2);
    unsigned int size = mesh->numIndices * sizeof(unsigned short);

    GetChunkSize__CQ23IFF7CReader(reader);
    Alloc__9AgxBufferUiUi(&mesh->indices, mesh->numIndices * sizeof(unsigned short), 0x40);
    Read__Q23IFF7CReaderPvUi(reader, LockIndices(mesh), size);
    UnlockIndices(mesh);
    return 1;
}
