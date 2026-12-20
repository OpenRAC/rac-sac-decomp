/* GCSASTEROID_IntersectMeshWithCapsuleCallback__FPfT0P4VEC3T2PC17GCSWORLD_ColliderPC4VEC3T5ff -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collision callback: steps back to the owning object, tests the capsule
 * against the object's oriented box, and when that passes intersects the
 * capsule with the mesh.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F9878.c.
 */

typedef struct Body {
    char pad00[0x38];
    float mn[3];                    /* 0x38 */
    float mx[3];                    /* 0x44 */
} Body;

typedef struct Obj {
    float m[12];                    /* 0x00: oriented box axes and centre */
    char pad30[0x4C - 0x30];
    Body *body;                     /* 0x4C */
} Obj;

struct GCSWORLD_Collider;

extern float sqrtf(float x);
extern float *D_L24_003A3124;
extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
                       float *outMin, float *outMax, void *outA, void *outB, void *p4, void *p5,
                       float travel, float radius, Body *body, Obj *o, float *p10);

unsigned char GCSASTEROID_IntersectMeshWithCapsuleCallback__FPfT0P4VEC3T2PC17GCSWORLD_ColliderPC4VEC3T5ff(
                       float *outMin, float *outMax, void *outA, void *outB,
                       const struct GCSWORLD_Collider *collider, float *rayOrigin, float *rayDir,
                       float travel, float radius)
{
    Obj *o;
    Body *body;
    float *mn;
    float *mx;
    float len2;
    float len;
    int r;

    o = (Obj *)((char *)collider - 0x50);
    body = o->body;
    mn = body->mn;
    mx = body->mx;
    len2 = o->m[0] * o->m[0] + o->m[1] * o->m[1] + o->m[2] * o->m[2];
    len = sqrtf(len2);
    if ((unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(mn, mx, o->m, o->m + 3, o->m + 6, o->m + 9, rayOrigin, rayDir, travel, len2, radius * len) == 0) {
        r = 0;
    } else {
        r = COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
            outMin, outMax, outA, outB, rayOrigin, rayDir, travel, radius, body, o, D_L24_003A3124);
    }
    return r;
}
