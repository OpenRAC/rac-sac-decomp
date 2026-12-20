/* GCSASTEROID_IntersectMeshWithSweptSphereCallback__FPfP4VEC3T1PC17GCSWORLD_ColliderPC4VEC3T4ff -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Squares the length of the record's step vector, tests the asteroid's
 * collision box with it and, when that passes, sweeps the sphere against
 * the mesh.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F99E0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} V3;

typedef struct {
    char pad_00[0x38];
    float mins[3];              /* 0x38 */
    float maxs[3];              /* 0x44 */
} CollisionMesh;

extern CollisionMesh *D_L24_003A43AC;
extern void *D_L24_003A3124;

extern float sqrtf(float x);
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_IntersectSweptSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T1(
                       float *r0, V3 *v0, V3 *v1, void *si, V3 *v2, V3 *v3,
                       float t0, float t1, CollisionMesh *world, float *mat, void *extra);

unsigned char GCSASTEROID_IntersectMeshWithSweptSphereCallback__FPfP4VEC3T1PC17GCSWORLD_ColliderPC4VEC3T4ff(
    float *p0, V3 *p1, V3 *p2, char *rec, V3 *p4, V3 *p5, float fa, float fb)
{
    float *v = (float *)(rec - 0x50);
    CollisionMesh *world = ((CollisionMesh **)v)[0x4C / 4];
    float *pa = world->mins;
    float *pb = world->maxs;
    float sum;
    float len;
    float tmp[4];
    unsigned char ok;
    int ret;

    sum = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    len = fb * sqrtf(sum);
    ok = TestOBBWithRayInternal__FPC4VEC3N70fff(pa, pb, v,
                                                (float *)(rec - 0x44), (float *)(rec - 0x38),
                                                (float *)(rec - 0x2C), (float *)p4, (float *)p5,
                                                fa, sum, len);
    if (ok == 0) {
        ret = 0;
    } else {
        ret = COL_IntersectSweptSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T1(
            p0, p1, p2, tmp, p4, p5, fa, fb, world, v, D_L24_003A3124);
    }
    return ret;
}
