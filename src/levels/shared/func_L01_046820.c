/* func_L01_046820 -- 6076 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests one sphere against the tapered volume swept from the origin to a point on a
 * flat patch, bends the path around the sphere when it is in the way, and records
 * the contact when it is the nearest one found so far. The retail code itself sets
 * the side to zero before the first cone test, which always sets it again before it
 * is read, and stores the normal and the second side of the cone tests, which are
 * never read.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct Frame {
    VEC3 up;                        /* 0x00 */
    VEC3 left;                      /* 0x0C */
    VEC3 forward;                   /* 0x18 */
} Frame;

typedef struct Patch {
    VEC3 origin;                    /* 0x00 */
    VEC3 point;                     /* 0x0C */
    VEC3 eye;                       /* 0x18 */
    float endRadius;                /* 0x24 */
    float startRadius;              /* 0x28 */
    char pad_2C[0x38 - 0x2C];
    float u;                        /* 0x38 */
    float v;                        /* 0x3C */
    VEC3 axisU;                     /* 0x40 */
    VEC3 axisV;                     /* 0x4C */
    float minU;                     /* 0x58 */
    float maxU;                     /* 0x5C */
    float limitV;                   /* 0x60 */
    VEC3 normal;                    /* 0x64 */
} Patch;

typedef struct Sweep {
    Frame frame;                    /* 0x00 */
    VEC3 target;                    /* 0x24 */
    char pad_30[0x40 - 0x30];
    float radius;                   /* 0x40 */
    char pad_44[0x48 - 0x44];
    float taper;                    /* 0x48 */
    float length;                   /* 0x4C */
    float invLength;                /* 0x50 */
    char pad_54[0x58 - 0x54];
    float slope;                    /* 0x58 */
    char pad_5C[0x74 - 0x5C];
    VEC3 hitOffset;                 /* 0x74 */
    VEC3 hitPoint;                  /* 0x80 */
    char pad_8C[0x90 - 0x8C];
    float hitU;                     /* 0x90 */
    float hitV;                     /* 0x94 */
    VEC3 farPoint;                  /* 0x98 */
    float farDistance;              /* 0xA4 */
    float farU;                     /* 0xA8 */
    float farV;                     /* 0xAC */
    VEC3 hitPerp;                   /* 0xB0 */
    float hitRatio;                 /* 0xBC */
    float hitRemaining;             /* 0xC0 */
} Sweep;

extern float sqrtf(float x);
extern VEC3 g_zeroVec3;
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern int IntersectRayWithSphere__FPfPC4VEC3T1fT1f(float *out, const VEC3 *origin, const VEC3 *direction,
                                                    float maxT, const VEC3 *center, float radius2);
extern int func_L01_014C68(VEC3 *out, const VEC3 *pole, const VEC3 *normal, const VEC3 *axis,
                           float along, float offset, float radius);
extern void func_L01_014958(VEC3 *out, const VEC3 *apex, const VEC3 *foot, const VEC3 *point,
                            const VEC3 *axis, float radius, const VEC3 *normal, float distance);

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

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *a)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, float s)
{
    out->x += a->x * s;
    out->y += a->y * s;
    out->z += a->z * s;
}

/* The point of the plane at u, v along its two axes. */
static __inline__ void PlanePoint(VEC3 *out, const VEC3 *origin, const VEC3 *axisU, float u,
                                  const VEC3 *axisV, float v)
{
    float x = origin->x + axisU->x * u;
    float y = origin->y + axisU->y * u;
    float z = origin->z + axisU->z * u;

    out->x = x + axisV->x * v;
    out->y = y + axisV->y * v;
    out->z = z + axisV->z * v;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Length(const VEC3 *a)
{
    return sqrtf(Dot(a, a));
}

static __inline__ void Normalize(VEC3 *a)
{
    Scale(a, 1.0f / Length(a), a);
}

static __inline__ unsigned char NormalizeSafe(VEC3 *a)
{
    float length2 = Dot(a, a);

    if (length2 < 9.5367431640625e-07f)
        return 0;
    Scale(a, 1.0f / sqrtf(length2), a);
    return 1;
}

static __inline__ unsigned char CrossUnit(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Cross(out, a, b);
    return NormalizeSafe(out);
}

/* The unit cross product with b, or with c when a and b are parallel. */
static __inline__ unsigned char CrossUnitEither(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c)
{
    if (CrossUnit(out, a, b))
        return 1;
    return CrossUnit(out, a, c);
}

static __inline__ const float *Clamp(const float *value, const float *min, const float *max)
{
    return *value < *min ? min : *max < *value ? max : value;
}

/* The point of the sphere's surface nearest to the origin, when it is within reach. */
static __inline__ unsigned char NearestToOrigin(VEC3 *out, const Sphere *sphere, float reach)
{
    float length2 = Dot(&sphere->center, &sphere->center);
    float outer = sphere->radius + reach;

    if (outer * outer < length2 || length2 <= sphere->radius * sphere->radius)
        return 0;
    Scale(out, 1.0f - sphere->radius / sqrtf(length2), &sphere->center);
    return 1;
}

/* The unit vector along a, or the fallback when a has no length. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *a, const VEC3 *fallback)
{
    float length2 = Dot(a, a);

    if (length2 < 9.5367431640625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        Scale(out, 1.0f / sqrtf(length2), a);
    }
}

/* Completes the frame around its forward axis. */
static __inline__ void AimFrame(Frame *frame)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&frame->up, &frame->left, &frame->forward);
}

/* The point where a cone around a ray first touches a sphere. */
static __inline__ unsigned char IntersectCone(VEC3 *out, VEC3 *normal, float *side, const Frame *frame, float length,
                                    float radius, float slope, const VEC3 *center, float radius2)
{
    VEC3 across;
    VEC3 toward;
    float t;
    float k;
    float scale;
    float off;
    float along;
    float gap;
    float d;
    float s;
    float x;
    float y;
    float height;

    if (IntersectRayWithSphere__FPfPC4VEC3T1fT1f(&t, &g_zeroVec3, &frame->forward, length, center, radius2)) {
        *side = 0.0f;
        Scale(out, t, &frame->forward);
        return 1;
    }
    Cross(&across, &frame->forward, center);
    Cross(&toward, &across, &frame->forward);
    Normalize(&toward);
    k = radius * slope;
    scale = k * k + 1.0f;
    off = Dot(&toward, center);
    along = Dot(&frame->forward, center);
    gap = off - radius;
    d = k * gap + along;
    if (d < 0.0f) {
        x = -along;
        y = -gap;
    } else if (length * scale < d) {
        x = length - along;
        y = length * k - gap;
    } else {
        s = d / scale;
        x = s - along;
        y = k * s - gap;
    }
    height = radius2 - x * x;
    if (height < y * y)
        return 0;
    height = sqrtf(height);
    *side = 1.0f;
    Scale(out, off - height, &toward);
    AddScaled(out, &frame->forward, along + x);
    NormalizeOr(normal, out, &frame->forward);
    return 1;
}

static __inline__ float Lerp(const float *from, const float *to, float t)
{
    return (*to - *from) * t + *from;
}

void func_L01_046820(Sweep *self, const Patch *patch, const Sphere *sphere)
{
    VEC3 touch;
    VEC3 bent;
    VEC3 perp;
    VEC3 point;
    VEC3 apex;
    float total;
    float remaining;
    float u;
    float v;
    unsigned char ok;

    ok = NearestToOrigin(&touch, sphere, patch->startRadius);
    if (ok && Dot(&touch, &self->frame.forward) <= 0.0f) {
        apex = self->target;
        point = patch->point;
        u = patch->u;
        v = patch->v;
        remaining = self->length;
        total = remaining;
        {
            VEC3 toApex;
            VEC3 axis;
            VEC3 normal;
            float perp2;

            Sub(&toApex, &touch, &apex);
            Sub(&perp, &touch, &g_zeroVec3);
            perp2 = Dot(&perp, &perp);
            Cross(&axis, &toApex, &perp);
            if (perp2 < 1e-4f || !NormalizeSafe(&axis)) {
                if (!CrossUnitEither(&axis, &toApex, &patch->normal, &patch->axisU))
                    return;
            }
            if (perp2 < 1e-4f) {
                if (!CrossUnit(&normal, &axis, &patch->normal))
                    return;
            } else {
                Scale(&normal, -(1.0f / sqrtf(perp2)), &perp);
            }
            if (!func_L01_014C68(&bent, &apex, &normal, &axis, Dot(&normal, &touch), patch->startRadius, remaining))
                return;
        }
    } else {
        VEC3 normal;
        float side = 0.0f;

        if (!IntersectCone(&touch, &normal, &side, &self->frame, self->length, self->radius, self->slope,
                           &sphere->center, sphere->radius * sphere->radius))
            return;
        {
            VEC3 foot;
            float along;
            float radius;

            along = Dot(&touch, &self->frame.forward);
            radius = Lerp(&patch->startRadius, &patch->endRadius, along * self->invLength);
            Scale(&foot, along, &self->frame.forward);
            if (side > 1.0000001e-06f && patch->startRadius < along) {
                float du;
                float dv;
                float distance;
                float inv;

                Sub(&perp, &touch, &foot);
                {
                    VEC3 axis;
                    VEC3 hit;
                    VEC3 end;
                    VEC3 delta;
                    Frame frame;

                    Cross(&axis, &touch, &perp);
                    Normalize(&axis);
                    func_L01_014958(&hit, &g_zeroVec3, &foot, &touch, &axis, radius, &patch->normal, along);
                    Scale(&end, self->length / along, &hit);
                    Sub(&delta, &end, &self->target);
                    {
                        float value = patch->u + Dot(&delta, &patch->axisU);
                        u = *Clamp(&value, &patch->minU, &patch->maxU);
                    }
                    {
                        float value = patch->v + Dot(&delta, &patch->axisV);
                        float min = -patch->limitV;
                        v = *Clamp(&value, &min, &patch->limitV);
                    }
                    PlanePoint(&point, &patch->origin, &patch->axisU, u, &patch->axisV, v);
                    Sub(&apex, &point, &patch->eye);
                    du = u - patch->u;
                    dv = v - patch->v;
                    distance = du * du + dv * dv;
                    if (self->farDistance < distance) {
                        self->farDistance = distance;
                        self->farPoint = point;
                        self->farU = u;
                        self->farV = v;
                    }
                    total = Length(&apex);
                    inv = 1.0f / total;
                    Scale(&frame.forward, inv, &apex);
                    AimFrame(&frame);
                    if (!IntersectCone(&touch, &normal, &side, &frame, total, self->radius, inv * self->taper,
                                       &sphere->center, sphere->radius * sphere->radius))
                        return;
                    along = Dot(&touch, &frame.forward);
                    remaining = total - along;
                    if (remaining < patch->endRadius)
                        return;
                    radius = Lerp(&patch->endRadius, &patch->startRadius, remaining * inv);
                    Scale(&foot, along, &frame.forward);
                }
            } else {
                remaining = self->length - along;
                if (remaining < patch->endRadius)
                    return;
                apex = self->target;
                total = self->length;
                u = patch->u;
                v = patch->v;
                point = patch->point;
            }
            {
                VEC3 toApex;
                VEC3 axis;

                Sub(&perp, &touch, &foot);
                Sub(&toApex, &touch, &apex);
                Cross(&axis, &toApex, &perp);
                if (Dot(&perp, &perp) < 1e-4f || !NormalizeSafe(&axis)) {
                    if (!CrossUnitEither(&axis, &toApex, &patch->normal, &patch->axisU))
                        return;
                }
                func_L01_014958(&bent, &apex, &foot, &touch, &axis, radius, &patch->normal, remaining);
            }
        }
    }
    {
        VEC3 delta;
        VEC3 shift;
        VEC3 end;
        VEC3 offset;
        float perp2;
        float ratio;

        Sub(&delta, &bent, &apex);
        Scale(&shift, total / remaining, &delta);
        Add(&end, &point, &shift);
        Sub(&offset, &end, &patch->eye);
        perp2 = Dot(&perp, &perp);
        if (perp2 < 9.5367431640625e-07f) {
            ratio = 0.0f;
        } else {
            float length = sqrtf(perp2);

            ratio = length / Lerp(&patch->endRadius, &patch->startRadius, remaining * self->invLength);
        }
        if (ratio < self->hitRatio || (ratio == 0.0f && remaining < self->hitRemaining)) {
            self->hitRatio = ratio;
            self->hitRemaining = remaining;
            self->hitOffset = offset;
            self->hitPerp = perp;
            self->hitPoint = point;
            self->hitU = u;
            self->hitV = v;
        }
    }
}
