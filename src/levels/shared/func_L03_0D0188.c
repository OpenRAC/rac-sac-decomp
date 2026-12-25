/* func_L03_0D0188 -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes a velocity that leads from `from` toward `to`: the horizontal
 * direction to the target is raised by 45 degrees and scaled by a speed derived
 * from the distance. The start point takes its height from the target, so the
 * height difference is always zero, but it is still computed.
 */

typedef struct Vec3 { float x, y, z; } Vec3;

extern const Vec3 G_UpVector;
extern float sqrtf(float x);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(Vec3 *out, const Vec3 *v, const Vec3 *n, float sine, float cosine);

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void ScaleBy(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    Set(out, x, y, z);
}

void func_L03_0D0188(Vec3 *velocity, const Vec3 *from, const Vec3 *to)
{
    Vec3 start;
    Vec3 dir;
    Vec3 axis;
    float distance;
    float time;
    float speed;

    start.x = from->x;
    start.z = from->z;
    start.y = to->y;
    Sub(&dir, to, &start);
    distance = Length(&dir);
    time = sqrtf((distance + 0.7f) * 0.02f);
    speed = distance * 0.02f / time;
    ScaleBy(&dir, 1.0f / distance);
    Cross(&axis, &dir, &G_UpVector);
    RotateVec3__FP4VEC3PC4VEC3T1ff(&dir, &dir, &axis, 0.707106769f, 0.707106769f);
    Scale(velocity, &dir, speed);
}
