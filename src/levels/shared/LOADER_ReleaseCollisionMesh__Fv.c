/* LOADER_ReleaseCollisionMesh__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates and releases the primary collision mesh, then clears the pointer.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_12A798.c.
 */

struct CollisionMesh;

extern struct CollisionMesh *G_pPrimaryCollisionMesh;
extern void COLDRAW_Term__FP13CollisionMesh(struct CollisionMesh *mesh);
extern void COL_ReleaseMesh__FP13CollisionMesh(struct CollisionMesh *mesh);

void LOADER_ReleaseCollisionMesh__Fv(void)
{
    if (G_pPrimaryCollisionMesh != 0) {
        COLDRAW_Term__FP13CollisionMesh(G_pPrimaryCollisionMesh);
        COL_ReleaseMesh__FP13CollisionMesh(G_pPrimaryCollisionMesh);
        G_pPrimaryCollisionMesh = 0;
    }
}
