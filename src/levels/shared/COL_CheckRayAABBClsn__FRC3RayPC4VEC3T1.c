/* COL_CheckRayAABBClsn__FRC3RayPC4VEC3T1 -- 2316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a ray against an axis-aligned box given by its two corners. Rays
 * parallel to an axis are solved in two dimensions, the others face by face.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct Ray {
    VEC3 pos; /* 0x00 */
    VEC3 dir; /* 0x0C */
} Ray;

enum {
    AXIS_X = 1,
    AXIS_Y = 2,
    AXIS_Z = 4
};

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ int LacksX(int flags)
{
    return !(flags & AXIS_X);
}

int COL_CheckRayAABBClsn__FRC3RayPC4VEC3T1(const Ray *ray, const VEC3 *min, const VEC3 *max)
{
    int inside = 0;   /* axes on which the start lies within the box */
    int positive = 0; /* axes along which the ray runs forwards */
    float slope;
    float value;
    float scale;
    VEC3 point;

    if (ray->dir.x >= 0.0f) {
        if (ray->pos.x > max->x) {
            return 0;
        }
        if (ray->pos.x >= min->x) {
            inside |= AXIS_X;
        }
        positive |= AXIS_X;
    } else {
        if (ray->pos.x < min->x) {
            return 0;
        }
        if (ray->pos.x <= max->x) {
            inside |= AXIS_X;
        }
    }

    if (ray->dir.z >= 0.0f) {
        if (ray->pos.z > max->z) {
            return 0;
        }
        if (ray->pos.z >= min->z) {
            inside |= AXIS_Z;
        }
        positive |= AXIS_Z;
    } else {
        if (ray->pos.z < min->z) {
            return 0;
        }
        if (ray->pos.z <= max->z) {
            inside |= AXIS_Z;
        }
    }

    if (ray->dir.y >= 0.0f) {
        if (ray->pos.y > max->y) {
            return 0;
        }
        if (ray->pos.y >= min->y) {
            inside |= AXIS_Y;
        }
        positive |= AXIS_Y;
    } else {
        if (ray->pos.y < min->y) {
            return 0;
        }
        if (ray->pos.y <= max->y) {
            inside |= AXIS_Y;
        }
    }

    if (inside == (AXIS_X | AXIS_Y | AXIS_Z)) {
        return 1;
    }

    if (ray->dir.x == 0.0f) {
        if (LacksX(inside)) {
            return 0;
        }
        if (ray->dir.z == 0.0f) {
            return inside == (AXIS_X | AXIS_Z);
        }
        if (ray->dir.y == 0.0f) {
            return inside == (AXIS_X | AXIS_Y);
        }
        slope = ray->dir.z / ray->dir.y;
        value = slope * (min->y - ray->pos.y) + ray->pos.z;
        if (value >= min->z && value <= max->z) {
            return 1;
        }
        value = slope * (max->y - ray->pos.y) + ray->pos.z;
        if (value >= min->z && value <= max->z) {
            return 1;
        }
        slope = 1.0f / slope;
        value = slope * (min->z - ray->pos.z) + ray->pos.y;
        if (value >= min->y && value <= max->y) {
            return 1;
        }
        value = slope * (max->z - ray->pos.z) + ray->pos.y;
        if (value >= min->y && value <= max->y) {
            return 1;
        }
        return 0;
    } else if (ray->dir.z == 0.0f) {
        if (!(inside & AXIS_Z)) {
            return 0;
        }
        if (ray->dir.y == 0.0f) {
            return inside == (AXIS_Y | AXIS_Z);
        }
        slope = ray->dir.x / ray->dir.y;
        value = slope * (min->y - ray->pos.y) + ray->pos.x;
        if (value >= min->x && value <= max->x) {
            return 1;
        }
        value = slope * (max->y - ray->pos.y) + ray->pos.x;
        if (value >= min->x && value <= max->x) {
            return 1;
        }
        slope = 1.0f / slope;
        value = slope * (min->x - ray->pos.x) + ray->pos.y;
        if (value >= min->y && value <= max->y) {
            return 1;
        }
        value = slope * (max->x - ray->pos.x) + ray->pos.y;
        if (value >= min->y && value <= max->y) {
            return 1;
        }
        return 0;
    } else if (ray->dir.y == 0.0f) {
        if (!(inside & AXIS_Y)) {
            return 0;
        }
        slope = ray->dir.x / ray->dir.z;
        value = slope * (min->z - ray->pos.z) + ray->pos.x;
        if (value >= min->x && value <= max->x) {
            return 1;
        }
        value = slope * (max->z - ray->pos.z) + ray->pos.x;
        if (value >= min->x && value <= max->x) {
            return 1;
        }
        slope = 1.0f / slope;
        value = slope * (min->x - ray->pos.x) + ray->pos.z;
        if (value >= min->z && value <= max->z) {
            return 1;
        }
        value = slope * (max->x - ray->pos.x) + ray->pos.z;
        if (value >= min->z && value <= max->z) {
            return 1;
        }
        return 0;
    } else {

        scale = 1.0f / ray->dir.x;
        if (LacksX(inside & positive)) {
            Scale(&point, &ray->dir, (min->x - ray->pos.x) * scale);
            Add(&point, &point, &ray->pos);
            if (point.y >= min->y && point.y <= max->y && point.z >= min->z && point.z <= max->z) {
                return 1;
            }
        }
        if (LacksX(inside) || (positive & AXIS_X)) {
            Scale(&point, &ray->dir, (max->x - ray->pos.x) * scale);
            Add(&point, &point, &ray->pos);
            if (point.y >= min->y && point.y <= max->y && point.z >= min->z && point.z <= max->z) {
                return 1;
            }
        }

        scale = 1.0f / ray->dir.z;
        if (!(inside & positive & AXIS_Z)) {
            Scale(&point, &ray->dir, (min->z - ray->pos.z) * scale);
            Add(&point, &point, &ray->pos);
            if (point.x >= min->x && point.x <= max->x && point.y >= min->y && point.y <= max->y) {
                return 1;
            }
        }
        if (!(inside & AXIS_Z) || (positive & AXIS_Z)) {
            Scale(&point, &ray->dir, (max->z - ray->pos.z) * scale);
            Add(&point, &point, &ray->pos);
            if (point.x >= min->x && point.x <= max->x && point.y >= min->y && point.y <= max->y) {
                return 1;
            }
        }

        scale = 1.0f / ray->dir.y;
        if (!(inside & positive & AXIS_Y)) {
            Scale(&point, &ray->dir, (min->y - ray->pos.y) * scale);
            Add(&point, &point, &ray->pos);
            if (point.x >= min->x && point.x <= max->x && point.z >= min->z && point.z <= max->z) {
                return 1;
            }
        }
        if (!(inside & AXIS_Y) || (positive & AXIS_Y)) {
            Scale(&point, &ray->dir, (max->y - ray->pos.y) * scale);
            Add(&point, &point, &ray->pos);
            if (point.x >= min->x && point.x <= max->x && point.z >= min->z && point.z <= max->z) {
                return 1;
            }
        }
    }

    return 0;
}
