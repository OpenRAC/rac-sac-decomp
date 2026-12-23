/* func_L01_045728 -- 4344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a box against a tapered arm that swings from a pivot, works out how
 * far the arm has to move to touch the box, and records the result in the
 * sweep when it is the closest contact so far.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 up;
    VEC3 left;
    VEC3 at;
} MATRIX3;

typedef struct Box {
    MATRIX3 axes;               /* 0x00 */
    VEC3 center;                /* 0x24 */
    VEC3 half;                  /* 0x30 */
} Box;

typedef struct Arm {
    VEC3 base;                  /* 0x00 */
    VEC3 anchor;                /* 0x0C */
    VEC3 origin;                /* 0x18 */
    float tip_radius;           /* 0x24 */
    float root_radius;          /* 0x28 */
    char pad_2C[0xC];
    float u;                    /* 0x38 */
    float v;                    /* 0x3C */
    VEC3 u_axis;                /* 0x40 */
    VEC3 v_axis;                /* 0x4C */
    float u_min;                /* 0x58 */
    float u_max;                /* 0x5C */
    float v_max;                /* 0x60 */
    VEC3 side;                  /* 0x64 */
} Arm;

typedef struct Sweep {
    MATRIX3 axes;               /* 0x00 */
    VEC3 pivot;                 /* 0x24 */
    char pad_30[0xC];
    float reach;                /* 0x3C */
    float unk_40;
    float unk_44;
    float unk_48;
    float length;               /* 0x4C */
    float inv_length;           /* 0x50 */
    float unk_54;
    float unk_58;
    char pad_5C[0x18];
    VEC3 offset;                /* 0x74 */
    VEC3 anchor;                /* 0x80 */
    char pad_8C[0x4];
    float u;                    /* 0x90 */
    float v;                    /* 0x94 */
    VEC3 far_anchor;            /* 0x98 */
    float far_dist2;            /* 0xA4 */
    float far_u;                /* 0xA8 */
    float far_v;                /* 0xAC */
    VEC3 away;                  /* 0xB0 */
    float best;                 /* 0xBC */
    float best_height;          /* 0xC0 */
} Sweep;

extern VEC3 g_zeroVec3;
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern float NearestPointOnNormalOBBToPoint__FP4VEC3PC4VEC3N51(VEC3 *out, const VEC3 *center,
    const VEC3 *half, const VEC3 *x, const VEC3 *y, const VEC3 *z, const VEC3 *point);
extern int func_L01_014C68(VEC3 *out, VEC3 *pivot, VEC3 *normal, VEC3 *axis, float along,
    float radius, float length);
extern void func_L01_014958(float radius, VEC3 *out, const VEC3 *pivot, VEC3 *foot, VEC3 *point,
    VEC3 *axis, const VEC3 *side, float height);
extern int func_L01_015448(float *best, VEC3 *point, VEC3 *source, const Box *box,
    const MATRIX3 *axes, int flag, float length, float reach, float a, float b, float c);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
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

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float s)
{
    out->x = base->x + dir->x * s;
    out->y = base->y + dir->y * s;
    out->z = base->z + dir->z * s;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float inv;

    inv = 1.0f / sqrtf(Dot(v, v));
    Scale(v, v, inv);
}

static __inline__ unsigned char SafeNormalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = Dot(v, v);
    if (len2 < 9.5367432e-07f)
        return 0;
    inv = 1.0f / sqrtf(len2);
    Scale(v, v, inv);
    return 1;
}

static __inline__ unsigned char UnitCross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Cross(out, a, b);
    return SafeNormalize(out);
}

static __inline__ int UnitCrossEither(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c)
{
    if (UnitCross(out, a, b))
        return 1;
    return UnitCross(out, a, c);
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float RadiusAt(const Arm *arm, float t)
{
    return (arm->root_radius - arm->tip_radius) * t + arm->tip_radius;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ void LookAlong(MATRIX3 *axes, const VEC3 *dir, float scale)
{
    Scale(&axes->at, dir, scale);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&axes->up, &axes->left, &axes->at);
}

static __inline__ int NearestPointInReach(VEC3 *out, const Box *box, const VEC3 *from, float reach)
{
    float dist;

    dist = NearestPointOnNormalOBBToPoint__FP4VEC3PC4VEC3N51(out, &box->center, &box->half,
        &box->axes.up, &box->axes.left, &box->axes.at, from);
    if (dist == 0.0f)
        return 0;
    return dist <= reach;
}

void func_L01_045728(Sweep *self, const Arm *arm, const Box *box)
{
    VEC3 point;
    VEC3 hit;
    VEC3 away;
    VEC3 anchor;
    VEC3 pivot;
    VEC3 rel;
    VEC3 foot;
    VEC3 dest;
    VEC3 offset;
    VEC3 axis;
    VEC3 swung;
    VEC3 local;
    MATRIX3 axes;
    float t;
    float u;
    float v;
    float length;
    float height;
    float radius;
    float along;
    float dist;
    float scale;
    float away2;

    if (NearestPointInReach(&point, box, &g_zeroVec3, self->reach) && Dot(&point, &self->axes.at) <= 0.0f) {
        float dist2;

        pivot = self->pivot;
        anchor = arm->anchor;
        u = arm->u;
        v = arm->v;
        length = self->length;
        height = length;
        Sub(&rel, &point, &pivot);
        Sub(&away, &point, &g_zeroVec3);
        dist2 = Dot(&away, &away);
        Cross(&foot, &rel, &away);
        if (dist2 < 0.0001f || !SafeNormalize(&foot)) {
            if (!UnitCrossEither(&foot, &rel, &arm->side, &arm->u_axis))
                return;
        }
        if (dist2 < 0.0001f) {
            if (!UnitCross(&dest, &foot, &arm->side))
                return;
        } else {
            float inv = 1.0f / sqrtf(dist2);

            Scale(&dest, &away, -inv);
        }
        if (!func_L01_014C68(&hit, &pivot, &dest, &foot, Dot(&dest, &point), arm->root_radius, height))
            return;
    } else {
        t = 0.0f;
        if (!func_L01_015448(&t, &point, &rel, box, &self->axes, 1, self->length, self->reach,
                self->unk_40, self->unk_54, self->unk_58))
            return;
        along = Dot(&point, &self->axes.at);
        radius = Lerp(arm->root_radius, arm->tip_radius, along * self->inv_length);
        Scale(&foot, &self->axes.at, along);
        if (t > 1.0000001e-06f && along > arm->root_radius) {
            float stretch;
            float raw_u;
            float raw_v;
            float v_min;
            float moved;
            float inv;

            Sub(&away, &point, &foot);
            Cross(&offset, &point, &away);
            Normalize(&offset);
            func_L01_014958(radius, &axis, &g_zeroVec3, &foot, &point, &offset, &arm->side, along);
            stretch = self->length / along;
            Scale(&swung, &axis, stretch);
            Sub(&local, &swung, &self->pivot);
            raw_u = arm->u + Dot(&local, &arm->u_axis);
            u = *Clamp(&raw_u, &arm->u_min, &arm->u_max);
            raw_v = arm->v + Dot(&local, &arm->v_axis);
            v_min = -arm->v_max;
            v = *Clamp(&raw_v, &v_min, &arm->v_max);
            AddScaled(&anchor, &arm->base, &arm->u_axis, u);
            AddScaled(&anchor, &anchor, &arm->v_axis, v);
            Sub(&pivot, &anchor, &arm->origin);
            moved = (u - arm->u) * (u - arm->u) + (v - arm->v) * (v - arm->v);
            if (moved > self->far_dist2) {
                self->far_dist2 = moved;
                self->far_anchor = anchor;
                self->far_u = u;
                self->far_v = v;
            }
            length = sqrtf(Dot(&pivot, &pivot));
            inv = 1.0f / length;
            LookAlong(&axes, &pivot, inv);
            if (!func_L01_015448(&t, &point, &rel, box, &axes, 0, length, self->reach, self->unk_40,
                    length * self->unk_44, inv * self->unk_48))
                return;
            along = Dot(&point, &axes.at);
            height = length - along;
            if (height < arm->tip_radius)
                return;
            Scale(&foot, &axes.at, along);
            radius = RadiusAt(arm, height * inv);
        } else {
            height = self->length - along;
            if (height < arm->tip_radius)
                return;
            pivot = self->pivot;
            length = self->length;
            u = arm->u;
            v = arm->v;
            anchor = arm->anchor;
        }
        Sub(&away, &point, &foot);
        Sub(&offset, &point, &pivot);
        Cross(&axis, &offset, &away);
        if (Dot(&away, &away) < 0.0001f || !SafeNormalize(&axis)) {
            if (!UnitCrossEither(&axis, &offset, &arm->side, &arm->u_axis))
                return;
        }
        func_L01_014958(radius, &hit, &pivot, &foot, &point, &axis, &arm->side, height);
    }

    Sub(&rel, &hit, &pivot);
    scale = length / height;
    Scale(&foot, &rel, scale);
    Add(&dest, &anchor, &foot);
    Sub(&offset, &dest, &arm->origin);
    away2 = Dot(&away, &away);
    if (away2 < 9.5367432e-07f) {
        dist = 0.0f;
    } else {
        float gap = sqrtf(away2);

        dist = gap / RadiusAt(arm, height * self->inv_length);
    }
    if (dist < self->best || (dist == 0.0f && height < self->best_height)) {
        self->best = dist;
        self->best_height = height;
        self->offset = offset;
        self->away = away;
        self->anchor = anchor;
        self->u = u;
        self->v = v;
    }
}
