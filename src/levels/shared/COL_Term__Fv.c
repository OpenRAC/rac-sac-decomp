/* COL_Term__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the collision system down and frees the surface type table.
 */

extern int D_L01_0027DEAC;
extern int G_nCollisionSurfaceTypes;
extern void *G_collisionSurfaceTypeDefs;
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

void COL_Term__Fv(void)
{
    D_L01_0027DEAC = 0;
    G_nCollisionSurfaceTypes = 0;
    if (G_collisionSurfaceTypeDefs != 0) {
        _Free__6ApeMemPv10ApeMemPool(G_collisionSurfaceTypeDefs, 0);
        G_collisionSurfaceTypeDefs = 0;
    }
}
