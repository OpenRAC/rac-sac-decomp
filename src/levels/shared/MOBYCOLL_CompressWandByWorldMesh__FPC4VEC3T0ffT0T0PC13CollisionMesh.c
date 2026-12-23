/* MOBYCOLL_CompressWandByWorldMesh__FPC4VEC3T0ffT0T0PC13CollisionMesh -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the grid cells around a box and shortens a wand by every triangle in them.
 * Returns the length that is left.
 * Adapted from rac-sac-decomp src/levels/shared/MOBYCOLL_CompressSnowmanByWorldMesh__FPC4VEC3T0fffT0T0PC13CollisionMeshi.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ColFileTriangle {
    char pad_00[0x4C];
} ColFileTriangle;

typedef struct CollisionMesh {
    char pad_00[8];
    VEC3 *verts;                            /* 0x08 */
    ColFileTriangle *triangles;             /* 0x0C */
    unsigned short *counts;                 /* 0x10 */
    unsigned short **lists;                 /* 0x14 */
} CollisionMesh;

extern int COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(int *x0, int *x1, int *xStep, int *y0, int *y1,
    int *yStep, int *z0, int *z1, const CollisionMesh *mesh, const VEC3 *min, const VEC3 *max);
extern float MOBYCOLL_CompressWandByTriangle__FPC4VEC3T0ffPC15ColFileTriangleT0(const VEC3 *start, const VEC3 *dir,
    float length, float radius, const ColFileTriangle *triangle, const VEC3 *verts);

float MOBYCOLL_CompressWandByWorldMesh__FPC4VEC3T0ffT0T0PC13CollisionMesh(const VEC3 *start, const VEC3 *dir,
    float length, float radius, const VEC3 *min, const VEC3 *max, const CollisionMesh *mesh)
{
    int x0;
    int x1;
    int xStep;
    int y0;
    int y1;
    int yStep;
    int z0;
    int z1;
    int x;
    int y;
    int z;
    int i;

    if (COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(&x0, &x1, &xStep, &y0, &y1, &yStep, &z0, &z1, mesh,
            min, max)) {
        ColFileTriangle *triangles = mesh->triangles;
        VEC3 *verts = mesh->verts;

        for (x = x0; x != x1; x += xStep) {
            for (y = y0; y != y1; y += yStep) {
                unsigned short *counts = mesh->counts + (x + y);
                unsigned short **lists = mesh->lists + (x + y);

                for (z = z0; z != z1; z++) {
                    int count = counts[z];
                    unsigned short *list = lists[z];

                    for (i = 0; i < count; i++) {
                        length = MOBYCOLL_CompressWandByTriangle__FPC4VEC3T0ffPC15ColFileTriangleT0(start, dir,
                            length, radius, &triangles[list[i]], verts);
                    }
                }
            }
        }
    }
    return length;
}
