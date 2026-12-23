/* MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Intersects a parabola with the world mesh and then with the objects in the
 * grid; reports the time of the nearest hit, its position and its surface.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct CollisionMesh CollisionMesh;

typedef struct {
    short unk_00;
    short unk_02;
} PackedSurfaceInfo;

typedef struct {
    VEC3 pos;                   /* 0x00 */
    PackedSurfaceInfo surface;  /* 0x0C */
    void *object;               /* 0x10 */
    int kind;                   /* 0x14 */
} CollSurfaceInfo;

extern CollisionMesh *G_pPrimaryCollisionMesh;

extern void GetAABBFromParabola__FP4VEC3T0PC4VEC3N22ff(VEC3 *min, VEC3 *max, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float from, float to);
extern void GetPlaneFromParabola__FP4VEC3PfPC4VEC3N22(VEC3 *normal, float *distance, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration);
extern int COL_CollideParabolaWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3N24ffT4N24fPC13CollisionMesh(float *time, VEC3 *pos, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float from, float to, const VEC3 *min, const VEC3 *max, const VEC3 *planeNormal, float planeDistance, const CollisionMesh *mesh);
extern int MOBYCOLL_CollideParabolaWithGrid__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffT3N23fii(float *time, VEC3 *pos, CollSurfaceInfo *info, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float from, float to, const VEC3 *min, const VEC3 *max, const VEC3 *planeNormal, float planeDistance, int a, int b);

int MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(float *outTime, VEC3 *pos, CollSurfaceInfo *info, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float from, float to, int a, int b)
{
    VEC3 min;
    VEC3 max;
    VEC3 planeNormal;
    float planeDistance;
    int hit;

    GetAABBFromParabola__FP4VEC3T0PC4VEC3N22ff(&min, &max, start, velocity, acceleration, from, to);
    GetPlaneFromParabola__FP4VEC3PfPC4VEC3N22(&planeNormal, &planeDistance, start, velocity, acceleration);
    hit = COL_CollideParabolaWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3N24ffT4N24fPC13CollisionMesh(
        &to, pos, &info->pos, &info->surface, start, velocity, acceleration, from, to, &min, &max,
        &planeNormal, planeDistance, G_pPrimaryCollisionMesh);
    if (MOBYCOLL_CollideParabolaWithGrid__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffT3N23fii(
            &to, pos, info, start, velocity, acceleration, from, to, &min, &max,
            &planeNormal, planeDistance, a, b)) {
        hit = 1;
    }
    if (hit) {
        *outTime = to;
    }
    return hit;
}
