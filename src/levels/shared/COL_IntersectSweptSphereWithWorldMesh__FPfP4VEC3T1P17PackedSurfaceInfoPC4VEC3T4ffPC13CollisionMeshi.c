/* COL_IntersectSweptSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshi -- 1268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps a sphere along a line through the world's collision mesh. The cells of the grid that the box
 * around the move touches are searched, triangles with a surface flag of the mask are left out. The
 * corners of each triangle are brought into the space of the line, scaled to a sphere of radius one; every
 * hit shortens the move. For the nearest hit it stores the distance, the point, the normal of the triangle
 * and its surface, and returns 1; otherwise it returns 0.
 *
 * ScaleAdd writes its result as an array of floats. The retail code reads the length again after the
 * second component, as the compiler does behind a write that may reach any float.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct PackedSurfaceInfo { unsigned char c[4]; } PackedSurfaceInfo;

typedef struct ColFileTriangle {
    unsigned short index[3];                /* 0x00 */
    unsigned short pad_06;
    VEC3 normal;                            /* 0x08 */
    char pad_14[0x34];
    union {
        PackedSurfaceInfo surface;
        unsigned short flags;
    } u;                                    /* 0x48 */
} ColFileTriangle;

typedef struct CollisionMesh {
    int vertexCount;                        /* 0x00 */
    int triangleCount;                      /* 0x04 */
    const VEC3 *vertices;                   /* 0x08 */
    const ColFileTriangle *triangles;       /* 0x0C */
    const unsigned short *cellCounts;       /* 0x10 */
    const unsigned short *const *cells;     /* 0x14 */
} CollisionMesh;

extern int COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(int *x0, int *x1, int *dx, int *y0, int *y1, int *dy,
    int *z0, int *z1, const CollisionMesh *mesh, const VEC3 *lo, const VEC3 *hi);

extern void GetWorldToLineMatrix__FP7MATRIX4PC4VEC3T1(MATRIX4 *out, const VEC3 *origin, const VEC3 *direction);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);

extern int IntersectSweptSphereWithTriangleLocal__FPfT0fPC4VEC3N23(float *distance, float *weights, float length,
    const VEC3 *a, const VEC3 *b, const VEC3 *c);

/* Makes a row of the matrix longer or shorter; its fourth element stays. */
static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* out = a + b * s. */
static __inline__ void ScaleAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    float *result = &out->x;

    result[0] = a->x + b->x * s;
    result[1] = a->y + b->y * s;
    result[2] = a->z + b->z * s;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* The box around two points. */
static __inline__ void GetBox(VEC3 *lo, VEC3 *hi, const VEC3 *a, const VEC3 *b)
{
    if (b->x > a->x) {
        lo->x = a->x;
        hi->x = b->x;
    } else {
        lo->x = b->x;
        hi->x = a->x;
    }
    if (b->y > a->y) {
        lo->y = a->y;
        hi->y = b->y;
    } else {
        lo->y = b->y;
        hi->y = a->y;
    }
    if (b->z > a->z) {
        lo->z = a->z;
        hi->z = b->z;
    } else {
        lo->z = b->z;
        hi->z = a->z;
    }
}

/* Moves the sides of a box outward. */
static __inline__ void Grow(VEC3 *lo, VEC3 *hi, float r)
{
    lo->x -= r;
    lo->y -= r;
    lo->z -= r;
    hi->x += r;
    hi->y += r;
    hi->z += r;
}

int COL_IntersectSweptSphereWithWorldMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshi(float *distance,
    VEC3 *point, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *start, const VEC3 *direction, float length,
    float radius, const CollisionMesh *mesh, int mask)
{
    VEC3 end;
    VEC3 lo;
    VEC3 hi;
    MATRIX4 toLine;
    float weights[3];
    VEC3 a, b, c;
    int x0, x1, dx, y0, y1, dy, z0, z1;
    const ColFileTriangle *hit;
    const ColFileTriangle *triangles;
    const VEC3 *vertices;
    float inverse;
    int x, y, z, i, row;

    ScaleAdd(&end, start, direction, length);
    GetBox(&lo, &hi, start, &end);
    Grow(&lo, &hi, radius);
    if (!COL_GetMeshGridRange__FPiN70PC13CollisionMeshPC4VEC3T9(&x0, &x1, &dx, &y0, &y1, &dy, &z0, &z1, mesh, &lo, &hi))
        return 0;
    inverse = 1.0f / radius;
    GetWorldToLineMatrix__FP7MATRIX4PC4VEC3T1(&toLine, start, direction);
    for (row = 0; row < 4; row++)
        Scale((VEC3 *)&toLine.row[row], inverse);
    length *= inverse;
    hit = 0;
    triangles = mesh->triangles;
    vertices = mesh->vertices;
    for (x = x0; x != x1; x += dx) {
        for (y = y0; y != y1; y += dy) {
            const unsigned short *counts = mesh->cellCounts + (x + y);
            const unsigned short *const *cells = mesh->cells + (x + y);

            for (z = z0; z != z1; z++) {
                int count = counts[z];
                const unsigned short *cell = cells[z];

                for (i = 0; i < count; i++) {
                    const ColFileTriangle *triangle = &triangles[cell[i]];

                    if (!(triangle->u.flags & mask)) {
                        const VEC3 *v0 = &vertices[triangle->index[0]];
                        const VEC3 *v1 = &vertices[triangle->index[1]];
                        const VEC3 *v2 = &vertices[triangle->index[2]];

                        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&a, &toLine, v0);
                        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&b, &toLine, v1);
                        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&c, &toLine, v2);
                        if (IntersectSweptSphereWithTriangleLocal__FPfT0fPC4VEC3N23(&length, weights, length, &a, &b, &c))
                            hit = triangle;
                    }
                }
            }
        }
    }
    if (hit) {
        const VEC3 *a = &vertices[hit->index[0]];
        const VEC3 *b = &vertices[hit->index[1]];
        const VEC3 *c = &vertices[hit->index[2]];
        float u = weights[0];
        float v = weights[1];
        float w = weights[2];

        point->x = a->x * u + b->x * v + c->x * w;
        point->y = a->y * u + b->y * v + c->y * w;
        point->z = a->z * u + b->z * v + c->z * w;
        Copy(normal, &hit->normal);
        *distance = length * radius;
        *surface = hit->u.surface;
        return 1;
    }
    return 0;
}
