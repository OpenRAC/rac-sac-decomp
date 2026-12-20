/* GetPlaneFromParabola__FP4VEC3PfPC4VEC3N22 -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a plane (unit normal and offset) through a point from two direction
 * vectors, falling back to a look-at frame when the vectors are parallel.
 *
 * LEVEL_01:0x11EC88 -- builds a plane (normal and offset) from two edge vectors and a point.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_11EC88.c.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Vec3 *a, Vec3 *b, Vec3 *c);

static inline unsigned char normalize(Vec3 *dst, Vec3 *src)
{
    float len2;
    float inv;

    len2 = src->x * src->x + src->y * src->y + src->z * src->z;
    if (len2 < 9.5367431640625e-07f)
        return 0;
    inv = 1.0f / sqrtf(len2);
    dst->x = inv * src->x;
    dst->y = inv * src->y;
    dst->z = inv * src->z;
    return 1;
}

void GetPlaneFromParabola__FP4VEC3PfPC4VEC3N22(Vec3 *n, float *d, Vec3 *p, Vec3 *u, Vec3 *v)
{
    Vec3 c;
    Vec3 t;
    Vec3 w;
    float len2;
    float inv;
    unsigned char ok;

    c.x = u->y * v->z - u->z * v->y;
    c.y = u->z * v->x - u->x * v->z;
    c.z = u->x * v->y - u->y * v->x;
    ok = normalize(n, &c);
    if (!ok) {
        len2 = v->x * v->x + v->y * v->y + v->z * v->z;
        inv = 1.0f / sqrtf(len2);
        t.x = inv * v->x;
        t.y = inv * v->y;
        t.z = inv * v->z;
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(n, &w, &t);
    }
    *d = -(n->x * p->x + n->y * p->y + n->z * p->z);
}
