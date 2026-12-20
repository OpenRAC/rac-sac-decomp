/* GCSCORVETTE_TestMeshWithRayCallback__FPC17GCSWORLD_ColliderPC4VEC3T1f -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a swept ray against the corvette collider's oriented box and, on a box hit,
 * against the world collision mesh.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100078.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern char *D_L24_003A43F4;

extern int TestOBBWithRayInternal__FPC4VEC3N70fff(const VEC3 *mins, const VEC3 *maxs, const VEC3 *axis_x, const VEC3 *axis_y, const VEC3 *axis_z, const VEC3 *translation, const VEC3 *origin, const VEC3 *direction, float travel, float length_squared, float scaled_radius);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(float *t, VEC3 *normal, void *info, const VEC3 *origin, const VEC3 *direction, float travel, const char *mesh, const void *matrix, int flags);

unsigned char GCSCORVETTE_TestMeshWithRayCallback__FPC17GCSWORLD_ColliderPC4VEC3T1f(const char *self, const VEC3 *a, const VEC3 *b, float t)
{
    char *world = D_L24_003A43F4;
    const VEC3 *c = (const VEC3 *)(self - 0x368);
    VEC3 normal;
    char info[0x10];
    float hitT;
    unsigned char ok;
    int ret;

    ok = TestOBBWithRayInternal__FPC4VEC3N70fff((const VEC3 *)(world + 0x38), (const VEC3 *)(world + 0x44), c, (const VEC3 *)(self - 0x35C), (const VEC3 *)(self - 0x350), (const VEC3 *)(self - 0x344), a, b, t, c->x * c->x + c->y * c->y + c->z * c->z, 0.0f);
    if (ok == 0)
        ret = 0;
    else
        ret = COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(&hitT, &normal, info, a, b, t, world, (const void *)c, 0);
    return ret;
}
