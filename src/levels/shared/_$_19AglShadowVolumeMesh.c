/* _$_19AglShadowVolumeMesh -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the shadow mesh base buffers when the first field is set, then
 * frees the volume mesh itself when the deleting flag is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_12ApePVSRegion.c.
 */

struct AglShadowMeshBase;

typedef struct AglShadowVolumeMesh {
    struct AglShadowMeshBase *mesh_00;  /* 0x00 */
} AglShadowVolumeMesh;

extern void _$_17AglShadowMeshBase(struct AglShadowMeshBase *mesh, int flags);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_19AglShadowVolumeMesh(AglShadowVolumeMesh *self, int flags)
{
    if (self->mesh_00 != 0) {
        _$_17AglShadowMeshBase(self->mesh_00, 3);
    }
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
