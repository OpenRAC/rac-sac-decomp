/* func_L01_1827D8 -- 1024 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drives the three states of an actor's aiming view: easing the camera offset,
 * angle, zoom and body pose into the aim, holding them, and easing out again.
 * The retail code really multiplies the third pose component by zero and adds
 * the zero start value of the push distance.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_069BA0.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_000[0x604];
    Vec3 forward;             /* 0x604 */
    char pad_610[0xC];
    int aimState;             /* 0x61C */
    char pad_620[0x6C];
    Vec3 offset;              /* 0x68C */
    float tilt;               /* 0x698 */
    char pad_69C[0x10];
    unsigned int flag0 : 1;   /* 0x6AC */
    unsigned int posed : 1;
    unsigned int flags2 : 30;
    Vec3 aimOffset;           /* 0x6B0 */
    Vec3 baseOffset;          /* 0x6BC */
    char pad_6C8[8];
    float startAngle;         /* 0x6D0 */
    float endAngle;           /* 0x6D4 */
    float angle;              /* 0x6D8 */
    char pad_6DC[4];
    float time;               /* 0x6E0 */
    float step;               /* 0x6E4 */
    char pad_6E8[8];
    float weight;             /* 0x6F0 */
    char pad_6F4[0xC];
    float zoomX;              /* 0x700 */
    float zoomY;              /* 0x704 */
    float zoomYEnd;           /* 0x708 */
    float zoomXEnd;           /* 0x70C */
    Vec3 pose;                /* 0x710 */
    Vec3 basePose;            /* 0x71C */
} Actor;

extern void func_L01_181E90(Actor *a);
extern void func_L01_1825A0(Actor *a, int on);

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float Square(float v)
{
    return v * v;
}

static __inline__ float EaseIn(float t)
{
    return (t + t) * t;
}

static __inline__ float EaseInOut(float t)
{
    if (t < 0.5f)
        return EaseIn(t);
    return 1.0f - EaseIn(1.0f - t);
}

static __inline__ void Copy3(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Blend3(Vec3 *out, Vec3 *a, float wa, Vec3 *b, float wb)
{
    out->x = a->x * wa + b->x * wb;
    out->y = a->y * wa + b->y * wb;
    out->z = a->z * wa + b->z * wb;
}

static __inline__ void AddScaled3(Vec3 *out, Vec3 *a, Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void SubScaled3(Vec3 *out, Vec3 *v, float k)
{
    out->x = out->x - v->x * k;
    out->y = out->y - v->y * k;
    out->z = out->z - v->z * k;
}

static __inline__ void SetPose(Actor *a, float k)
{
    a->pose.x = a->basePose.x + k * -0.25f;
    a->pose.y = a->basePose.y + k * -0.5f;
    a->pose.z = a->basePose.z + k * 0.0f;
}

void func_L01_1827D8(Actor *a)
{
    Vec3 far;
    float t;
    float in;
    float out;
    float push;
    float late;
    float ease;

    switch (a->aimState) {
    case 1:
        a->zoomX = Lerp(1.0f, a->zoomXEnd, a->time);
        t = a->time;
        a->zoomY = Lerp(0.8f, a->zoomYEnd, t);
        if (t < 0.5f) {
            in = EaseIn(t);
        } else {
            t = 1.0f - EaseIn(1.0f - t);
            in = t;
        }
        out = 1.0f - in;
        a->angle = Lerp(a->endAngle, a->startAngle, in);
        push = Lerp(0.0f, 1.0f, Square(Square(out)));
        AddScaled3(&far, &a->baseOffset, &a->forward, 1.0f);
        Blend3(&a->offset, &far, out, &a->aimOffset, in);
        a->tilt = out * -0.5f;
        SubScaled3(&a->offset, &a->forward, push);
        if (a->time <= 0.5f) {
            late = a->time * 2.0f;
            SetPose(a, EaseInOut(late));
            a->weight = 1.0f - late;
            a->posed = 1;
        }
        if (a->time <= 0.30000007f)
            func_L01_1825A0(a, 0);
        a->time += a->step;
        break;
    case 2:
        Copy3(&a->offset, &a->baseOffset);
        func_L01_181E90(a);
        Copy3(&a->pose, &a->basePose);
        break;
    case 3:
        ease = EaseInOut(a->time);
        SetPose(a, ease);
        a->angle = a->startAngle * (1.0f - ease);
        a->weight = 1.0f - a->time;
        AddScaled3(&a->offset, &a->baseOffset, &a->forward, ease * 0.5f);
        a->time += a->step;
        break;
    }
}
