/* COL_TestSpheresWithMesh__FPC6SphereiPC13CollisionMeshPC7MATRIX4 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests an array of spheres against a collision mesh in turn and returns 1
 * as soon as one of them hits; returns 0 when none does.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_024BA0.c.
 */

typedef struct {
    float pos[3];                   /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const float *center,
    float radius, const void *mesh, const void *matrix);

int COL_TestSpheresWithMesh__FPC6SphereiPC13CollisionMeshPC7MATRIX4(const Sphere *spheres,
    int count, const void *mesh, const void *matrix)
{
    int i = 0;
    const Sphere *s;

    if (count > 0) {
        s = spheres;
        do {
            if (COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(s->pos, s->radius, mesh, matrix)) {
                return 1;
            }
            i++;
            s++;
        } while (i < count);
    }
    return 0;
}
