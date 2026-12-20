/* GCSWORLD_IntersectTieWithRayCallback__FPfP4VEC3PC17GCSWORLD_ColliderPC4VEC3T3f -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ray-intersection callback for a world tie: tests the ray against the tie's
 * oriented box, using the squared length of the owner's velocity, and on a hit
 * resolves it against the tie's collision mesh.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F9788.c.
 */
typedef struct CollisionMesh {
    char pad_00[0x38];
    float mins[3];
    float maxs[3];
} CollisionMesh;

typedef struct Obj {
    float x;
    float y;
    float z;
    char pad0C[0x58 - 0x0C];
    CollisionMesh *f58;
} Obj;

extern int TestOBBWithRayInternal__FPC4VEC3N70fff(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
                       float *g, float *h, float *out, float *d, float *e, float t,
                       CollisionMesh *world, float *c, int zero);

unsigned char GCSWORLD_IntersectTieWithRayCallback__FPfP4VEC3PC17GCSWORLD_ColliderPC4VEC3T3f(float *a0, float *a1, char *self, float *a3, float *a4, float f)
{
    float v2[4];
    Obj *o = (Obj *)(self - 0x5C);
    CollisionMesh *s1 = o->f58;
    float len2 = o->x * o->x + o->y * o->y + o->z * o->z;
    unsigned char ok;
    int r;

    ok = TestOBBWithRayInternal__FPC4VEC3N70fff(s1->mins, s1->maxs, (float *)o, (float *)(self - 0x50),
                                                (float *)(self - 0x44), (float *)(self - 0x38),
                                                a3, a4, f, len2, 0.0f);
    if (ok == 0) {
        r = 0;
    } else {
        r = COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
            a0, a1, v2, a3, a4, f, s1, (float *)o, 0);
    }
    return r;
}
