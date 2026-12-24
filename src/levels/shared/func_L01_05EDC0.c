/* func_L01_05EDC0 -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the axis-aligned bounding box of a collision shape placed by a matrix.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Shape {
    int type;                       /* 0x00: 0 sphere, 4 capsule, 5 box */
    VEC3 center;                    /* 0x04 */
    char pad_10[4];
    union {
        struct {
            float radius;           /* 0x14 */
            float height;           /* 0x18 */
        } round;
        VEC3 extent;                /* 0x14 */
    } size;
} Shape;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00, translation in the last row */
} MATRIX4;

extern float sqrtf(float x);
extern void GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(VEC3 *min, VEC3 *max, const VEC3 *center,
    const VEC3 *extent, const VEC3 *right, const VEC3 *up, const VEC3 *forward);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ const VEC3 *Row(const MATRIX4 *m, int i)
{
    return (const VEC3 *)&m->row[i];
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_L01_05EDC0(VEC3 *min, VEC3 *max, const Shape *shape, const MATRIX4 *matrix)
{
    VEC3 center;

    switch (shape->type) {
    case 5:
        GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(min, max, &shape->center, &shape->size.extent,
                                            Row(matrix, 0), Row(matrix, 1), Row(matrix, 2));
        Add(min, Row(matrix, 3));
        Add(max, Row(matrix, 3));
        break;
    case 0: {
        const VEC3 *local = &shape->center;
        float radius = shape->size.round.radius;

        radius *= Length(Row(matrix, 0));
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, matrix, local);
        Set(min, center.x - radius, center.y - radius, center.z - radius);
        Set(max, center.x + radius, center.y + radius, center.z + radius);
        break;
    }
    case 4: {
        float scale = Length(Row(matrix, 1));
        float radius = shape->size.round.radius * scale;
        float top;
        float height = shape->size.round.height * scale;

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, matrix, &shape->center);
        Set(min, center.x - radius, center.y - radius, center.z - radius);
        top = center.y + radius;
        top += height;
        Set(max, center.x + radius, top, center.z + radius);
        break;
    }
    }
}
