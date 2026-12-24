/* COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4 -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a sphere touches a mesh placed by a scaled matrix: the sphere
 * is brought into mesh space, tested against the bounding box, then against
 * every triangle. The result of the box test is narrowed to a byte before it
 * is tested, as in the original code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_113618.c.
 */

extern float sqrtf(float x);

typedef struct Triangle {
    char pad_00[0x4C];
} Triangle;

typedef struct CollisionMesh {
    char pad_00[4];
    unsigned int count;
    float *vertices;
    Triangle *triangles;
    char pad_10[0x28];
    float min[3];
    float max[3];
} CollisionMesh;

extern int TestSphereWithAABBCE__FPC4VEC3fT0T0(float *local, float radius, float *center, float *extent);
extern int COL_TestSphereWithTri__FPC15ColFileTrianglePC4VEC3T1f(Triangle *triangle, float *vertices, float *local, float radius);

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ void Mid(float *c, float *e, float *lo, float *hi)
{
    float x;
    float y;
    float z;

    x = (lo[0] + hi[0]) * 0.5f;
    y = (lo[1] + hi[1]) * 0.5f;
    z = (lo[2] + hi[2]) * 0.5f;
    c[0] = x;
    c[1] = y;
    c[2] = z;
    e[0] = hi[0] - x;
    e[1] = hi[1] - y;
    e[2] = hi[2] - z;
}

static __inline__ int TouchesBox(float *local, float radius, CollisionMesh *mesh)
{
    float center[4];
    float extent[4];

    Mid(center, extent, mesh->min, mesh->max);
    return TestSphereWithAABBCE__FPC4VEC3fT0T0(local, radius, center, extent);
}

int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(float *pos, float radius, CollisionMesh *mesh, float *m)
{
    float d[4];
    float local[4];
    float inv;
    float inv2;
    float scaledRadius;
    Triangle *triangle;
    Triangle *end;
    float *vertices;

    inv = 1.0f / sqrtf(Dot3(m, m));
    Sub3(d, pos, &m[12]);
    inv2 = inv * inv;
    local[0] = Dot3(d, m) * inv2;
    local[1] = Dot3(d, &m[4]) * inv2;
    local[2] = Dot3(d, &m[8]) * inv2;
    scaledRadius = radius * inv;
    if ((unsigned char)TouchesBox(local, scaledRadius, mesh) == 0) {
        return 0;
    }
    triangle = mesh->triangles;
    end = triangle + mesh->count;
    vertices = mesh->vertices;
    for (; triangle != end; triangle++) {
        if (COL_TestSphereWithTri__FPC15ColFileTrianglePC4VEC3T1f(triangle, vertices, local, scaledRadius) != 0) {
            return 1;
        }
    }
    return 0;
}
