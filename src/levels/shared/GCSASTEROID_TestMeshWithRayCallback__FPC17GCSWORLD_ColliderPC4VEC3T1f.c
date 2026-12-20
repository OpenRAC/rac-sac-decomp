/* GCSASTEROID_TestMeshWithRayCallback__FPC17GCSWORLD_ColliderPC4VEC3T1f -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ray test callback for an asteroid collider: first tests the ray against the
 * mesh's oriented bounding box, and only when it hits collides the ray with
 * the collision mesh itself; returns whether the mesh was hit.
 */
/* Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0F93D8.c. */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;
typedef struct PackedSurfaceInfo PackedSurfaceInfo;
typedef struct GCSWORLD_Collider GCSWORLD_Collider;

typedef struct CollisionMesh {
    char pad_00[0x38];
    VEC3 mins;      /* 0x38 */
    VEC3 maxs;      /* 0x44 */
} CollisionMesh;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

/* The asteroid that owns the collider: the collider sits at 0x50. */
typedef struct GCSASTEROID {
    MATRIX43 mtx;           /* 0x00 */
    char pad_30[0x1C];
    CollisionMesh *mesh;    /* 0x4C */
} GCSASTEROID;

extern int TestOBBWithRayInternal__FPC4VEC3N70fff(const VEC3 *mins, const VEC3 *maxs, const VEC3 *axis_x,
                       const VEC3 *axis_y, const VEC3 *axis_z, const VEC3 *translation,
                       const VEC3 *origin, const VEC3 *direction, float travel,
                       float length_squared, float scaled_radius);
extern int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(float *t, VEC3 *point, PackedSurfaceInfo *info, const VEC3 *origin, const VEC3 *direction, float travel, const CollisionMesh *mesh, const MATRIX43 *mtx, int flags);

unsigned char GCSASTEROID_TestMeshWithRayCallback__FPC17GCSWORLD_ColliderPC4VEC3T1f(const GCSWORLD_Collider *collider, const VEC3 *origin, const VEC3 *direction, float travel)
{
    VEC3 point;
    float info[4];
    float t[4];
    GCSASTEROID *o = (GCSASTEROID *)((char *)collider - 0x50);
    CollisionMesh *mesh = o->mesh;
    float len2 = o->mtx.row[0].x * o->mtx.row[0].x + o->mtx.row[0].y * o->mtx.row[0].y + o->mtx.row[0].z * o->mtx.row[0].z;
    int r;

    if ((unsigned char)TestOBBWithRayInternal__FPC4VEC3N70fff(&mesh->mins, &mesh->maxs, &o->mtx.row[0], &o->mtx.row[1], &o->mtx.row[2], &o->mtx.row[3], origin, direction, travel, len2, 0.0f) == 0) {
        r = 0;
    } else {
        r = COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(t, &point, (PackedSurfaceInfo *)info, origin, direction, travel, mesh, &o->mtx, 0);
    }
    return r;
}
