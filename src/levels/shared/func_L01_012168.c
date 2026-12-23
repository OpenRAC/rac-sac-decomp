/* func_L01_012168 -- 1736 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances along a ring of 128 recorded poses by a given distance and writes the blended pose
 * reached. Each pair of poses is cut into short steps whose lengths are measured one by one.
 * Returns the index of the pose the walk stopped after.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Quat {
    float x, y, z, w;
} Quat;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Matrix4 {
    float m[4][4];
} Matrix4;

typedef struct PoseValues {
    Quat rotation;                  /* 0x00 */
    Vec3 position;                  /* 0x10 */
    float yaw;                      /* 0x1C */
    float unk_20;                   /* 0x20 */
    float unk_24;                   /* 0x24 */
} PoseValues;

typedef union Pose {
    PoseValues v;
    u128 quad[3];
} Pose;                             /* 0x30 */

/* A pose is copied sixteen bytes at a time. */
#define COPY_POSE(out, in) \
    { \
        (out)->quad[0] = (in)->quad[0]; \
        (out)->quad[1] = (in)->quad[1]; \
        (out)->quad[2] = (in)->quad[2]; \
    }

typedef struct PoseWalk {
    Vec3 start;                     /* 0x00 */
    Vec3 end;                       /* 0x0C */
    char pad_18[8];
    Pose from;                      /* 0x20 */
    Pose to;                        /* 0x50 */
    Vec3 fromPoint;                 /* 0x80 */
    Vec3 toPoint;                   /* 0x8C */
    Vec3 delta;                     /* 0x98 */
    float length;                   /* 0xA4 */
    float remaining;                /* 0xA8 */
    float t;                        /* 0xAC */
    float step;                     /* 0xB0 */
    int stepsLeft;                  /* 0xB4 */
} PoseWalk;

extern Vec3 g_zeroVec3;

extern float sqrtf(float x);
extern void Quat_ConvertToRotMatrix__FP7MATRIX4PC4QUAT(Matrix4 *out, const Quat *q);
extern void func_L01_0116B8(Pose *out, float t, Pose *a, Pose *b);
extern void func_L01_00B120(Vec3 *out, const Matrix4 *m, const Vec3 *in, float a, float b, float c);

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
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

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* The point a pose reaches in the world. */
static __inline__ void GetPosePoint(Vec3 *out, const Pose *pose)
{
    Matrix4 m;

    Quat_ConvertToRotMatrix__FP7MATRIX4PC4QUAT(&m, &pose->v.rotation);
    func_L01_00B120(out, &m, &pose->v.position, pose->v.yaw, pose->v.unk_20, pose->v.unk_24);
}

/* The same point, relative to the pose's position. */
static __inline__ void GetPoseOffset(Vec3 *out, const Pose *pose)
{
    Matrix4 m;

    Quat_ConvertToRotMatrix__FP7MATRIX4PC4QUAT(&m, &pose->v.rotation);
    func_L01_00B120(out, &m, &g_zeroVec3, pose->v.yaw, pose->v.unk_20, pose->v.unk_24);
}

/* Distance between two points given relative to the positions of two poses. */
static __inline__ float GetPointDistance(const Vec3 *offsetA, const Vec3 *offsetB, const Pose *a, const Pose *b)
{
    Vec3 delta;
    Vec3 move;

    Subtract(&delta, offsetB, offsetA);
    Subtract(&move, &b->v.position, &a->v.position);
    Add(&delta, &delta, &move);
    return Length(&delta);
}

static __inline__ float GetPoseDistance(const Pose *a, const Pose *b)
{
    Vec3 offsetA;
    Vec3 offsetB;

    GetPoseOffset(&offsetA, a);
    GetPoseOffset(&offsetB, b);
    return GetPointDistance(&offsetA, &offsetB, a, b);
}

int func_L01_012168(Pose *out, PoseWalk *walk, Pose *poses, int index, int count,
                    float distance, float stepsPerUnit)
{
    int last = index + count - 1;
    int current = index;
    Pose *a = &poses[current];
    Pose *b = &poses[(current + 1) & 0x7F];

    for (;;) {
        for (;;) {
            if (distance <= walk->remaining) {
                walk->remaining -= distance;
                if (walk->length < 0.0001f) {
                    COPY_POSE(out, b)
                } else {
                    func_L01_0116B8(out, walk->t + walk->step * (1.0f - walk->remaining / walk->length), a, b);
                }
                return current;
            }
            distance -= walk->remaining;
            if (--walk->stepsLeft == 0) {
                break;
            }
            COPY_POSE(&walk->from, &walk->to)
            walk->t += walk->step;
            walk->fromPoint = walk->toPoint;
            func_L01_0116B8(&walk->to, walk->t + walk->step, a, b);
            GetPosePoint(&walk->toPoint, &walk->to);
            Subtract(&walk->delta, &walk->toPoint, &walk->fromPoint);
            walk->remaining = walk->length = GetPoseDistance(&walk->from, &walk->to);
        }

        current++;
        if (current == last) {
            COPY_POSE(out, b)
            return current;
        }
        walk->start = walk->end;
        a = &poses[current & 0x7F];
        b = &poses[(current + 1) & 0x7F];
        GetPosePoint(&walk->end, b);
        walk->stepsLeft = (int)(GetPoseDistance(a, b) * stepsPerUnit) + 1;
        walk->t = 0.0f;
        walk->step = 1.0f / walk->stepsLeft;
        COPY_POSE(&walk->from, a)
        walk->fromPoint = walk->start;
        func_L01_0116B8(&walk->to, walk->step, a, b);
        GetPosePoint(&walk->toPoint, &walk->to);
        Subtract(&walk->delta, &walk->toPoint, &walk->fromPoint);
        walk->remaining = walk->length = GetPoseDistance(&walk->from, &walk->to);
    }
}
