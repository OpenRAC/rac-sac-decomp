/* COL_IntersectSweptSphereWithMeshInternal__FPfT0P4VEC3P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC7MATRIX4T2 -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a sphere along a line through a collision mesh. The vertices are brought
 * into the space of the line, scaled to a sphere of radius one; the first
 * triangle hit is returned with the point, the surface and the distance.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct PackedSurfaceInfo {
    unsigned char c[4];
} PackedSurfaceInfo;

typedef struct ColFileTriangle {
    unsigned short index[3]; /* 0x00 */
    char pad_06[0x42];
    PackedSurfaceInfo surface; /* 0x48 */
} ColFileTriangle;

typedef struct CollisionMesh {
    int vertexCount;            /* 0x00 */
    int triangleCount;          /* 0x04 */
    const VEC3 *vertices;       /* 0x08 */
    const ColFileTriangle *triangles; /* 0x0C */
} CollisionMesh;

extern void GetLocalToLineMatrix__FP7MATRIX4PC7MATRIX4PC4VEC3T2(MATRIX4 *out, const MATRIX4 *matrix, const VEC3 *start,
    const VEC3 *end);
extern void VEC_MulMat4Vec3Array__FP4VEC3PC7MATRIX4PC4VEC3i(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in, int count);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *in);
extern const ColFileTriangle *COL_IntersectSweptSphereWithMeshLocal__FPfT0fPC15ColFileTriangleiPC4VEC3(float *distance,
    float *weights, float length, const ColFileTriangle *triangles, int triangleCount, const VEC3 *vertices);

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

const ColFileTriangle *
COL_IntersectSweptSphereWithMeshInternal__FPfT0P4VEC3P17PackedSurfaceInfoPC4VEC3T4ffPC13CollisionMeshPC7MATRIX4T2(
    float *weights, float *distance, VEC3 *point, PackedSurfaceInfo *surface, const VEC3 *start, const VEC3 *end,
    float length, float radius, const CollisionMesh *mesh, const MATRIX4 *matrix, VEC3 *lineVertices)
{
    MATRIX4 toLine;
    float inverse = 1.0f / radius;
    int vertexCount = mesh->vertexCount;
    int triangleCount = mesh->triangleCount;
    const VEC3 *vertices = mesh->vertices;
    const ColFileTriangle *triangles = mesh->triangles;
    const ColFileTriangle *triangle;
    int i;

    GetLocalToLineMatrix__FP7MATRIX4PC7MATRIX4PC4VEC3T2(&toLine, matrix, start, end);
    for (i = 0; i < 4; i++) {
        Scale((VEC3 *)&toLine.row[i], inverse);
    }
    VEC_MulMat4Vec3Array__FP4VEC3PC7MATRIX4PC4VEC3i(lineVertices, &toLine, vertices, vertexCount);
    length *= inverse;
    triangle = COL_IntersectSweptSphereWithMeshLocal__FPfT0fPC15ColFileTriangleiPC4VEC3(&length, weights, length,
        triangles, triangleCount, lineVertices);
    if (triangle != 0) {
        const VEC3 *a = &vertices[triangle->index[0]];
        const VEC3 *b = &vertices[triangle->index[1]];
        const VEC3 *c = &vertices[triangle->index[2]];
        float u = weights[0];
        float v = weights[1];
        float w = weights[2];

        point->x = a->x * u + b->x * v + c->x * w;
        point->y = a->y * u + b->y * v + c->y * w;
        point->z = a->z * u + b->z * v + c->z * w;
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(point, matrix, point);
        *surface = triangle->surface;
        *distance = length * radius;
    }
    return triangle;
}
