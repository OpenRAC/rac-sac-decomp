/* func_L01_011178 -- 1344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the current camera pose to a ring of 128 samples, dropping the oldest
 * one when the ring is full, then smooths the ring three times: every inner
 * sample becomes half its old value plus a quarter of each neighbour.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_007BE0.c.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    Quat rotation;
    Vec3 pos;
    float yaw;
    float tilt;
    float distance;
    float pad28[2];
} Pose;

typedef union {
    Pose pose;
    u128 quad[3];
} Sample;

typedef struct {
    char pad00[0x40];
    unsigned long flags;
    char pad48[0xC];
    Vec3 axes[3];
    float f78;
    char pad7C[0x10];
    float f8C;
    char pad90[0x10];
    float yaw;
    char padA4[0x10];
    float fB4;
    char padB8[0x14];
    float distance;
    char padD0[4];
    float fD4;
    char padD8[0x94];
    Vec3 target;
    char pad178[0x88];
    float f200;
    char pad204[0xB0];
    float f2B4;
    char pad2B8[8];
    float f2C0;
    float f2C4;
    char pad2C8[0x1E8];
    Sample samples[128];
    int first;
    int count;
} Camera;

extern Camera D_L01_002D5BA0;

extern float atan2f(float y, float x);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(Quat *out, const Vec3 *axes);

#define COPY_POSE(d, s) \
    { \
        const Sample *from = (s); \
        (d).quad[0] = from->quad[0]; \
        (d).quad[1] = from->quad[1]; \
        (d).quad[2] = from->quad[2]; \
    }

#define WRAP_ANGLE(a) \
    { \
        if ((a) > 3.1415927f) \
            (a) -= 6.2831855f; \
        else if ((a) < -3.1415927f) \
            (a) += 6.2831855f; \
    }

static __inline__ void SetIdentity(Quat *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ const float *MaxRef(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float Max(float a, float b)
{
    return *MaxRef(&a, &b);
}

static __inline__ float WrapAngle(float a)
{
    WRAP_ANGLE(a);
    return a;
}

static __inline__ float NearAngle(float a, float reference)
{
    return WrapAngle(a - reference) + reference;
}

static __inline__ float ClampSymmetric(float v, float limit)
{
    float t = v - limit + __builtin_fabsf(v + limit);

    return (t + limit * 2.0f - __builtin_fabsf(limit * 2.0f - t)) * 0.25f;
}

static __inline__ Pose *AddSample(const Quat *rotation, const Vec3 *pos, float yaw, float tilt, float distance)
{
    Pose *sample;
    int index;

    if (D_L01_002D5BA0.count >= 128) {
        D_L01_002D5BA0.count--;
        D_L01_002D5BA0.first = (D_L01_002D5BA0.first + 1) & 127;
        D_L01_002D5BA0.flags |= 0x80;
    }
    index = (D_L01_002D5BA0.first + D_L01_002D5BA0.count) & 127;
    D_L01_002D5BA0.count++;
    sample = &D_L01_002D5BA0.samples[index].pose;
    sample->rotation = *rotation;
    sample->pos = *pos;
    sample->yaw = yaw;
    sample->tilt = tilt;
    sample->distance = distance;
    return sample;
}

void func_L01_011178(void)
{
    Quat rotation;
    Vec3 pos;
    float keep, reach, height, blend, angle;
    Pose *sample;
    int i;

    SetIdentity(&rotation);
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&rotation, D_L01_002D5BA0.axes);
    AddScaled(&pos, &D_L01_002D5BA0.target, &D_L01_002D5BA0.axes[1], 0.3f);
    reach = D_L01_002D5BA0.distance * D_L01_002D5BA0.fD4;
    keep = D_L01_002D5BA0.f2B4 * D_L01_002D5BA0.fD4;
    height = D_L01_002D5BA0.f8C - 0.3f;
    blend = 1.0f - Max((reach - keep) / (1.0f - keep), 0.0f);
    angle = atan2f(height * reach + D_L01_002D5BA0.f2C4 * blend, D_L01_002D5BA0.f78 * reach);
    D_L01_002D5BA0.yaw = WrapAngle(D_L01_002D5BA0.yaw);
    sample = AddSample(&rotation, &pos, D_L01_002D5BA0.yaw, ClampSymmetric(D_L01_002D5BA0.fB4 - angle, 1.4922565f), D_L01_002D5BA0.distance);
    AddScaled(&sample->pos, &sample->pos, &D_L01_002D5BA0.axes[1], (D_L01_002D5BA0.f2C0 - D_L01_002D5BA0.f200) * blend);
    if (D_L01_002D5BA0.count >= 4) {
        for (i = 0; i < 3; i++) {
            Sample previous;
            int k, last;

            COPY_POSE(previous, &D_L01_002D5BA0.samples[(D_L01_002D5BA0.first + 1) & 127]);
            last = D_L01_002D5BA0.first + D_L01_002D5BA0.count - 1;
            for (k = D_L01_002D5BA0.first + 2; k < last; k++) {
                Sample *current = &D_L01_002D5BA0.samples[k & 127];
                Sample *next = &D_L01_002D5BA0.samples[(k + 1) & 127];
                Vec3 mean;
                float before, after, yaw, tilt, distance;

                yaw = current->pose.yaw;
                before = NearAngle(previous.pose.yaw, yaw);
                after = NearAngle(next->pose.yaw, yaw);
                mean.x = (previous.pose.pos.x + next->pose.pos.x) * 0.25f + current->pose.pos.x * 0.5f;
                mean.y = (previous.pose.pos.y + next->pose.pos.y) * 0.25f + current->pose.pos.y * 0.5f;
                mean.z = (previous.pose.pos.z + next->pose.pos.z) * 0.25f + current->pose.pos.z * 0.5f;
                yaw = (before + after) * 0.25f + yaw * 0.5f;
                WRAP_ANGLE(yaw);
                tilt = (previous.pose.tilt + next->pose.tilt) * 0.25f + current->pose.tilt * 0.5f;
                distance = (previous.pose.distance + next->pose.distance) * 0.25f + current->pose.distance * 0.5f;
                COPY_POSE(previous, current);
                Copy(&current->pose.pos, &mean);
                current->pose.yaw = yaw;
                current->pose.tilt = tilt;
                current->pose.distance = distance;
            }
        }
    }
}
