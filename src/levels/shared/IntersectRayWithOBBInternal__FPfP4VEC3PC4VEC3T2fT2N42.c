/* IntersectRayWithOBBInternal__FPfP4VEC3PC4VEC3T2fT2N42 -- 1088 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clips a ray, whose direction is given along the axes of an oriented box,
 * against the three slabs of the box; returns the entry time and the normal.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int IntersectRayWithOBBInternal__FPfP4VEC3PC4VEC3T2fT2N42(float *time, VEC3 *normal, const VEC3 *origin, const VEC3 *dir,
    float tMax, const VEC3 *center, const VEC3 *halfSize, const VEC3 *axisX, const VEC3 *axisY, const VEC3 *axisZ)
{
    VEC3 delta;
    float tMin;

    delta.x = center->x - origin->x;
    delta.y = center->y - origin->y;
    delta.z = center->z - origin->z;
    tMin = 0.0f;

    {
        float dist = Dot(&delta, axisX);
        float speed = dir->x;
        float nearDist = dist - halfSize->x;
        float farDist = dist + halfSize->x;

        if (speed > 0.0f) {
            if (nearDist > speed * tMax) {
                return 0;
            }
            if (nearDist > speed * tMin) {
                tMin = nearDist / speed;
                normal->x = -axisX->x;
                normal->y = -axisX->y;
                normal->z = -axisX->z;
            }
            if (farDist < speed * tMin) {
                return 0;
            }
            if (farDist < speed * tMax) {
                tMax = farDist / speed;
            }
        } else {
            if (nearDist > speed * tMin) {
                return 0;
            }
            if (nearDist > speed * tMax) {
                tMax = nearDist / speed;
            }
            if (farDist < speed * tMax) {
                return 0;
            }
            if (farDist < speed * tMin) {
                tMin = farDist / speed;
                normal->x = axisX->x;
                normal->y = axisX->y;
                normal->z = axisX->z;
            }
        }
    }

    {
        float dist = Dot(&delta, axisY);
        float speed = dir->y;
        float nearDist = dist - halfSize->y;
        float farDist = dist + halfSize->y;

        if (speed > 0.0f) {
            if (nearDist > speed * tMax) {
                return 0;
            }
            if (nearDist > speed * tMin) {
                tMin = nearDist / speed;
                normal->x = -axisY->x;
                normal->y = -axisY->y;
                normal->z = -axisY->z;
            }
            if (farDist < speed * tMin) {
                return 0;
            }
            if (farDist < speed * tMax) {
                tMax = farDist / speed;
            }
        } else {
            if (nearDist > speed * tMin) {
                return 0;
            }
            if (nearDist > speed * tMax) {
                tMax = nearDist / speed;
            }
            if (farDist < speed * tMax) {
                return 0;
            }
            if (farDist < speed * tMin) {
                tMin = farDist / speed;
                normal->x = axisY->x;
                normal->y = axisY->y;
                normal->z = axisY->z;
            }
        }
    }

    {
        float dist = Dot(&delta, axisZ);
        float speed = dir->z;
        float nearDist = dist - halfSize->z;
        float farDist = dist + halfSize->z;

        if (speed > 0.0f) {
            if (nearDist > speed * tMax) {
                return 0;
            }
            if (nearDist > speed * tMin) {
                tMin = nearDist / speed;
                normal->x = -axisZ->x;
                normal->y = -axisZ->y;
                normal->z = -axisZ->z;
            }
            if (farDist < speed * tMin) {
                return 0;
            }
        } else {
            if (nearDist > speed * tMin) {
                return 0;
            }
            if (nearDist > speed * tMax) {
                tMax = nearDist / speed;
            }
            if (farDist < speed * tMax) {
                return 0;
            }
            if (farDist < speed * tMin) {
                tMin = farDist / speed;
                normal->x = axisZ->x;
                normal->y = axisZ->y;
                normal->z = axisZ->z;
            }
        }
    }

    if (tMin == 0.0f) {
        normal->x = -dir->x;
        normal->y = -dir->y;
        normal->z = -dir->z;
    }
    *time = tMin;
    return 1;
}
