/* GCSBOMBER_TestMeshWithRayCallback__FPC17GCSWORLD_ColliderPC4VEC3T1f -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a swept ray against the bomber's box, and when the box is hit,
 * resolves the ray against the world collision mesh.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100078.c.
 */

typedef struct CollisionMesh {
    char pad_00[0x38];
    float mins[3];          /* 0x38 */
    float maxs[3];          /* 0x44 */
} CollisionMesh;

typedef struct PackedSurfaceInfo {
    char pad_00[0x10];
} PackedSurfaceInfo;

struct GCSWORLD_Collider;
struct MATRIX43;

extern CollisionMesh *D_L24_003A43AC;
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(const float *a, const float *b,
    const float *c, const float *d, const float *e, const float *f,
    const float *g, const float *h, float t, float len2, float zero);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
    float *hit_t, float *hit_pos, PackedSurfaceInfo *surf, const float *p1,
    const float *p2, float t, CollisionMesh *world, const float *c, int flags);

unsigned char GCSBOMBER_TestMeshWithRayCallback__FPC17GCSWORLD_ColliderPC4VEC3T1f(
    const struct GCSWORLD_Collider *collider, const float *p1, const float *p2, float t)
{
    CollisionMesh *world = D_L24_003A43AC;
    const float *c = (const float *)collider - 0x60;
    float len2;
    float hit_t;
    float hit_pos[3];
    PackedSurfaceInfo surf;
    unsigned char ok;
    int ret;

    len2 = c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
    ok = TestOBBWithRayInternal__FPC4VEC3N70fff(world->mins, world->maxs, c, c + 3,
        c + 6, c + 9, p1, p2, t, len2, 0.0f);
    if (ok == 0) {
        ret = 0;
    } else {
        ret = COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
            &hit_t, hit_pos, &surf, p1, p2, t, world, c, 0);
    }
    return ret;
}
