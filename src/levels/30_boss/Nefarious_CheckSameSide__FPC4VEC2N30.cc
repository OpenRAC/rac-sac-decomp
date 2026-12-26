/* Nefarious_CheckSameSide__FPC4VEC2N30 -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether two points of the ground plane lie on the same side of the line through two others.
 * The side of each point is the cross product of the line with the way from the point to the line, both
 * laid flat in space; the points are on the same side when the two products do not point in opposite
 * ways. A point on the line itself is on both sides. The retail code builds each of the three flat
 * vectors in a temporary and copies it twice before it is used.
 */

struct Vec2 {
    float x;
    float y;
};

struct Vec3 {
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float m[3];
    };
};

static inline void Subtract(Vec2 *out, const Vec2 *a, const Vec2 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Declares a vector in space and gives it a direction of the ground plane. */
#define DECLARE_FLAT(name, ground) \
    Vec3 name; \
    Vec3 name##Flat = { (ground).x, 0.0f, (ground).y }; \
    name = name##Flat

extern "C" bool Nefarious_CheckSameSide__FPC4VEC2N30(const Vec2 *p, const Vec2 *q, const Vec2 *a, const Vec2 *b)
{
    Vec2 line;
    Vec2 fromP;
    Vec2 fromQ;

    Subtract(&line, b, a);
    Subtract(&fromP, a, p);
    Subtract(&fromQ, a, q);

    DECLARE_FLAT(lineDir, line);
    DECLARE_FLAT(pDir, fromP);
    DECLARE_FLAT(qDir, fromQ);

    Vec3 pCross;
    Vec3 qCross;

    Cross(&pCross, &lineDir, &pDir);
    Cross(&qCross, &lineDir, &qDir);
    return Dot(&pCross, &qCross) >= 0.0f;
}
