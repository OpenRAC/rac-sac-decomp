/* UnlockIndices__14AglSubMeshBase -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the index range of the sub-mesh is flagged as written by the CPU,
 * flushes that range from the data cache.
 *
 * Adapted from rac-sac-decomp src/levels/shared/UnlockVertices__15AglPrimMeshBase.c.
 */

typedef struct AglSubMeshBase {
    char pad_00[0x24];
    char *idxData;              /* 0x24 */
    unsigned int idxSizeFlags;  /* 0x28: low 28 bits size, top 4 bits flags */
} AglSubMeshBase;

extern void SyncDCache(void *start, void *end);

void UnlockIndices__14AglSubMeshBase(AglSubMeshBase *self)
{
    unsigned int sizeFlags = self->idxSizeFlags;

    if ((sizeFlags >> 28) & 2)
        SyncDCache(self->idxData, self->idxData + (sizeFlags & 0x0FFFFFFF));
}
