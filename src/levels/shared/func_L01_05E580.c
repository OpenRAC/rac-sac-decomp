/* func_L01_05E580 -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the bounding sphere of a collision shape.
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

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

extern float sqrtf(float x);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_L01_05E580(Sphere *sphere, const Shape *shape)
{
    switch (shape->type) {
    case 5:
        Copy(&sphere->center, &shape->center);
        sphere->radius = Length(&shape->size.extent);
        break;
    case 0:
        Copy(&sphere->center, &shape->center);
        sphere->radius = shape->size.round.radius;
        break;
    case 4: {
        float half = shape->size.round.height * 0.5f;

        sphere->center.x = shape->center.x;
        sphere->center.y = shape->center.y + half;
        sphere->center.z = shape->center.z;
        sphere->radius = shape->size.round.radius + half;
        break;
    }
    }
}
