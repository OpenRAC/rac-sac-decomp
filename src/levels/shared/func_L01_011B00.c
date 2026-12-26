/* func_L01_011B00 -- 1636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the length of the path between a running blend of two camera poses and the last pose
 * of a ring of 128 recorded poses. It works on copies of the blend, so the blend itself is not
 * changed: it adds the length of each remaining step of the current pair of poses, then cuts
 * the next pair into steps, until the last recorded pose is reached. The original also works
 * out the vector of each step and keeps the start point of each pair without reading them, and
 * so does this source.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/01_pokitaru/LEVEL_01_008558.c.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float q[4];
    Vec3 p;
    float yaw;
    float pitch;
    float distance;
    float pad[2];
} Pose;

typedef union {
    Pose pose;
    u128 quad[3];
} PoseData;

typedef struct {
    Vec3 from;
    Vec3 to;
    char pad18[8];
    PoseData start;
    PoseData cur;
    Vec3 prev;
    Vec3 next;
    Vec3 step;
    float lengthA4;
    float length;
    float time;
    float rate;
    int count;
} Blend;

extern Vec3 g_zeroVec3;
extern float sqrtf(float x);
extern void Quat_ConvertToRotMatrix__FP7MATRIX4PC4QUAT(float *m, const float *q);
extern void func_L01_00B120(float angle_a, float angle_b, float length, Vec3 *out, float *matrix, Vec3 *base);
extern void func_L01_0116B8(Pose *out, float t, Pose *a, Pose *b);

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void CopyPose(PoseData *d, const PoseData *s)
{
    d->quad[0] = s->quad[0];
    d->quad[1] = s->quad[1];
    d->quad[2] = s->quad[2];
}

/* The point a pose reaches in the world. */
static __inline__ void Place(Vec3 *out, Pose *p)
{
    float m[16];

    Quat_ConvertToRotMatrix__FP7MATRIX4PC4QUAT(m, p->q);
    func_L01_00B120(p->yaw, p->pitch, p->distance, out, m, &p->p);
}

/* The same point, relative to the pose's position. */
static __inline__ void Offset(Vec3 *out, Pose *p)
{
    float m[16];

    Quat_ConvertToRotMatrix__FP7MATRIX4PC4QUAT(m, p->q);
    func_L01_00B120(p->yaw, p->pitch, p->distance, out, m, &g_zeroVec3);
}

static __inline__ float PoseDistance(Pose *a, Pose *b)
{
    Vec3 from;
    Vec3 to;

    Offset(&from, a);
    Offset(&to, b);
    {
        Vec3 path;
        Vec3 move;

        Sub(&path, &to, &from);
        Sub(&move, &b->p, &a->p);
        Add(&path, &path, &move);
        return Length(&path);
    }
}

float func_L01_011B00(Blend *s, PoseData *ring, int first, int count, float speed)
{
    int last;
    int index;
    PoseData *a;
    PoseData *b;
    Vec3 from;
    Vec3 to;
    Vec3 prev;
    Vec3 next;
    PoseData start;
    PoseData cur;
    float length;
    float part;
    float time;
    float rate;
    int steps;

    last = first + count - 1;
    index = first;
    a = &ring[index];
    b = &ring[(index + 1) & 0x7F];
    from = s->from;
    to = s->to;
    prev = s->prev;
    next = s->next;
    part = s->length;
    time = s->time;
    rate = s->rate;
    steps = s->count;
    start.quad[0] = s->start.quad[0];
    start.quad[1] = s->start.quad[1];
    start.quad[2] = s->start.quad[2];
    cur.quad[0] = s->cur.quad[0];
    cur.quad[1] = s->cur.quad[1];
    cur.quad[2] = s->cur.quad[2];
    length = 0.0f;
    for (;;) {
        length += part;
        while (--steps != 0) {
            time += rate;
            prev = next;
            CopyPose(&start, &cur);
            func_L01_0116B8(&cur.pose, time + rate, &a->pose, &b->pose);
            Place(&next, &cur.pose);
            {
                Vec3 step;

                Sub(&step, &next, &prev);
                part = PoseDistance(&start.pose, &cur.pose);
                length += part;
            }
        }
        if (++index == last)
            break;
        a = &ring[index & 0x7F];
        b = &ring[(index + 1) & 0x7F];
        from = to;
        Place(&to, &b->pose);
        steps = (int)(PoseDistance(&a->pose, &b->pose) * speed) + 1;
        time = 0.0f;
        rate = 1.0f / (float)steps;
        prev = from;
        CopyPose(&start, a);
        func_L01_0116B8(&cur.pose, rate, &a->pose, &b->pose);
        Place(&next, &cur.pose);
        {
            Vec3 step;

            Sub(&step, &next, &prev);
            part = PoseDistance(&start.pose, &cur.pose);
        }
    }
    return length;
}
