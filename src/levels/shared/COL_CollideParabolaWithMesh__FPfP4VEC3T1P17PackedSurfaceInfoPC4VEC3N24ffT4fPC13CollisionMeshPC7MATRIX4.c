/* COL_CollideParabolaWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3N24ffT4fPC13CollisionMeshPC7MATRIX4 -- 1720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows a sphere along a parabola through a placed collision mesh. On a hit,
 * returns the time, the position, the normal and the surface of the first
 * triangle in world space.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct PackedSurfaceInfo {
    unsigned char c[4];
} PackedSurfaceInfo;

typedef struct CollisionVertex CollisionVertex;

typedef struct CollisionTriangle {
    char pad_00[0x8];
    VEC3 normal; /* 0x08 */
    char pad_14[0x34];
    PackedSurfaceInfo surface; /* 0x48 */
} CollisionTriangle;

typedef struct CollisionMesh {
    char pad_00[0x4];
    int triangleCount; /* 0x04 */
    const CollisionVertex *vertices; /* 0x08 */
    const CollisionTriangle *triangles; /* 0x0C */
    char pad_10[0x4C];
    VEC3 center; /* 0x5C */
    float radius; /* 0x68 */
} CollisionMesh;

extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m,
                                                          const VEC3 *v);
extern int ClipParabolaBySphere__FPfT0PC4VEC3N22fT2f(float *enter, float *leave, const VEC3 *start,
                                                     const VEC3 *velocity,
                                                     const VEC3 *acceleration, float duration,
                                                     const VEC3 *center, float radius);
extern int func_L01_1932D0(float *time, VEC3 *position, const VEC3 *start, const VEC3 *velocity,
                           const VEC3 *acceleration, float radius, float duration,
                           const VEC3 *planeNormal, float planeDistance,
                           const CollisionTriangle *triangle, const CollisionVertex *vertices);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Max(float a, float b)
{
    if (a < b) {
        a = b;
    }
    return a;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Multiply(VEC3 *out, float scale, const VEC3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Adds a scaled vector to another one. */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Evaluates a parabola at a time. */
static __inline__ void ParabolaPosition(VEC3 *out, const VEC3 *start, const VEC3 *velocity,
                                        const VEC3 *acceleration, float time)
{
    float half = time * 0.5f * time;

    out->x = start->x + velocity->x * time + acceleration->x * half;
    out->y = start->y + velocity->y * time + acceleration->y * half;
    out->z = start->z + velocity->z * time + acceleration->z * half;
}

/* Turns a world vector into the space of a uniformly scaled matrix. */
static __inline__ void ToLocal(VEC3 *out, const MATRIX4 *m, const VEC3 *v, float scale)
{
    out->x = Dot(v, (const VEC3 *)&m->right) * scale;
    out->y = Dot(v, (const VEC3 *)&m->up) * scale;
    out->z = Dot(v, (const VEC3 *)&m->forward) * scale;
}

int COL_CollideParabolaWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3N24ffT4fPC13CollisionMeshPC7MATRIX4(
    float *time, VEC3 *position, VEC3 *normal, PackedSurfaceInfo *surface, const VEC3 *start,
    const VEC3 *velocity, const VEC3 *acceleration, float radius, float duration,
    const VEC3 *planeNormal, float planeDistance, const CollisionMesh *mesh, const MATRIX4 *matrix)
{
    VEC3 offset;
    VEC3 localStart;
    VEC3 localVelocity;
    VEC3 localAcceleration;
    VEC3 localNormal;
    VEC3 point;
    VEC3 planeOffset;
    VEC3 localPlanePoint;
    float enter;
    float leave;
    float hitTime;
    float startTime;
    float invScale;
    float invScale2;
    float localDistance;
    float rate;
    float invRate;
    const CollisionVertex *vertices;
    const CollisionTriangle *triangle;
    const CollisionTriangle *end;
    const CollisionTriangle *hit;

    invScale = 1.0f / Length((const VEC3 *)&matrix->right);
    invScale2 = invScale * invScale;
    Subtract(&offset, start, (const VEC3 *)&matrix->pos);
    ToLocal(&localStart, matrix, &offset, invScale2);
    ToLocal(&localVelocity, matrix, velocity, invScale2);
    ToLocal(&localAcceleration, matrix, acceleration, invScale2);
    if (!ClipParabolaBySphere__FPfT0PC4VEC3N22fT2f(&enter, &leave, &localStart, &localVelocity,
                                                   &localAcceleration, duration, &mesh->center,
                                                   radius + mesh->radius)) {
        return 0;
    }

    ParabolaPosition(&localStart, &localStart, &localVelocity, &localAcceleration, enter);
    AddScaled(&localVelocity, &localVelocity, &localAcceleration, enter);
    startTime = enter;
    duration = leave - startTime;
    ToLocal(&localNormal, matrix, planeNormal, invScale);
    Multiply(&point, -planeDistance, planeNormal);
    Subtract(&planeOffset, &point, (const VEC3 *)&matrix->pos);
    ToLocal(&localPlanePoint, matrix, &planeOffset, invScale2);
    localDistance = -Dot(&localPlanePoint, &localNormal);

    /* Rescale the time so that the acceleration has unit length. */
    rate = Sqrt(Max(Length(&localAcceleration), 1.0f / 1024.0f));
    duration *= rate;
    invRate = 1.0f / rate;
    Scale(&localVelocity, &localVelocity, invRate);
    Scale(&localAcceleration, &localAcceleration, invRate * invRate);

    hit = 0;
    vertices = mesh->vertices;
    triangle = mesh->triangles;
    end = triangle + mesh->triangleCount;
    for (; triangle != end; triangle++) {
        if (func_L01_1932D0(&hitTime, &point, &localStart, &localVelocity, &localAcceleration,
                            radius, duration, &localNormal, localDistance, triangle,
                            vertices)) {
            duration = hitTime;
            hit = triangle;
        }
    }
    if (hit != 0) {
        *time = startTime + duration * invRate;
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(position, matrix, &point);
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(normal, matrix, &hit->normal);
        Scale(normal, normal, invScale);
        *surface = hit->surface;
        return 1;
    }
    return 0;
}
