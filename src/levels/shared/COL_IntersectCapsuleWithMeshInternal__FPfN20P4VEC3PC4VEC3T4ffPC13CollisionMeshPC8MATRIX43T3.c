/* COL_IntersectCapsuleWithMeshInternal__FPfN20P4VEC3PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T3 -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the mesh triangle nearest to a capsule's axis, working in the space of
 * that axis. When it lies within the capsule radius the triangle is returned
 * with its barycentric weights, squared distance, distance along the axis and
 * contact point.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct {
    unsigned short vertex[3];       /* 0x00 */
    char pad_06[0x46];
} ColFileTriangle;                  /* 0x4C */

typedef struct {
    int vertexCount;                /* 0x00 */
    int triangleCount;              /* 0x04 */
    VEC3 *vertices;                 /* 0x08 */
    ColFileTriangle *triangles;     /* 0x0C */
} CollisionMesh;

extern void GetLocalToLineMatrix__FP8MATRIX43PC8MATRIX43PC4VEC3T2(MATRIX43 *out, const MATRIX43 *localToWorld, const VEC3 *origin, const VEC3 *dir);
extern void VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(VEC3 *out, const MATRIX43 *m, const VEC3 *v, int count);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern float COL_NearestPointOnSegmentAndMeshLocal__FPfPiT0fPC15ColFileTriangleiPC4VEC3f(
    float *along, int *index, float *weights, float halfLength, const ColFileTriangle *triangles,
    int triangleCount, const VEC3 *vertices, float maxDistSq);

const ColFileTriangle *COL_IntersectCapsuleWithMeshInternal__FPfN20P4VEC3PC4VEC3T4ffPC13CollisionMeshPC8MATRIX43T3(
    float *weights, float *distSq, float *along, VEC3 *point, const VEC3 *start, const VEC3 *dir,
    float length, float radius, const CollisionMesh *mesh, const MATRIX43 *localToWorld, VEC3 *lineVertices)
{
    VEC3 middle;
    MATRIX43 localToLine;
    float nearestAlong;
    int nearestIndex;
    const ColFileTriangle *triangles = mesh->triangles;
    const VEC3 *vertices = mesh->vertices;
    int triangleCount = mesh->triangleCount;
    int vertexCount = mesh->vertexCount;
    float halfLength = length * 0.5f;
    const ColFileTriangle *triangle;
    const VEC3 *a, *b, *c;
    float nearest;

    middle.x = start->x + dir->x * halfLength;
    middle.y = start->y + dir->y * halfLength;
    middle.z = start->z + dir->z * halfLength;
    GetLocalToLineMatrix__FP8MATRIX43PC8MATRIX43PC4VEC3T2(&localToLine, localToWorld, &middle, dir);
    VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(lineVertices, &localToLine, vertices, vertexCount);
    nearest = COL_NearestPointOnSegmentAndMeshLocal__FPfPiT0fPC15ColFileTriangleiPC4VEC3f(
        &nearestAlong, &nearestIndex, weights, halfLength, triangles, triangleCount, lineVertices, radius * radius);
    if (nearest > radius * radius)
        return 0;

    *distSq = nearest;
    *along = halfLength + nearestAlong;
    triangle = &triangles[nearestIndex];
    a = &vertices[triangle->vertex[0]];
    b = &vertices[triangle->vertex[1]];
    c = &vertices[triangle->vertex[2]];
    point->x = a->x * weights[0] + b->x * weights[1] + c->x * weights[2];
    point->y = a->y * weights[0] + b->y * weights[1] + c->y * weights[2];
    point->z = a->z * weights[0] + b->z * weights[1] + c->z * weights[2];
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(point, localToWorld, point);
    return triangle;
}
