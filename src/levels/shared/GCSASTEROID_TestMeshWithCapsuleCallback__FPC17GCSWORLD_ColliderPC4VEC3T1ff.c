/* GCSASTEROID_TestMeshWithCapsuleCallback__FPC17GCSWORLD_ColliderPC4VEC3T1ff -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a swept capsule against an asteroid's bounding box and, when that
 * hits, against the asteroid's collision mesh.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F94B0.c.
 */

extern float sqrtf(float);

typedef struct CollisionMesh {
    char pad_00[0x38];
    float mins[3];                  /* 0x38 */
    float maxs[3];                  /* 0x44 */
} CollisionMesh;

extern float *D_L24_003A3124;
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_IntersectCapsuleWithMesh__FPfT0P4VEC3PC4VEC3T3ffPC13CollisionMeshPC8MATRIX43T2(float *distance_squared, float *hit_travel, float *hit_point,
                       float *origin, float *direction, float travel, float radius,
                       CollisionMesh *mesh, float *matrix, float *scratch_vertices);

typedef struct Owner {
    float matrix[12];
    char pad_30[0x1C];
    CollisionMesh *mesh;
} Owner;

static __inline__ int TestBoxWithCapsule(float *mins, float *maxs, float *matrix,
                             float *origin, float *direction, float travel,
                             float radius)
{
    float length_squared;
    float length;

    length_squared = matrix[0] * matrix[0] + matrix[1] * matrix[1]
                   + matrix[2] * matrix[2];
    length = sqrtf(length_squared);
    return (unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(mins, maxs, matrix, matrix + 3, matrix + 6,
                                      matrix + 9, origin, direction, travel,
                                      length_squared, radius * length);
}

int GCSASTEROID_TestMeshWithCapsuleCallback__FPC17GCSWORLD_ColliderPC4VEC3T1ff(char *member, float *origin, float *direction, float travel,
                float radius)
{
    Owner *owner = (Owner *)(member - 0x50);
    CollisionMesh *mesh = owner->mesh;
    float hit_point[3];
    float distance_squared;
    float hit_travel;

    if (TestBoxWithCapsule(mesh->mins, mesh->maxs, owner->matrix, origin, direction,
               travel, radius) == 0 ||
        COL_IntersectCapsuleWithMesh__FPfT0P4VEC3PC4VEC3T3ffPC13CollisionMeshPC8MATRIX43T2(&distance_squared, &hit_travel, hit_point, origin, direction,
                    travel, radius, mesh, owner->matrix, D_L24_003A3124) == 0)
        return 0;
    return 1;
}
