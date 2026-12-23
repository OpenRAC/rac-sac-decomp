/* COL_CollideDownRayWithMeshFloor__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4
 * -- 1496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a point straight down in world space onto a mesh that is placed by a
 * scaled frame and finds the nearest face. It first tests the bounding box of
 * the mesh, then brings the point into mesh space and checks every face: the
 * face must not be parallel to the direction, the hit must lie within the
 * given distance and inside the three edge planes. When the up axis of the
 * frame is vertical a shorter loop is used that also skips faces steeper than
 * the limit. On a hit it writes the distance, the face normal in world space
 * and four bytes of surface data, and returns 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1152E0.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Plane {
    Vec3 normal;
    float distance;
} Plane;

typedef struct Surface {
    unsigned char bytes[4];
} Surface;

typedef struct Face {
    char pad_00[8];
    Plane plane;
    Plane edges[3];
    Surface surface;
} Face;

typedef struct Mesh {
    char pad_00[4];
    int count;
    char pad_08[4];
    Face *faces;
    char pad_10[0x28];
    Vec3 low;
    Vec3 high;
} Mesh;

typedef struct Frame {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 pos;
    float pad_3C;
} Frame;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern float fabsf(float x);
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *out, const Frame *frame, const Vec3 *in);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *out, const Frame *frame, const Vec3 *in);
extern int IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(float *result, const Vec3 *pos, float best, const Vec3 *center, const Vec3 *extent,
                       const Vec3 *right, const Vec3 *up, const Vec3 *forward, float scale);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Middle(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x * 0.5f;
    out->y = y * 0.5f;
    out->z = z * 0.5f;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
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

int COL_CollideDownRayWithMeshFloor__FPfP4VEC3P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4(float *time, Vec3 *normal, Surface *surface, const Vec3 *pos, const Mesh *mesh, const Frame *frame,
                float steepest)
{
    Vec4 center;
    Vec4 localCenter;
    Vec4 extent;
    Vec4 offset;
    float boxTime;
    float lengthSquared;
    float length;
    float inverse;
    float inverseSquared;
    float best;
    float halfBest;
    float x;
    float y;
    float z;
    const Face *face;
    const Face *end;
    const Face *hit;

    lengthSquared = Dot(&frame->right, &frame->right);
    Middle((Vec3 *)&center, &mesh->low, &mesh->high);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3((Vec3 *)&localCenter, frame, (Vec3 *)&center);
    Sub((Vec3 *)&extent, (Vec3 *)&center, &mesh->low);
    if (!(IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(&boxTime, pos, *time, (Vec3 *)&localCenter, (Vec3 *)&extent, &frame->right,
                      &frame->up, &frame->forward, lengthSquared) & 0xFF))
        return 0;
    length = sqrtf(lengthSquared);
    inverse = 1.0f / length;
    inverseSquared = inverse * inverse;
    Sub((Vec3 *)&offset, pos, &frame->pos);
    x = Dot((Vec3 *)&offset, &frame->right) * inverseSquared;
    y = Dot((Vec3 *)&offset, &frame->up) * inverseSquared;
    z = Dot((Vec3 *)&offset, &frame->forward) * inverseSquared;
    best = *time * inverse;
    halfBest = best * 0.5f;
    hit = 0;
    face = mesh->faces;
    end = face + mesh->count;
    if (IsNear(frame->up.y, length, 0.001f) & 0xFF) {
        for (; face != end; face++) {
            float slope = face->plane.normal.y;
            float height;
            float below;

            if (slope < steepest)
                continue;
            if (fabsf(slope) < 0.0009765625f)
                continue;
            height = FaceDistance(face, x, y, z);
            height = height / slope;
            if (fabsf(height - halfBest) > halfBest)
                continue;
            below = y - height;
            if (EdgeDistance(face, 0, x, below, z) > 0.0f)
                continue;
            if (EdgeDistance(face, 1, x, below, z) > 0.0f)
                continue;
            if (EdgeDistance(face, 2, x, below, z) > 0.0f)
                continue;
            best = height;
            halfBest = best * 0.5f;
            hit = face;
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
            if (fabsf(height - halfBest) > halfBest)
                continue;
            px = x + height * dx;
            py = y + height * dy;
            pz = z + height * dz;
            if (EdgeDistance(face, 0, px, py, pz) > 0.0f)
                continue;
            if (EdgeDistance(face, 1, px, py, pz) > 0.0f)
                continue;
            if (EdgeDistance(face, 2, px, py, pz) > 0.0f)
                continue;
            best = height;
            halfBest = best * 0.5f;
            hit = face;
        }
    }
    if (hit != 0) {
        *time = best * length;
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(normal, frame, &hit->plane.normal);
    Scale(normal, inverse);
    *surface = hit->surface;
    return 1;
    }
    return 0;
}
