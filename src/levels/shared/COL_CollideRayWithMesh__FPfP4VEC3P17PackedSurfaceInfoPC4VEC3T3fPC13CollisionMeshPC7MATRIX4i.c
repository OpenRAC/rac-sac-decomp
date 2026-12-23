/* COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC7MATRIX4i -- 1208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray against a placed, uniformly scaled mesh: after a test against the mesh's
 * box the ray is brought into mesh space and tried on every triangle that has none of
 * the ignored surface flags. Reports the nearest hit's distance, normal and surface.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct PackedSurfaceInfo {
    unsigned char c[4];
} PackedSurfaceInfo;

typedef struct CollisionPlane {
    VEC3 normal; /* 0x0 */
    float d;     /* 0xC */
} CollisionPlane;

typedef struct CollisionTriangle {
    char pad_00[8];
    CollisionPlane plane;    /* 0x08 */
    CollisionPlane edges[3]; /* 0x18 */
    union {
        unsigned short flags;
        PackedSurfaceInfo info;
    } surface;               /* 0x48 */
} CollisionTriangle;

typedef struct CollisionMesh {
    char pad_00[4];
    int numTriangles;                   /* 0x04 */
    char pad_08[4];
    const CollisionTriangle *triangles; /* 0x0C */
    char pad_10[0x28];
    VEC3 mins;                          /* 0x38 */
    VEC3 maxs;                          /* 0x44 */
} CollisionMesh;

#define PLANE_DISTANCE(plane, px, py, pz) \
    ((px) * (plane).normal.x + (py) * (plane).normal.y + (pz) * (plane).normal.z + (plane).d)

extern float fabsf(float x);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int IntersectRayWithUniformOBB__FPfPC4VEC3T1fT1N41f(
    float *distance, const VEC3 *start, const VEC3 *direction, float length, const VEC3 *center,
    const VEC3 *halfSize, const VEC4 *right, const VEC4 *up, const VEC4 *forward, float scale2);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Middle(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, (a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ float Dot(const VEC3 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float LengthSquared(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC7MATRIX4i(
    float *distance, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *start, const VEC3 *direction,
    float length, const CollisionMesh *mesh, const MATRIX4 *matrix, int ignoredFlags)
{
    VEC3 center;
    VEC3 worldCenter;
    VEC3 halfSize;
    VEC3 offset;
    float boxDistance;
    float scale2 = LengthSquared(&matrix->right);
    float scale;
    float invScale;
    float invScale2;
    float dirX, dirY, dirZ;
    float startX, startY, startZ;
    float best;
    float half;
    const CollisionTriangle *hit;
    const CollisionTriangle *triangle;
    const CollisionTriangle *end;

    Middle(&center, &mesh->mins, &mesh->maxs);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&worldCenter, matrix, &center);
    Subtract(&halfSize, &center, &mesh->mins);
    if (!(unsigned char)IntersectRayWithUniformOBB__FPfPC4VEC3T1fT1N41f(
            &boxDistance, start, direction, length, &worldCenter, &halfSize, &matrix->right, &matrix->up,
            &matrix->forward, scale2))
        return 0;

    scale = sqrtf(scale2);
    Subtract(&offset, start, (const VEC3 *)&matrix->pos);
    invScale = 1.0f / scale;
    invScale2 = invScale * invScale;
    startX = Dot(&offset, &matrix->right) * invScale2;
    startY = Dot(&offset, &matrix->up) * invScale2;
    startZ = Dot(&offset, &matrix->forward) * invScale2;
    dirX = Dot(direction, &matrix->right) * invScale;
    dirY = Dot(direction, &matrix->up) * invScale;
    dirZ = Dot(direction, &matrix->forward) * invScale;
    best = length * invScale;
    half = best * 0.5f;
    hit = 0;
    triangle = mesh->triangles;
    end = triangle + mesh->numTriangles;

    for (; triangle != end; triangle++) {
        float normalX, normalY, normalZ;
        float slope;
        float height;
        float t;
        float x, y, z;

        if (triangle->surface.flags & ignoredFlags)
            continue;
        normalX = triangle->plane.normal.x;
        normalY = triangle->plane.normal.y;
        normalZ = triangle->plane.normal.z;
        slope = dirX * normalX + dirY * normalY + dirZ * normalZ;
        if (fabsf(slope) < 0.0009765625f)
            continue;
        height = startX * normalX + startY * normalY + startZ * normalZ + triangle->plane.d;
        t = -height / slope;
        if (fabsf(t - half) > half)
            continue;
        x = startX + t * dirX;
        y = startY + t * dirY;
        z = startZ + t * dirZ;
        if (PLANE_DISTANCE(triangle->edges[0], x, y, z) > 0.0f)
            continue;
        if (PLANE_DISTANCE(triangle->edges[1], x, y, z) > 0.0f)
            continue;
        if (PLANE_DISTANCE(triangle->edges[2], x, y, z) > 0.0f)
            continue;
        best = t;
        hit = triangle;
        half = best * 0.5f;
    }

    if (hit != 0) {
        *distance = best * scale;
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(normal, matrix, &hit->plane.normal);
        Scale(normal, normal, invScale);
        *surface = hit->surface.info;
        return 1;
    }
    return 0;
}
