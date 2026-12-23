/* DepenetrateSphereFromUniformOBB__FP4VEC3fPC4VEC3N42f -- 1168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a sphere out of an oriented box. The sphere center is taken into the
 * box space with the three axes and the inverse of their squared scale and
 * compared with the half sizes. When the center is inside, it is moved to the
 * outer side of the face with the smallest depth, at the distance of the
 * radius. Outside, the nearest point of the box is taken: 0 is returned when
 * it is not closer than the radius, otherwise the center is moved away from
 * it until it touches.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_11D530.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ float Inverse(float x)
{
    return 1.0f / x;
}

int DepenetrateSphereFromUniformOBB__FP4VEC3fPC4VEC3N42f(Vec3 *p, float radius, const Vec3 *box_center, const Vec3 *box_half, const Vec3 *axis_x, const Vec3 *axis_y, const Vec3 *axis_z, float scale_squared)
{
    float xx = axis_x->x;
    float xy = axis_x->y;
    float xz = axis_x->z;
    float yx = axis_y->x;
    float yy = axis_y->y;
    float yz = axis_y->z;
    float zx = axis_z->x;
    float zy = axis_z->y;
    float zz = axis_z->z;
    float center_x = box_center->x;
    float center_y = box_center->y;
    float center_z = box_center->z;
    float half_x = box_half->x;
    float half_y = box_half->y;
    float half_z = box_half->z;
    float inverse_squared = 1.0f / scale_squared;
    float dx = p->x - center_x;
    float dy = p->y - center_y;
    float dz = p->z - center_z;
    float local_x;
    float local_y;
    float local_z;
    float over_x;
    float over_y;
    float over_z;
    float near_x;
    float near_y;
    float near_z;
    int outside;

    local_x = (dx * xx + dy * xy + dz * xz) * inverse_squared;
    local_y = (dx * yx + dy * yy + dz * yz) * inverse_squared;
    local_z = (dx * zx + dy * zy + dz * zz) * inverse_squared;
    over_x = fabsf(local_x) - half_x;
    over_y = fabsf(local_y) - half_y;
    over_z = fabsf(local_z) - half_z;
    if (over_x > 0.0f) {
        outside = 1;
        near_x = half_x;
        if (local_x < 0.0f) {
            near_x = -near_x;
        }
    } else {
        outside = 0;
        near_x = local_x;
    }
    if (over_y > 0.0f) {
        outside = 1;
        near_y = half_y;
        if (local_y < 0.0f) {
            near_y = -near_y;
        }
    } else {
        near_y = local_y;
    }
    if (over_z > 0.0f) {
        outside = 1;
        near_z = half_z;
        if (local_z < 0.0f) {
            near_z = -near_z;
        }
    } else {
        near_z = local_z;
    }
    if (!outside) {
        float margin = radius * sqrtf(inverse_squared);

        if (over_x > over_y && over_x > over_z) {
            near_x = half_x + margin;
            if (local_x < 0.0f) {
                near_x = -near_x;
            }
        } else if (over_y > over_z) {
            near_y = half_y + margin;
            if (local_y < 0.0f) {
                near_y = -near_y;
            }
        } else {
            near_z = half_z + margin;
            if (local_z < 0.0f) {
                near_z = -near_z;
            }
        }
        p->x = center_x + xx * near_x + yx * near_y + zx * near_z;
        p->y = center_y + xy * near_x + yy * near_y + zy * near_z;
        p->z = center_z + xz * near_x + yz * near_y + zz * near_z;
    } else {
        float push_x;
        float push_y;
        float push_z;
        float squared;
        float length;
        float amount;

        if ((Square(near_x - local_x) + Square(near_y - local_y) + Square(near_z - local_z)) * scale_squared >= radius * radius) {
            return 0;
        }
        push_x = xx * near_x + yx * near_y + zx * near_z - dx;
        push_y = xy * near_x + yy * near_y + zy * near_z - dy;
        push_z = xz * near_x + yz * near_y + zz * near_z - dz;
        squared = push_x * push_x + push_y * push_y + push_z * push_z;
        length = sqrtf(squared);
        amount = 1.0f - radius * Inverse(length);
        p->x += push_x * amount;
        p->y += push_y * amount;
        p->z += push_z * amount;
    }
    return 1;
}
