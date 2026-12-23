/* MU_ClosestPointOnLineToLine__FP4VEC4N20fT0T0f -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point of the second line that lies closest to the first one, no
 * farther from its origin than the given reach. Returns the distance along the line.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

extern float sqrtf(float x);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC4 *a)
{
    return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);
}

/* Puts the point at a distance along a line, the distance limited to the reach. */
static __inline__ float PointOnLine(VEC4 *out, const VEC4 *origin, const VEC4 *dir, float t,
                                    float reach)
{
    if (t > reach)
        t = reach;
    else if (t < -reach)
        t = -reach;
    Scale(out, dir, t);
    Add(out, out, origin);
    return t;
}

/* Determinant of the matrix with the rows a, b and c. */
static __inline__ float Determinant(const VEC4 *a, const VEC4 *b, const VEC4 *c)
{
    return a->x * (b->y * c->z - c->y * b->z) - a->y * (b->x * c->z - c->x * b->z)
         + a->z * (b->x * c->y - c->x * b->y);
}

float MU_ClosestPointOnLineToLine__FP4VEC4N20fT0T0f(VEC4 *out, const VEC4 *origin1,
                                                    const VEC4 *dir1, float reach1,
                                                    const VEC4 *origin2, const VEC4 *dir2,
                                                    float reach2)
{
    VEC4 cross;
    VEC4 delta;
    float length;

    Cross(&cross, dir1, dir2);
    length = Length(&cross);
    Subtract(&delta, origin2, origin1);
    if (__builtin_fabsf(length) < 0.001f) {
        float along = Dot(&delta, dir1);
        float facing = Dot(dir1, dir2);

        if ((along > 0.0f && facing > 0.0f) || (along < 0.0f && facing < 0.0f)) {
            Copy(out, origin2);
            return along;
        }
        if ((along > 0.0f && facing < 0.0f) || (along < 0.0f && facing > 0.0f)) {
            Negate(&delta, &delta);
            return PointOnLine(out, origin2, dir2, Dot(&delta, dir2), reach2);
        }
        Copy(out, origin1);
        return 0.0f;
    } else {
        float scale;

        length *= length;
        scale = 1.0f / length;
        return PointOnLine(out, origin2, dir2, Determinant(&delta, dir1, &cross) * scale, reach2);
    }
}
