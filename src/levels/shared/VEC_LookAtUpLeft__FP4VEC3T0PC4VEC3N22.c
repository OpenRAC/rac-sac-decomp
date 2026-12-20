/* VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22 -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a left/up basis pair from a forward vector and reference up vectors.
 * LEVEL_01:0x1270A0 -- builds a right/up basis pair from a forward vector and reference up vectors.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_1270A0.c.
 */

typedef struct { float x, y, z; } VEC3;

extern float sqrtf(float x);

static inline void Cross(VEC3 *o, const VEC3 *a, const VEC3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline unsigned char Norm(VEC3 *v)
{
    float d2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;
    if (d2 < 9.536743e-7f)
        return 0;
    inv = 1.0f / sqrtf(d2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

static inline void NormRaw(VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *o1, VEC3 *o2, const VEC3 *fwd, const VEC3 *up, const VEC3 *alt)
{
    VEC3 r, u;

    Cross(&r, up, fwd);
    if (Norm(&r)) {
        Cross(&u, fwd, &r);
    } else {
        Cross(&u, fwd, alt);
        NormRaw(&u);
        Cross(&r, &u, fwd);
    }
    o1->x = r.x;
    o1->y = r.y;
    o1->z = r.z;
    o2->x = u.x;
    o2->y = u.y;
    o2->z = u.z;
}
