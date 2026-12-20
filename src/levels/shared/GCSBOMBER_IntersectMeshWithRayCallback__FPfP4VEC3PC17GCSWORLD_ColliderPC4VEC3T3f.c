/* GCSBOMBER_IntersectMeshWithRayCallback__FPfP4VEC3PC17GCSWORLD_ColliderPC4VEC3T3f -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a ray against the bomber's collision box and, when it hits, collides it with the mesh.
 */
/* Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100430.c. */
typedef struct Vec4 {
    float f[4];
} Vec4;

typedef struct CollisionMesh {
    char pad_00[0x38];
    float mins[3];              /* 0x38 */
    float maxs[3];              /* 0x44 */
} CollisionMesh;

extern CollisionMesh *D_L24_003A43AC;
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
                       float *o0, Vec4 *o1, Vec4 *out2, float *g, float *h, float t,
                       CollisionMesh *world, float *c, int zero);

unsigned char GCSBOMBER_IntersectMeshWithRayCallback__FPfP4VEC3PC17GCSWORLD_ColliderPC4VEC3T3f(float *o0,
                          Vec4 *o1, float *base, float *a, float *b, float t)
{
    CollisionMesh *world = D_L24_003A43AC;
    Vec4 out2;
    float *c = base - 0x60;
    unsigned char ok;
    int ret;

    ok = TestOBBWithRayInternal__FPC4VEC3N70fff(world->mins, world->maxs, c, base - 0x5D, base - 0x5A, base - 0x57, a, b, t, c[0] * c[0] + c[1] * c[1] + c[2] * c[2], 0.0f);
    if (ok == 0)
        ret = 0;
    else
        ret = COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(o0, o1, &out2, a, b, t, world, c, 0);
    return ret;
}
