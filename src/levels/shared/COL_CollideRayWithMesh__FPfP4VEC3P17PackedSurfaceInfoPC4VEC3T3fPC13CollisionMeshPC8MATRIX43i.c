/* COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i -- 1208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first triangle of a placed collision mesh that a ray hits, after a
 * quick test against the bounding box of the mesh. Returns the distance, the
 * normal and the surface of the triangle.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 axisX;                     /* 0x00 */
    VEC3 axisY;                     /* 0x0C */
    VEC3 axisZ;                     /* 0x18 */
    VEC3 origin;                    /* 0x24 */
} MATRIX43;

typedef struct MATRIX3 MATRIX3;

typedef struct PackedSurfaceInfo {
    unsigned short flags;
    unsigned short field_02;
} __attribute__((packed)) PackedSurfaceInfo;

typedef struct Plane {
    VEC3 normal;
    float offset;                   /* 0x0C */
} Plane;

typedef struct CollisionTriangle {
    unsigned short indices[3];
    char pad_06[2];
    Plane face;                     /* 0x08 */
    Plane edges[3];                 /* 0x18 */
    PackedSurfaceInfo surface;      /* 0x48 */
} CollisionTriangle;

typedef struct CollisionMesh {
    char pad_00[4];
    int triangleCount;              /* 0x04 */
    const VEC3 *vertices;           /* 0x08 */
    const CollisionTriangle *triangles; /* 0x0C */
    char pad_10[0x28];
    VEC3 low;                       /* 0x38 */
    VEC3 high;                      /* 0x44 */
} CollisionMesh;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern int IntersectRayWithUniformOBB__FPfPC4VEC3T1fT1N41f(
    float *distance, const VEC3 *start, const VEC3 *direction, float length, const VEC3 *center,
    const VEC3 *halfSize, const VEC3 *axisX, const VEC3 *axisY, const VEC3 *axisZ,
    float scaleSquared);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot3(float ax, float ay, float az, float bx, float by, float bz)
{
    return ax * bx + ay * by + az * bz;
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

static __inline__ void Scale(VEC3 *v, float factor)
{
    v->x *= factor;
    v->y *= factor;
    v->z *= factor;
}

int COL_CollideRayWithMesh__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3T3fPC13CollisionMeshPC8MATRIX43i(
    float *distance, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *start,
    const VEC3 *direction, float length, const CollisionMesh *mesh, const MATRIX43 *matrix,
    int excluded)
{
    VEC3 center;
    VEC3 worldCenter;
    VEC3 halfSize;
    VEC3 offset;
    float boxDistance;
    unsigned char inBox;
    float scaleSquared, scale, inverse, inverseSquared;
    float dirX, dirY, dirZ, posX, posY, posZ;
    float limit, halfLimit, slope, height, t, x, y, z;
    const CollisionTriangle *triangle, *end, *hit;

    scaleSquared = Dot(&matrix->axisX, &matrix->axisX);
    Middle(&center, &mesh->low, &mesh->high);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&worldCenter, matrix, &center);
    Subtract(&halfSize, &center, &mesh->low);
    inBox = IntersectRayWithUniformOBB__FPfPC4VEC3T1fT1N41f(&boxDistance, start, direction, length,
            &worldCenter, &halfSize, &matrix->axisX, &matrix->axisY, &matrix->axisZ, scaleSquared);
    if (!inBox)
        return 0;

    scale = sqrtf(scaleSquared);
    Subtract(&offset, start, &matrix->origin);
    inverse = 1.0f / scale;
    inverseSquared = inverse * inverse;
    posX = Dot(&offset, &matrix->axisX) * inverseSquared;
    posY = Dot(&offset, &matrix->axisY) * inverseSquared;
    posZ = Dot(&offset, &matrix->axisZ) * inverseSquared;
    dirX = Dot(direction, &matrix->axisX) * inverse;
    dirY = Dot(direction, &matrix->axisY) * inverse;
    dirZ = Dot(direction, &matrix->axisZ) * inverse;
    limit = length * inverse;
    halfLimit = limit * 0.5f;

    hit = 0;
    triangle = mesh->triangles;
    end = triangle + mesh->triangleCount;
    for (; triangle != end; triangle++) {
        if (triangle->surface.flags & excluded)
            continue;
        slope = Dot3(dirX, dirY, dirZ, triangle->face.normal.x, triangle->face.normal.y, triangle->face.normal.z);
        if (fabsf(slope) < 0.0009765625f)
            continue;
        height = Dot3(posX, posY, posZ, triangle->face.normal.x, triangle->face.normal.y, triangle->face.normal.z) + triangle->face.offset;
        t = -height / slope;
        if (fabsf(t - halfLimit) > halfLimit)
            continue;
        x = posX + t * dirX;
        y = posY + t * dirY;
        z = posZ + t * dirZ;
        if (x * triangle->edges[0].normal.x + y * triangle->edges[0].normal.y
                + z * triangle->edges[0].normal.z + triangle->edges[0].offset > 0.0f)
            continue;
        if (x * triangle->edges[1].normal.x + y * triangle->edges[1].normal.y
                + z * triangle->edges[1].normal.z + triangle->edges[1].offset > 0.0f)
            continue;
        if (x * triangle->edges[2].normal.x + y * triangle->edges[2].normal.y
                + z * triangle->edges[2].normal.z + triangle->edges[2].offset > 0.0f)
            continue;
        limit = t;
        hit = triangle;
        halfLimit = limit * 0.5f;
    }
    if (hit != 0) {
        *distance = limit * scale;
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(normal, (const MATRIX3 *)matrix, &hit->face.normal);
        Scale(normal, inverse);
        *surface = hit->surface;
        return 1;
    }
    return 0;
}
