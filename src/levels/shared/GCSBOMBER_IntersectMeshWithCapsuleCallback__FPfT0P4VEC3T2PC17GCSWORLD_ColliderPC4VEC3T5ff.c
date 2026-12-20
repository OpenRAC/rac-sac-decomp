/* GCSBOMBER_IntersectMeshWithCapsuleCallback__FPfT0P4VEC3T2PC17GCSWORLD_ColliderPC4VEC3T5ff -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collision callback for the bomber: tests the collider's oriented box
 * against the ray, and only when that hits runs the capsule-versus-mesh
 * intersection with the global mesh record.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100528.c.
 */

struct VEC3;
struct MATRIX43;
struct GCSWORLD_Collider;

typedef struct CollisionMesh {
    char pad_00[0x38];
    float mins[3];              /* 0x38 */
    float maxs[3];              /* 0x44 */
} CollisionMesh;

extern float sqrtf(float x);
extern CollisionMesh *D_L24_003A43AC;
extern struct VEC3 *D_L24_003A3124;

extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
                       float *out0, float *out1, struct VEC3 *out2, struct VEC3 *out3,
                       const struct VEC3 *origin, const struct VEC3 *direction,
                       float travel, float radius_scale, const CollisionMesh *world,
                       const struct MATRIX43 *matrix, struct VEC3 *out4);

unsigned char GCSBOMBER_IntersectMeshWithCapsuleCallback__FPfT0P4VEC3T2PC17GCSWORLD_ColliderPC4VEC3T5ff(
    float *out0, float *out1, struct VEC3 *out2, struct VEC3 *out3,
    const struct GCSWORLD_Collider *collider, const struct VEC3 *origin,
    const struct VEC3 *direction, float travel, float radius_scale)
{
    float *o;
    CollisionMesh *world;
    float *mn;
    float *mx;
    float len2;
    float len;
    int r;

    o = (float *)((char *)collider - 0x180);
    world = D_L24_003A43AC;
    mn = world->mins;
    mx = world->maxs;
    len2 = o[0] * o[0] + o[1] * o[1] + o[2] * o[2];
    len = sqrtf(len2);
    if ((unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(mn, mx, o, o + 3, o + 6, o + 9,
                                                             (float *)origin, (float *)direction,
                                                             travel, len2, radius_scale * len) == 0) {
        r = 0;
    } else {
        r = COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
            out0, out1, out2, out3, origin, direction, travel, radius_scale, world,
            (const struct MATRIX43 *)o, D_L24_003A3124);
    }
    return r;
}
