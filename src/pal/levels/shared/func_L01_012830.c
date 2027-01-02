/* func_L01_012830 -- 748 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the camera pose along its ring of 128 recorded poses: starts a new
 * blend when needed, filters the remaining length, advances by a step of at
 * least 0.01 and stores how much the pose changed. The original subtracts a
 * margin of zero from the length, and so does this source.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_009270.c.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float q[4];
    Vec3 p;
    float yaw;
    float s0;
    float s1;
    float pad[2];
} Pose;

typedef union {
    Pose pose;
    u128 quad[3];
} PoseData;

typedef struct {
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

typedef struct {
    float value;
    float speed;
    float target;
} Filter;

typedef struct {
    Vec3 p;
    float yaw;
    float s0;
    float s1;
} Change;

typedef struct {
    char pad_00[0x40];
    unsigned long flags;
    char pad_48[0x88];
    float rate;
    char pad_D4[0x380 - 0xD4];
    PoseData pose;
    char pad_3B0[0x10];
    Change change;
    char pad_3D8[8];
    Blend blend;
    Filter filter;
    char pad_4AC[4];
    PoseData ring[128];
    int first;
    int count;
} Camera;

extern Camera D_L01_002D5BA0;
extern float D_L01_0031A5B0[4];

extern float fabsf(float x);
extern void func_L01_0118D0(Blend *s, PoseData *a, PoseData *b, float speed);
extern float func_L01_011B00(Blend *s, PoseData *ring, int first, int count, float speed);
extern int func_L01_012168(PoseData *out, Blend *s, PoseData *ring, int first, int count, float distance, float speed);

static __inline__ void CopyPose(PoseData *d, const PoseData *s)
{
    d->quad[0] = s->quad[0];
    d->quad[1] = s->quad[1];
    d->quad[2] = s->quad[2];
}

static __inline__ void Restart(Filter *f)
{
    f->value = f->target;
    f->speed = 0.0f;
}

static __inline__ unsigned char GetFlag(unsigned long flags, int bit)
{
    return (unsigned char)(flags >> bit) & 1;
}

static __inline__ void SetFlag(unsigned long *flags, int bit, long value)
{
    *flags = (*flags & ~(1L << bit)) | (value << bit);
}

static __inline__ void Transform(float *px, float *py, float xx, float xy, float yx, float yy)
{
    float x;
    float y;

    x = xx * *px + xy * *py;
    y = yx * *px + yy * *py;
    *px = x;
    *py = y;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

void func_L01_012830(void)
{
    PoseData last;
    float speed;
    float length;
    float excess;
    float gain;
    float distance;
    int first;

    if (D_L01_002D5BA0.count < 2) {
        CopyPose(&D_L01_002D5BA0.pose, &D_L01_002D5BA0.ring[D_L01_002D5BA0.first]);
        D_L01_002D5BA0.change.p.x = 0.0f;
        D_L01_002D5BA0.change.p.y = 0.0f;
        D_L01_002D5BA0.change.p.z = 0.0f;
        D_L01_002D5BA0.change.yaw = 0.0f;
        D_L01_002D5BA0.change.s0 = 0.0f;
        D_L01_002D5BA0.change.s1 = 0.0f;
        return;
    }
    CopyPose(&last, &D_L01_002D5BA0.pose);
    speed = 1.0f / (D_L01_002D5BA0.rate * 0.11699752f);
    if (GetFlag(D_L01_002D5BA0.flags, 7)) {
        func_L01_0118D0(&D_L01_002D5BA0.blend, &D_L01_002D5BA0.ring[D_L01_002D5BA0.first],
                    &D_L01_002D5BA0.ring[(D_L01_002D5BA0.first + 1) & 0x7F], speed);
        Restart(&D_L01_002D5BA0.filter);
    }
    length = func_L01_011B00(&D_L01_002D5BA0.blend, D_L01_002D5BA0.ring, D_L01_002D5BA0.first,
                         D_L01_002D5BA0.count, speed);
    D_L01_002D5BA0.filter.value = length;
    Transform(&D_L01_002D5BA0.filter.value, &D_L01_002D5BA0.filter.speed, D_L01_0031A5B0[0],
              D_L01_0031A5B0[1], D_L01_0031A5B0[2], D_L01_0031A5B0[3]);
    if (D_L01_002D5BA0.filter.value < 0.0f) {
        Restart(&D_L01_002D5BA0.filter);
    }
    if (length > 0.0f) {
        excess = length - 0.0f;
        gain = excess * 0.01f + 1.0f;
        distance = (length - D_L01_002D5BA0.filter.value) * gain;
        distance = Min(distance, excess);
    } else {
        distance = length - D_L01_002D5BA0.filter.value;
    }
    distance = Max(distance, 0.01f);
    first = func_L01_012168(&D_L01_002D5BA0.pose, &D_L01_002D5BA0.blend, D_L01_002D5BA0.ring,
                        D_L01_002D5BA0.first, D_L01_002D5BA0.count, distance, speed);
    D_L01_002D5BA0.count -= first - D_L01_002D5BA0.first;
    D_L01_002D5BA0.first = first & 0x7F;
    SetFlag(&D_L01_002D5BA0.flags, 7, D_L01_002D5BA0.count < 2);
    D_L01_002D5BA0.change.p.x = D_L01_002D5BA0.pose.pose.p.x - last.pose.p.x;
    D_L01_002D5BA0.change.p.y = D_L01_002D5BA0.pose.pose.p.y - last.pose.p.y;
    D_L01_002D5BA0.change.p.z = D_L01_002D5BA0.pose.pose.p.z - last.pose.p.z;
    D_L01_002D5BA0.change.yaw = D_L01_002D5BA0.pose.pose.yaw - last.pose.yaw;
    D_L01_002D5BA0.change.s0 = D_L01_002D5BA0.pose.pose.s0 - last.pose.s0;
    D_L01_002D5BA0.change.s1 = D_L01_002D5BA0.pose.pose.s1 - last.pose.s1;
}
