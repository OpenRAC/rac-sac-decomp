/* func_L01_0118D0 -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a blended move between two poses. Computes the tracked point of both
 * poses, sets the number of steps to the distance times the speed plus one,
 * copies the first pose as the start pose, evaluates the first blended pose
 * and stores the step vector and its length.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_008330.c.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Pose {
    float q[4];
    Vec3 p;
    float yaw;
    float s0;
    float s1;
    float pad[2];
} Pose;

typedef union PoseData {
    Pose pose;
    u128 quad[3];
} PoseData;

typedef struct Blend {
    Vec3 from;
    Vec3 to;
    char pad_18[8];
    PoseData start;
    PoseData cur;
    Vec3 prev;
    Vec3 next;
    Vec3 step;
    float lenA4;
    float lenA8;
    int index;
    float rate;
    int count;
} Blend;

extern float sqrtf(float x);
extern float *Quat_ConvertToRotMatrix__FP7MATRIX4PC4QUAT(float *m, float *q);
extern void func_L01_00B120(float angle_a, float angle_b, float length, Vec3 *out, float *matrix, Vec3 *base);
extern void func_L01_0116B8(Pose *out, float t, Pose *a, Pose *b);

static __inline__ float Dist(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    float sq = dx * dx + dy * dy + dz * dz;

    return sqrtf(sq);
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Len(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Track(Vec3 *out, Pose *p)
{
    float m[16];

    Quat_ConvertToRotMatrix__FP7MATRIX4PC4QUAT(m, p->q);
    func_L01_00B120(p->yaw, p->s0, p->s1, out, m, &p->p);
}

void func_L01_0118D0(Blend *s, PoseData *a, PoseData *b, float speed)
{
    int n;

    Track(&s->from, &a->pose);
    Track(&s->to, &b->pose);
    n = (int)(Dist(&s->to, &s->from) * speed) + 1;
    s->index = 0;
    s->count = n;
    s->rate = 1.0f / (float)n;
    s->start.quad[0] = a->quad[0];
    s->start.quad[1] = a->quad[1];
    s->start.quad[2] = a->quad[2];
    s->prev = s->from;
    func_L01_0116B8(&s->cur.pose, s->rate, &a->pose, &b->pose);
    Track(&s->next, &s->cur.pose);
    Sub(&s->step, &s->next, &s->prev);
    s->lenA8 = s->lenA4 = Len(&s->step);
}
