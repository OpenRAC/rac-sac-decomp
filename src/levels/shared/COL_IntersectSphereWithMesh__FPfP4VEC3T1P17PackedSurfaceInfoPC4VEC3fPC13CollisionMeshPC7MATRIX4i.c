/* COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i -- 868 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the closest contact between a sphere and the triangles of a collision
 * mesh whose local space is related to world space by a transform.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0D7930.c.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis_x;        /* 0x00 */
    float pad_0C;
    Vec3 axis_y;        /* 0x10 */
    float pad_1C;
    Vec3 axis_z;        /* 0x20 */
    float pad_2C;
    Vec3 origin;        /* 0x30 */
} Transform;

typedef struct __attribute__((packed)) {
    unsigned short flags;
    unsigned short field_02;
} Surface;

typedef struct {
    unsigned char unknown_00[8];
    Vec3 normal;
    unsigned char pad_14[4];
} PlanePrefix;

typedef struct {
    PlanePrefix face;           /* 0x00 */
    unsigned char pad_18[0x30];  /* 0x18 */
    Surface surface;            /* 0x48 */
} Triangle;

typedef struct {
    unsigned char unknown_00[4];
    unsigned int count;
    const Vec3 *vertices;
    Triangle *triangles;
    unsigned char unknown_10[0x28];
    Vec3 low, high;
} Box;

extern float sqrtf(float);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(float *, float *, float *);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *, float *, Vec3 *);

static __inline__ float dot(Vec3 *v, Vec3 *axis)
{
    return v->x * axis->x + v->y * axis->y + v->z * axis->z;
}

static __inline__ void subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void scale(Vec3 *v, float factor)
{
    v->x *= factor;
    v->y *= factor;
    v->z *= factor;
}

extern int COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f(Vec3 *, Triangle *, const Vec3 *, float *, float);

unsigned char COL_IntersectSphereWithMesh__FPfP4VEC3T1P17PackedSurfaceInfoPC4VEC3fPC13CollisionMeshPC7MATRIX4i(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Surface *surface_out,
                Vec3 *center, float radius, Box *box, Transform *m, int excluded)
{
    Vec3 d, local, hit, separation;
    Triangle *triangle, *end, *selected;
    const Vec3 *vertices;
    float scale_factor, inverse, inverse_squared;

    scale_factor = sqrtf(dot(&m->axis_x, &m->axis_x));
    subtract(&d, center, &m->origin);
    inverse = 1.0f / scale_factor;
    inverse_squared = inverse * inverse;
    radius *= inverse;
    local.x = dot(&d, &m->axis_x) * inverse_squared;
    local.y = dot(&d, &m->axis_y) * inverse_squared;
    local.z = dot(&d, &m->axis_z) * inverse_squared;

    if (local.x + radius < box->low.x || local.y + radius < box->low.y ||
        local.z + radius < box->low.z || box->high.x < local.x - radius ||
        box->high.y < local.y - radius || box->high.z < local.z - radius)
        return 0;

    triangle = box->triangles;
    end = triangle + box->count;
    vertices = box->vertices;
    selected = 0;
    for (; triangle != end; triangle++) {
        if ((triangle->surface.flags & excluded) == 0 &&
            COL_CheckTriSphereClsn__FP4VEC3PC15ColFileTrianglePC4VEC3T2f(&hit, triangle, vertices, &local.x, radius) != 0) {
            subtract(&separation, &hit, &local);
            selected = triangle;
            radius = sqrtf(dot(&separation, &separation));
        }
    }
    if (selected != 0) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&position_out->x, &m->axis_x.x, &hit.x);
        *radius_out = radius * scale_factor;
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(normal_out, &m->axis_x.x, &selected->face.normal);
        scale(normal_out, inverse);
        *surface_out = selected->surface;
        return 1;
    }
    return 0;
}
