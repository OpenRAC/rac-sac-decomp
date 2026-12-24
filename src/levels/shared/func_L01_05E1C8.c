/* func_L01_05E1C8 -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the radius of the sphere around the origin that encloses a collision shape.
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

extern float sqrtf(float x);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

float func_L01_05E1C8(const Shape *shape)
{
    switch (shape->type) {
    case 5:
        return Length(&shape->center) + Length(&shape->size.extent);
    case 0:
        return Length(&shape->center) + shape->size.round.radius;
    case 4:
        return Length(&shape->center) + shape->size.round.radius + shape->size.round.height;
    }
    return 0.0f;
}
