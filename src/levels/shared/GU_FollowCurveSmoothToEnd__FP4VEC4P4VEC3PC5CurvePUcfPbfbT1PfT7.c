/* GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7 -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows a curve smoothly; once its end is reached, moves straight to the last
 * point and returns whether the position is there. The step taken on arrival is
 * the squared distance, and the way to the end is computed twice.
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

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                 /* 0x04 */
    char pad_08[0xC];
    unsigned short pointCount;    /* 0x14 */
} Curve;

extern float sqrtf(float x);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target,
    const Curve *curve, unsigned char *index, float step, float lead, int forward,
    VEC3 *dir, float *t, int loop);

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

int GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(VEC4 *pos, VEC3 *target,
    const Curve *curve, unsigned char *index, float step, unsigned char *atEnd, float lead,
    int forward, VEC3 *dir, float *t, unsigned char loop)
{
    if (*atEnd) {
        const VEC4 *end = curve->points;
        VEC3 toEnd;
        VEC3 delta;
        float distance;
        float length;
        int arrived;

        if (forward)
            end = &curve->points[curve->pointCount - 1];
        Subtract(&toEnd, (const VEC3 *)end, (const VEC3 *)pos);
        distance = LengthSquared(&toEnd);
        if (distance <= step * step) {
            length = distance;
            arrived = 1;
        } else {
            length = step;
            arrived = 0;
        }
        Subtract(&delta, (const VEC3 *)end, (const VEC3 *)pos);
        if (dir != 0)
            Normalize(dir, &delta);
        SetLength(&delta, length);
        Add((VEC3 *)pos, (const VEC3 *)pos, &delta);
        return arrived;
    }
    if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(pos, target, curve, index, step,
                                                               lead, forward, dir, t, loop))
        *atEnd = 1;
    return 0;
}
