/* UnlockVerts__14AglSubMeshBase -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the vertex range of the sub-mesh is flagged as written by the CPU,
 * flushes that range from the data cache.
 *
 * Adapted from rac-sac-decomp src/levels/shared/UnlockVertices__15AglPrimMeshBase.c.
 */

typedef struct AglSubMeshBase {
    char pad_00[0x18];
    char *vertData;             /* 0x18 */
    unsigned int vertSizeFlags; /* 0x1C: low 28 bits size, top 4 bits flags */
} AglSubMeshBase;

extern void SyncDCache(void *start, void *end);

void UnlockVerts__14AglSubMeshBase(AglSubMeshBase *self)
{
    unsigned int sizeFlags = self->vertSizeFlags;

    if ((sizeFlags >> 28) & 2)
        SyncDCache(self->vertData, self->vertData + (sizeFlags & 0x0FFFFFFF));
}
