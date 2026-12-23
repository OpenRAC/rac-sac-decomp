/* ConstructRay__FRC4VEC3T0P3Ray -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the ray from one point towards another, with a direction of length 1.
 * Returns 0 and leaves the ray alone when the points coincide.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Ray {
    VEC3 origin;                    /* 0x00 */
    VEC3 direction;                 /* 0x0C */
} Ray;

extern float sqrtf(float x);

/* Scales the vector to length 1 and returns its former length. */
static __inline__ float Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (square < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

int ConstructRay__FRC4VEC3T0P3Ray(const VEC3 *from, const VEC3 *to, Ray *ray)
{
    VEC3 direction;

    direction.x = to->x - from->x;
    direction.y = to->y - from->y;
    direction.z = to->z - from->z;
    if (Normalize(&direction) != 0.0f) {
        ray->origin = *from;
        ray->direction = direction;
        return 1;
    }
    return 0;
}
