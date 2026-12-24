/* COL_TestDownRayWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4 -- 1340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a point that moves straight down by at most a given distance
 * hits a mesh placed by a scaled matrix. The bounding box is tested first,
 * then every face; a shorter loop serves a matrix whose up axis is vertical.
 * The results of the box test and of the upright test are narrowed to a byte
 * before they are tested, as in the original code.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1147F0.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Plane {
    VEC3 normal;
    float distance;
} Plane;

typedef struct Face {
    char pad_00[8];
    Plane plane;
    Plane edges[3];
    int surface;
} Face;

typedef struct CollisionMesh {
    char pad_00[4];
    int count;
    char pad_08[4];
    Face *faces;
    char pad_10[0x28];
    VEC3 low;
    VEC3 high;
} CollisionMesh;

typedef struct Frame {
    VEC3 right;
    float pad_0C;
    VEC3 up;
    float pad_1C;
    VEC3 forward;
    float pad_2C;
    VEC3 pos;
    float pad_3C;
} Frame;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

extern float fabsf(float x);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const Frame *frame, const VEC3 *in);
extern int IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(float *result, const VEC3 *pos, float best, const VEC3 *center, const VEC3 *extent,
                       const VEC3 *right, const VEC3 *up, const VEC3 *forward, float scale);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Middle(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x * 0.5f;
    out->y = y * 0.5f;
    out->z = z * 0.5f;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return fabsf(a - b) < tolerance;
}

static __inline__ float EdgeDistance(const Face *face, int edge, float x, float y, float z)
{
    return x * face->edges[edge].normal.x + y * face->edges[edge].normal.y + z * face->edges[edge].normal.z
           + face->edges[edge].distance;
}

static __inline__ float NormalDot(const Face *face, float x, float y, float z)
{
    return x * face->plane.normal.x + y * face->plane.normal.y + z * face->plane.normal.z;
}

static __inline__ float FaceDistance(const Face *face, float x, float y, float z)
{
    return NormalDot(face, x, y, z) + face->plane.distance;
}

int COL_TestDownRayWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC3 *pos, float limit, const CollisionMesh *mesh, const Frame *frame)
{
    VEC4 center;
    VEC4 localCenter;
    VEC4 extent;
    VEC4 offset;
    float boxTime;
    float lengthSquared;
    float length;
    float inverse;
    float inverseSquared;
    float half;
    float x;
    float y;
    float z;
    const Face *face;
    const Face *end;

    lengthSquared = Dot(&frame->right, &frame->right);
    Middle((VEC3 *)&center, &mesh->low, &mesh->high);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((VEC3 *)&localCenter, frame, (VEC3 *)&center);
    Sub((VEC3 *)&extent, (VEC3 *)&center, &mesh->low);
    if (!(IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(&boxTime, pos, limit, (VEC3 *)&localCenter, (VEC3 *)&extent, &frame->right,
                      &frame->up, &frame->forward, lengthSquared) & 0xFF))
        return 0;
    length = sqrtf(lengthSquared);
    inverse = 1.0f / length;
    inverseSquared = inverse * inverse;
    Sub((VEC3 *)&offset, pos, &frame->pos);
    x = Dot((VEC3 *)&offset, &frame->right) * inverseSquared;
    y = Dot((VEC3 *)&offset, &frame->up) * inverseSquared;
    z = Dot((VEC3 *)&offset, &frame->forward) * inverseSquared;
    half = limit * inverse * 0.5f;
    face = mesh->faces;
    end = face + mesh->count;
    if (IsNear(frame->up.y, length, 0.001f) & 0xFF) {
        for (; face != end; face++) {
            float slope = face->plane.normal.y;
            float height;
            float below;

            if (fabsf(slope) < 0.0009765625f)
                continue;
            height = FaceDistance(face, x, y, z);
            height = height / slope;
            if (fabsf(height - half) > half)
                continue;
            below = y - height;
            if (EdgeDistance(face, 0, x, below, z) > 0.00001f)
                continue;
            if (EdgeDistance(face, 1, x, below, z) > 0.00001f)
                continue;
            if (EdgeDistance(face, 2, x, below, z) > 0.00001f)
                continue;
            return 1;
        }
    } else {
        float s = -inverse;
        float dx = s * frame->right.y;
        float dy = s * frame->up.y;
        float dz = s * frame->forward.y;

        for (; face != end; face++) {
            float speed = NormalDot(face, dx, dy, dz);
            float height;
            float px;
            float py;
            float pz;

            if (fabsf(speed) < 0.0009765625f)
                continue;
            height = FaceDistance(face, x, y, z);
            height = -height / speed;
            if (fabsf(height - half) > half)
                continue;
            px = x + height * dx;
            py = y + height * dy;
            pz = z + height * dz;
            if (EdgeDistance(face, 0, px, py, pz) > 0.00001f)
                continue;
            if (EdgeDistance(face, 1, px, py, pz) > 0.00001f)
                continue;
            if (EdgeDistance(face, 2, px, py, pz) > 0.00001f)
                continue;
            return 1;
        }
    }
    return 0;
}
