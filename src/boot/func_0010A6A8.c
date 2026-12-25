/* func_0010A6A8 -- 392 bytes.
 *
 * A function of the boot executable at 0x0010A6A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the sphere around an axis-aligned box: the centre is the middle of the
 * two corners, and the radius is the largest distance from the centre to one of
 * the eight corners of the box.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 center;
    float radius;
} Sphere;

extern float func_0010A650(VEC3 *v);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_0010A6A8(VEC3 *min, VEC3 *max, Sphere *out)
{
    VEC3 corners[8];
    VEC3 d;
    float radius;
    float length;
    unsigned int i;

    out->center.x = (max->x + min->x) * 0.5f;
    out->center.y = (max->y + min->y) * 0.5f;
    out->center.z = (max->z + min->z) * 0.5f;
    Set(&corners[0], min->x, min->y, min->z);
    Set(&corners[1], min->x, min->y, max->z);
    Set(&corners[2], min->x, max->y, min->z);
    Set(&corners[3], min->x, max->y, max->z);
    Set(&corners[4], max->x, min->y, min->z);
    Set(&corners[5], max->x, min->y, max->z);
    Set(&corners[6], max->x, max->y, min->z);
    Set(&corners[7], max->x, max->y, max->z);
    radius = 0.0f;
    for (i = 0; i < 8; i++) {
        d.x = corners[i].x - out->center.x;
        d.y = corners[i].y - out->center.y;
        d.z = corners[i].z - out->center.z;
        length = func_0010A650(&d);
        if (length > radius)
            radius = length;
    }
    out->radius = radius;
}
