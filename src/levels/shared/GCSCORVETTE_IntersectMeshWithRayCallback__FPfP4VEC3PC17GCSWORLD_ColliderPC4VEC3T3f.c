/* GCSCORVETTE_IntersectMeshWithRayCallback__FPfP4VEC3PC17GCSWORLD_ColliderPC4VEC3T3f -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ray-intersection callback for a corvette collider: tests the ray against the
 * collider's oriented box and, on a hit, collides it with the world mesh.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100430.c.
 */
typedef struct PackedSurfaceInfo {
    char pad_00[0x10];
} PackedSurfaceInfo;

typedef struct CollisionMesh {
    char pad_00[0x38];
    float mins[3];
    float maxs[3];
} CollisionMesh;

extern CollisionMesh *D_L24_003A43F4;
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
                       float *g, float *h, PackedSurfaceInfo *out, float *d, float *e, float t,
                       CollisionMesh *world, float *c, int zero);

unsigned char GCSCORVETTE_IntersectMeshWithRayCallback__FPfP4VEC3PC17GCSWORLD_ColliderPC4VEC3T3f(float *a0, float *a1, char *a2, float *a3, float *a4, float t)
{
    CollisionMesh *world = D_L24_003A43F4;
    PackedSurfaceInfo out;
    float *c = (float *)(a2 - 0x368);
    unsigned char ok;
    int ret;

    ok = TestOBBWithRayInternal__FPC4VEC3N70fff(world->mins, world->maxs, c, c + 3, c + 6, c + 9,
                                                a3, a4, t, c[0] * c[0] + c[1] * c[1] + c[2] * c[2], 0.0f);
    if (ok == 0) {
        ret = 0;
    } else {
        ret = COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
            a0, a1, &out, a3, a4, t, world, c, 0);
    }
    return ret;
}
