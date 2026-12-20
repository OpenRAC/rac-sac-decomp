/* GCSASTEROID_IntersectMeshWithRayCallback__FPfP4VEC3PC17GCSWORLD_ColliderPC4VEC3T3f -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F9788.c.
 *
 * Tests the asteroid's mesh bounds against the ray; when they are hit, runs
 * the ray collision against the mesh and returns whether it resolved.
 */

typedef struct CollisionMesh {
    char pad_00[0x38];
    float mins[3];
    float maxs[3];
} CollisionMesh;

struct Obj {
    float x;
    float y;
    float z;
    char pad0C[0x40];
    CollisionMesh *f4C;
};

extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                                                  float *axis_y, float *axis_z, float *translation,
                                                  float *origin, float *direction, float travel,
                                                  float length_squared, float scaled_radius);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
    float *a0, float *a1, float *a2, float *a3, float *t0, float f12,
    CollisionMesh *t1, struct Obj *t2, int t3);

unsigned char GCSASTEROID_IntersectMeshWithRayCallback__FPfP4VEC3PC17GCSWORLD_ColliderPC4VEC3T3f(
    float *a0, float *a1, char *self, float *a3, float *a4, float f)
{
    float v2[4];
    struct Obj *o = (struct Obj *)(self - 0x50);
    CollisionMesh *s1 = o->f4C;
    float len2 = o->x * o->x + o->y * o->y + o->z * o->z;
    int r;

    if ((unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(s1->mins, s1->maxs, (float *)o, (float *)(self - 0x44), (float *)(self - 0x38), (float *)(self - 0x2C), a3, a4, f, len2, 0.0f) == 0) {
        r = 0;
    } else {
        r = COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(a0, a1, v2, a3, a4, f, s1, o, 0);
    }
    return r;
}
