/* func_L01_03D7C8 -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks ahead for the next collision of a ballistic particle. Without a hit
 * it sets flag 1 when the whole duration was tested, otherwise it clears flag
 * 8 and stores how far the test went.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_02ED98.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char flags;
    char pad_01[3];
    Vec3 velocity;
    char pad_10[0x14];
    float elapsed;
    Vec3 normal;
    float remaining;
} Body;

typedef struct {
    float acceleration;
    char pad_04[0x30];
    float p34;
    float p38;
    char pad_3C[4];
    int p40;
    int p44;
    float p48;
    float p4C;
    float p50;
} Motion;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(float *hit_time, Vec3 *hit_point, const Vec3 *fallback, const Vec3 *start,
                       const Vec3 *velocity, const Vec3 *acceleration, int include, int exclude,
                       float radius, float duration);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float InverseSqrt(float x)
{
    float root = sqrtf(x);

    return 1.0f / root;
}

static inline float Positive(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void PositionAt(Vec3 *out, const Vec3 *p, const Vec3 *v, float a, float t)
{
    Set(out, p->x + v->x * t, p->y + v->y * t + a * 0.5f * t * t, p->z + v->z * t);
}

static inline void VelocityAt(Vec3 *out, const Vec3 *v, float a, float t)
{
    Set(out, v->x, v->y + a * t, v->z);
}

static inline float LengthSquaredXZ(const Vec3 *v)
{
    float z = v->z;

    return v->x * v->x + z * z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void NormalizeOr(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len < 9.5367431640625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
        return;
    }
    len = Sqrt(len);
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

void func_L01_03D7C8(Body *body, const Vec3 *position, const Vec3 *fallback, Motion *motion, float radius, float duration)
{
    Vec3 start;
    Vec3 velocity;
    Vec3 acceleration;
    Vec3 hit_point;
    float hit_time;
    const Vec3 *v = &body->velocity;
    float gravity = motion->acceleration;
    float lead = Positive(body->elapsed);
    float travel = duration - lead;
    float remaining = travel;
    float horizontal = LengthSquaredXZ(v);
    float fall;
    float root;

    start.x = position->x + v->x * lead;
    start.y = position->y + v->y * lead + gravity * 0.5f * lead * lead;
    start.z = position->z + v->z * lead;
    fall = v->y + gravity * lead;
    velocity.x = v->x;
    velocity.y = fall;
    velocity.z = v->z;
    if (motion->p48 < travel * travel * horizontal)
        travel = motion->p38 * InverseSqrt(horizontal);
    root = (fall + Sqrt(fall * fall - gravity * motion->p4C)) * motion->p50;
    if (root < travel)
        travel = root;
    Set(&acceleration, 0.0f, gravity, 0.0f);
    if (MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(&hit_time, &hit_point, fallback, &start, &velocity, &acceleration, motion->p40, motion->p44,
                    radius, travel)) {
        Vec3 reached;
        Vec3 delta;
        float left;

        reached.y = start.y + velocity.y * hit_time + gravity * 0.5f * hit_time * hit_time;
        reached.x = start.x + velocity.x * hit_time;
        reached.z = start.z + velocity.z * hit_time;
        Sub(&delta, &reached, &hit_point);
        NormalizeOr(&body->normal, &delta, fallback);
        left = lead + hit_time - motion->p34;
        body->flags |= 0x10;
        body->remaining = Positive(left);
    } else if (travel == remaining) {
        body->flags |= 1;
    } else {
        body->elapsed = lead + travel;
        body->flags &= ~8;
    }
}
