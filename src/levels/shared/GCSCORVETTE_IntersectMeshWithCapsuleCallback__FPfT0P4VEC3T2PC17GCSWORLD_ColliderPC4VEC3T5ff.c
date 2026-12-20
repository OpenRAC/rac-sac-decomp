/* GCSCORVETTE_IntersectMeshWithCapsuleCallback__FPfT0P4VEC3T2PC17GCSWORLD_ColliderPC4VEC3T5ff -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collision callback: builds the squared and plain length of the first matrix row,
 * asks the oriented-box ray test with the global body bounds, and only when it passes
 * forwards everything to the capsule-against-mesh intersection together with the
 * global record word.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_100528.c.
 */
typedef struct Body {
    char pad00[0x38];
    float mn[3];             /* 0x38 */
    float mx[3];             /* 0x44 */
} Body;

typedef struct Obj {
    float m[12];
} Obj;

extern float sqrtf(float x);
extern Body *D_L24_003A43F4;
extern int D_L24_003A3124;

extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
                       float *a0, float *a1, float *a2, float *a3, float *t0, float *t1,
                       float f12, float f13, Body *t2, Obj *t3, int stk);

unsigned char GCSCORVETTE_IntersectMeshWithCapsuleCallback__FPfT0P4VEC3T2PC17GCSWORLD_ColliderPC4VEC3T5ff(
                       float *p0, float *p1, float *p2, float *p3, char *sub,
                       float *p5, float *p6, float f12, float f13)
{
    Obj *o;
    Body *body;
    float *mn;
    float *mx;
    float len2;
    float len;
    int r;

    o = (Obj *)(sub - 0x368);
    body = D_L24_003A43F4;
    mn = body->mn;
    mx = body->mx;
    len2 = o->m[0] * o->m[0] + o->m[1] * o->m[1] + o->m[2] * o->m[2];
    len = sqrtf(len2);
    if ((unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(mn, mx, o->m, o->m + 3, o->m + 6, o->m + 9,
                                   p5, p6, f12, len2, f13 * len) == 0) {
        r = 0;
    } else {
        r = COL_IntersectCapsuleWithMesh__FPfT0P4VEC3T2PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T2(
                p0, p1, p2, p3, p5, p6, f12, f13, body, o, D_L24_003A3124);
    }
    return r;
}
