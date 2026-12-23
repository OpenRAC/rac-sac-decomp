/* COL_CollideSphereWithMesh__FP4VEC3fPC13CollisionMeshPC7MATRIX4 -- 1068 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a sphere out of every triangle of a placed, uniformly scaled mesh that it
 * touches. Moves the given center and returns 1 when there was any contact.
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

typedef struct ColFileTriangle {
    char pad_00[8];
    VEC3 normal; /* 0x08 */
    char pad_14[0x38];
} ColFileTriangle;

typedef struct CollisionMesh {
    char pad_00[4];
    int numTriangles;                   /* 0x04 */
    const VEC3 *vertices;               /* 0x08 */
    const ColFileTriangle *triangles; /* 0x0C */
    char pad_10[0x28];
    VEC3 mins;                          /* 0x38 */
    VEC3 maxs;                          /* 0x44 */
} CollisionMesh;

extern float sqrtf(float x);
extern int COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f(
    VEC3 *closest, const ColFileTriangle *triangle, const VEC3 *vertices, const VEC3 *center, float radius);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Dot(const VEC3 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float LengthSquared3(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float LengthSquared(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

int COL_CollideSphereWithMesh__FP4VEC3fPC13CollisionMeshPC7MATRIX4(
    VEC3 *center, float worldRadius, const CollisionMesh *mesh, const MATRIX4 *matrix)
{
    VEC3 offset;
    VEC3 local;
    VEC3 closest;
    VEC3 separation;
    VEC3 push;
    float radius;
    float scale;
    float invScale;
    float invScale2;
    float distance2;
    int collided;
    const ColFileTriangle *triangle;
    const ColFileTriangle *end;
    const VEC3 *vertices;

    scale = sqrtf(LengthSquared(&matrix->right));
    invScale = 1.0f / scale;
    Subtract(&offset, center, (const VEC3 *)&matrix->pos);
    invScale2 = invScale * invScale;
    radius = worldRadius * invScale;
    local.x = Dot(&offset, &matrix->right) * invScale2;
    local.y = Dot(&offset, &matrix->up) * invScale2;
    local.z = Dot(&offset, &matrix->forward) * invScale2;

    if (!(local.x + radius < mesh->mins.x || local.y + radius < mesh->mins.y ||
          local.z + radius < mesh->mins.z || local.x - radius > mesh->maxs.x ||
          local.y - radius > mesh->maxs.y || local.z - radius > mesh->maxs.z)) {
        collided = 0;
        triangle = mesh->triangles;
        end = triangle + mesh->numTriangles;
        vertices = mesh->vertices;
        for (; triangle != end; triangle++) {
            if (COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f(
                    &closest, triangle, vertices, &local, radius)) {
                collided = 1;
                Subtract(&separation, &closest, &local);
                distance2 = LengthSquared3(&separation);
                if (distance2 > 1.00000011e-06f) {
                    AddScaled(&local, &local, &separation, 1.0f - radius * (1.0f / sqrtf(distance2)));
                } else {
                    push.x = Dot(&triangle->normal, &matrix->right);
                    push.y = Dot(&triangle->normal, &matrix->up);
                    push.z = Dot(&triangle->normal, &matrix->forward);
                    AddScaled(&local, &local, &push, radius * invScale2);
                }
            }
        }

        if (collided) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(center, matrix, &local);
            return 1;
        }
    }
    return 0;
}
