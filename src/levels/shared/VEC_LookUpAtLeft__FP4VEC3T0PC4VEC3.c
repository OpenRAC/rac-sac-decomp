/* VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3 -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds two unit vectors perpendicular to a normal (left-handed variant).
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_127CC8.c.
 */
typedef struct {
    float x, y, z;
} Vec;

extern float sqrtf(float x);

static inline unsigned char Normalize3(Vec *v)
{
    float l = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (l < 9.5367431640625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(l);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

static inline void Copy(Vec *d, Vec *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Cross(Vec *r, Vec *a, Vec *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(Vec *u, Vec *v, Vec *n)
{
    Vec a;
    Vec b;
    float inv;
    float l;

    a.x = n->y;
    a.y = -n->x;
    a.z = 0.0f;
    if (Normalize3(&a)) {
        Cross(&b, &a, n);
    } else {
        b.x = 0.0f;
        b.y = -n->z;
        b.z = n->y;
        l = b.x * b.x + b.y * b.y + b.z * b.z;
        inv = 1.0f / sqrtf(l);
        b.x = inv * b.x;
        b.y = inv * b.y;
        b.z = inv * b.z;
        Cross(&a, n, &b);
    }
    Copy(u, &a);
    Copy(v, &b);
}
