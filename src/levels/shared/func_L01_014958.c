/* func_L01_014958 -- 784 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works in the plane through the center c perpendicular to the given axis.
 * Writes to the output vector the point at distance r1 from c and at distance
 * r2 from the projection of the center a. Of the two solutions it takes the
 * one on the side of a hint point, or of a reference direction when the hint
 * is within 0.01 of the dividing line.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_00B440.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

extern float sqrtf(float x);

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Len(Vec3 *v)
{
    float sq = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(sq);
}

static __inline__ void Normalize(Vec3 *v)
{
    float k = 1.0f / Len(v);

    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
}

static __inline__ void MulAdd(Vec3 *o, Vec3 *a, Vec3 *b, float k)
{
    o->x = a->x + b->x * k;
    o->y = a->y + b->y * k;
    o->z = a->z + b->z * k;
}

void func_L01_014958(Vec3 *out, Vec3 *a, Vec3 *hint, Vec3 *c, Vec3 *axis, Vec3 *ref, float r1, float r2)
{
    Vec3 d;
    Vec3 along;
    Vec3 side;
    Vec3 e;
    Vec3 p;
    float q1 = r1 * r1;
    float q2 = r2 * r2;
    float h;
    float t;
    float height;
    float s;
    float dot;

    Sub(&d, c, a);
    Cross(&side, axis, &d);
    Normalize(&side);
    Cross(&along, &side, axis);
    h = Dot(&d, &along);
    t = (q1 - q2 + h * h) * -0.5f / h;
    height = q1 - t * t;
    s = sqrtf(height);
    Sub(&e, hint, c);
    dot = Dot(&side, &e);
    if (dot < -0.01f) {
        s = -s;
    } else if (dot < 0.01f) {
        if (Dot(&side, ref) < 0.0f) {
            s = -s;
        }
    }
    MulAdd(&p, c, &along, t);
    MulAdd(out, &p, &side, s);
}
