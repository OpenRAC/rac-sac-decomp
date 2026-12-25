/* GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6 -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a target along a curve and steps the position towards it. The direction
 * of travel is written when asked for; returns the answer of the curve follower.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

struct Curve;

extern float sqrtf(float x);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const struct Curve *curve,
    unsigned char *index, float step, int forward, VEC3 *dir, float *t,
    int loop);

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float d = LengthSquared(v);

    if (!(d < 9.53674316e-07f)) {
        float s;

        d = sqrtf(d);
        s = 1.0f / d;
        out->x = s * v->x;
        out->y = s * v->y;
        out->z = s * v->z;
    }
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float d = LengthSquared(v);

    if (!(d < 9.53674316e-07f)) {
        float s;

        d = sqrtf(d);
        s = length / d;
        v->x = v->x * s;
        v->y = v->y * s;
        v->z = v->z * s;
    }
}

int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target,
    const struct Curve *curve, unsigned char *index, float step, float lead, int forward,
    VEC3 *dir, float *t, int loop)
{
    VEC3 delta;
    int result;

    result = GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(target, curve, index, step * lead,
                                                       forward, 0, t, loop);
    Subtract(&delta, target, (const VEC3 *)pos);
    if (dir != 0)
        Normalize(dir, &delta);
    SetLength(&delta, step);
    Add((VEC3 *)pos, (const VEC3 *)pos, &delta);
    return result;
}
