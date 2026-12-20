/* GCSBOMBER_TestMeshWithCapsuleCallback__FPC17GCSWORLD_ColliderPC4VEC3T1ff -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a capsule against the bomber's collision box and then its mesh; returns whether they touch.
 */
/* Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100158.c. */
extern float sqrtf(float);

typedef struct CollisionMesh {
    char pad_00[0x38];
    float mins[3];              /* 0x38 */
    float maxs[3];              /* 0x44 */
} CollisionMesh;

extern float *D_L24_003A3124;
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_IntersectCapsuleWithMesh__FPfT0P4VEC3PC4VEC3T3ffPC13CollisionMeshPC8MATRIX43T2(
                       float *distance_squared, float *hit_travel, float *hit_point,
                       float *origin, float *direction, float travel, float radius,
                       CollisionMesh *mesh, float *matrix, float *scratch_vertices);
extern CollisionMesh *D_L24_003A43AC;

int GCSBOMBER_TestMeshWithCapsuleCallback__FPC17GCSWORLD_ColliderPC4VEC3T1ff(char *member, float *origin,
                          float *direction, float travel, float radius)
{
    float *matrix = (float *)(member - 0x180);
    CollisionMesh *mesh = D_L24_003A43AC;
    float *mins = mesh->mins;
    float *maxs = mesh->maxs;
    float length_squared = matrix[0] * matrix[0] + matrix[1] * matrix[1]
                         + matrix[2] * matrix[2];
    float length = sqrtf(length_squared);
    float hit_point[3];
    float distance_squared;
    float hit_travel;

    if ((unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(mins, maxs, matrix, (float *)(member - 0x174),
                                 (float *)(member - 0x168), (float *)(member - 0x15C),
                                 origin, direction, travel, length_squared, radius * length) == 0 ||
        COL_IntersectCapsuleWithMesh__FPfT0P4VEC3PC4VEC3T3ffPC13CollisionMeshPC8MATRIX43T2(
                     &distance_squared, &hit_travel, hit_point, origin, direction,
                     travel, radius, mesh, matrix, D_L24_003A3124) == 0)
        return 0;
    else
        return 1;
}
