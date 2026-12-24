/* IntersectParabolaWithCapsule__FPfT0PC4VEC3N22fT2T2ff -- 1508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first time at which a point under constant acceleration comes
 * within a radius of a segment that starts at a base point and runs along an
 * axis. It builds two directions across the axis and solves the distance in
 * that plane: a constant or a quadratic when the acceleration across the axis
 * is tiny, otherwise a quartic whose smallest root inside the time limit is
 * used. If the height on the axis at that time lies outside the segment, the
 * height is clamped and the point is tested against a sphere there. The time
 * and the height are stored and 1 is returned, or 0 when there is no contact.
 * The centre of that sphere is built in one vector and copied to a second one,
 * as the retail code does.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/06_challax/LEVEL_06_115C88.cc.
 */

extern "C" {
struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
};

extern float sqrtf(float value);
extern float fabsf(float value);
extern int MU_SolveQuartic__FPfffff(float *roots, float a, float b, float c, float d);
extern int IntersectParabolaWithSphere__FPfPC4VEC3N21fT1f(float limit, float radius, float *time, Vec3 *start, Vec3 *velocity, Vec3 *acceleration, Vec3 *center);

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline float Dot(const Vec3 *v, float x, float y, float z)
{
    return v->x * x + v->y * y + v->z * z;
}

static inline float Clamp(float value, float high)
{
    float low = value + fabsf(value);
    float limit = high + high;

    return (low + limit - fabsf(limit - low)) * 0.25f;
}

static inline void SetVec3(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline float FirstRoot(float limit, float a, float b, float c, float d)
{
    float roots[4];
    int count = MU_SolveQuartic__FPfffff(roots, a, b, c, d);
    float best = 1e+30f;
    int i;

    for (i = 0; i < count; i++) {
        float root = roots[i];

        if (0.0f <= root && root <= limit && root < best) {
            best = root;
        }
    }
    return best;
}

int IntersectParabolaWithCapsule__FPfT0PC4VEC3N22fT2T2ff(float *time, float *height, const Vec3 *start, const Vec3 *velocity, const Vec3 *acceleration, const Vec3 *base, const Vec3 *axis, float limit, float length, float radius)
{
    float x = axis->x;
    float y = axis->y;
    float z = axis->z;
    float squared = x * x + z * z;
    float rx, ry, rz;
    float ux, uy, uz;
    float dx, dy, dz;
    float pu, pv, pw;
    float vu, vv, vw;
    float au, av, aw;
    float aa, bb, cc, dd;
    float size;
    float t;
    float h;

    if (squared > 9.5367431640625e-07f) {
        float len = sqrtf(squared);
        float inv = 1.0f / len;

        rz = -x * inv;
        rx = z * inv;
        ry = 0.0f;
        ux = y * rz;
        uy = len;
        uz = -y * rx;
    } else {
        float len = Sqrt(y * y + z * z);
        float inv = 1.0f / len;

        ux = 0.0f;
        uy = z * inv;
        uz = -y * inv;
        rx = len;
        ry = uz * x;
        rz = -uy * x;
    }
    size = radius * radius;
    dx = start->x - base->x;
    dy = start->y - base->y;
    dz = start->z - base->z;
    pu = dx * rx + dy * ry + dz * rz;
    pv = dx * ux + dy * uy + dz * uz;
    pw = dx * x + dy * y + dz * z;
    vu = Dot(velocity, rx, ry, rz);
    vv = Dot(velocity, ux, uy, uz);
    vw = Dot(velocity, x, y, z);
    au = Dot(acceleration, rx, ry, rz);
    av = Dot(acceleration, ux, uy, uz);
    aw = Dot(acceleration, x, y, z);
    aa = au * au + av * av;
    bb = vu * vu + vv * vv;
    cc = pu * vu + pv * vv;
    dd = pu * pu + pv * pv;
    if (fabsf(aa) < 6.103515625e-5f) {
        if (bb < 9.5367431640625e-07f) {
            if (dd > size) {
                return 0;
            }
            t = 0.0f;
        } else {
            float disc = cc * cc - bb * (dd - size);
            float inv, mid, span, low, high;

            if (disc < 0.0f) {
                return 0;
            }
            inv = 1.0f / bb;
            mid = -cc * inv;
            span = sqrtf(disc) * inv;
            low = mid - span;
            high = mid + span;
            if (0.0f <= low && low <= limit) {
                t = low;
            } else if (0.0f <= high && high <= limit) {
                t = high;
            } else {
                return 0;
            }
        }
    } else {
        float k = 1.0f / aa * 4.0f;

        t = FirstRoot(limit, k * (vu * au + vv * av), k * (pu * au + pv * av + bb), k * (cc + cc), k * (dd - size));
        if (t == 1e+30f) {
            return 0;
        }
    }
    h = pw + vw * t + aw * 0.5f * t * t;
    if (h < 0.0f || h > length) {
        h = Clamp(h, length);
        {
            Vec3 center;
            Vec3 top = { { { 0.0f, 0.0f, h } } };

            center = top;
            {
                Vec3 local_start;
                Vec3 local_velocity;
                Vec3 local_acceleration;

                SetVec3(&local_start, pu, pv, pw);
                SetVec3(&local_velocity, vu, vv, vw);
                SetVec3(&local_acceleration, au, av, aw);
                if (IntersectParabolaWithSphere__FPfPC4VEC3N21fT1f(limit, radius, &t, &local_start, &local_velocity, &local_acceleration, &center)) {
                    *time = t;
                    *height = h;
                    return 1;
                }
            }
        }
    } else {
        *time = t;
        *height = h;
        return 1;
    }
    return 0;
}
}
