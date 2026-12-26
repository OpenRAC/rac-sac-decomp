/* func_L01_00FE50 -- 2544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fits the wanted view of the follow camera into the level. When the flag that asks for it is not
 * set, the view only gets the largest distance. Else the view is placed, a query with the size of the camera moves it
 * out of the geometry, and a hit gives new angles; the angles take the speed that points into the
 * hit out of the drift of the camera. The line to the eye is then measured: a wall in front
 * shortens the distance by a limited step, a free line lengthens it. The work is repeated, sixteen
 * times at most, while a hit remains and the camera asks for it.
 * The limit is compared with the length twice; the second test clears the timer. The length of the
 * side vector is divided into one without a test for zero. The query is passed with its normal not
 * set.
 * Behind the query the source notes whether the line was clear at the first try; the result is
 * never read and the compiler removes the test. Its trace: the address of the axes of the camera is
 * made again behind a hit although a register holds it.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_006798.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix3 {
    Vec3 row[3];
} Matrix3;

typedef struct Input {
    float side;
    float height;
    float yaw;
    float pitch;
    float distance;
    float timer;
    unsigned char blocked;
} Input;

typedef struct Query {
    Vec3 target;
    Vec3 start;
    Vec3 end;
    float nearRadius;
    float farRadius;
    Vec3 normal;
    float side;
    float height;
    Vec3 up;
    Vec3 right;
    float sideLimit;
    float heightLimit;
    float value_60;
    Vec3 motion;
} Query;

typedef struct Camera {
    char pad_00[0x40];
    unsigned long flags;                /* 0x040 */
    char pad_48[0xC];
    Matrix3 axes;                       /* 0x054 */
    float radius;                       /* 0x078 */
    char pad_7C[0x10];
    float height;                       /* 0x08C */
    char pad_90[0x40];
    float maxDistance;                  /* 0x0D0 */
    char pad_D4[0xC];
    float pitchSpeed;                   /* 0x0E0 */
    float yawSpeed;                     /* 0x0E4 */
    char pad_E8[0x68];
    float yawDrift;                     /* 0x150 */
    char pad_154[0x18];
    Vec3 target;                        /* 0x16C */
    char pad_178[0x50];
    Vec3 axis;                          /* 0x1C8 */
    char pad_1D4[0xB8];
    float nearRadius;                   /* 0x28C */
    float farRadius;                    /* 0x290 */
    float forwardOffset;                /* 0x294 */
    float upOffset;                     /* 0x298 */
    float sideLimit;                    /* 0x29C */
    float heightLimit;                  /* 0x2A0 */
    float value_2A4;                    /* 0x2A4 */
    char pad_2A8[0xC];
    float minDistance;                  /* 0x2B4 */
    float longDistance;                 /* 0x2B8 */
    float maxStep;                      /* 0x2BC */
    char pad_2C0[8];
    int state;                          /* 0x2C8 */
    char pad_2CC[0x9C];
    Vec3 motion;                        /* 0x368 */
} Camera;

extern Camera D_L01_002D5BA0;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float floorf(float x);
extern int func_L01_00EDA0(void);
extern void func_L01_00F9B0(Input *input, const Vec3 *target);
extern void func_L01_00B538(Vec3 *position, Vec3 *direction, const Vec3 *target, float yaw, float pitch, float distance);
extern void func_L01_00EA58(Vec3 *start, Vec3 *end, const Vec3 *target, const Vec3 *position, const Vec3 *direction, float scale);
extern int func_L01_016A08(Query *query, int include, int exclude);
extern void func_L01_00ADB8(const Vec3 *position, const Matrix3 *axes, const Vec3 *target, float *yaw, float *pitch, float radius, float height);
extern float func_L01_00ECC8(const Vec3 *start, const Vec3 *direction, float distance, float minDistance, float radius, float margin);
extern void func_L01_00E988(Vec3 *out, const Vec3 *in, const Vec3 *direction, float scale);

static __inline__ unsigned char GetFlag(unsigned long flags, int bit)
{
    return (unsigned char)(flags >> bit) & 1;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    float x = a->x;
    float y = a->y;
    float z = a->z;

    out->x = x + b->x * s;
    out->y = y + b->y * s;
    out->z = z + b->z * s;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float s)
{
    out->x = s * in->x;
    out->y = s * in->y;
    out->z = s * in->z;
}

static __inline__ void Cross(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(Dot(v, v));
}

static __inline__ void Normalize(Vec3 *v)
{
    Scale(v, v, 1.0f / Length(v));
}

static __inline__ float TakeLength(Vec3 *v)
{
    float length = Length(v);

    Scale(v, v, 1.0f / length);
    return length;
}

static __inline__ void NormalizeSafe(Vec3 *out, const Vec3 *in)
{
    float squared = Dot(in, in);

    if (squared < 9.5367431640625e-07f)
        return;
    Scale(out, in, 1.0f / sqrtf(squared));
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ const float *Smaller(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float NoMoreThanZero(float a)
{
    return (a - fabsf(a)) * 0.5f;
}

static __inline__ float NoLessThanZero(float a)
{
    return (a + fabsf(a)) * 0.5f;
}

static __inline__ float Clamp(float value, float low, float high)
{
    float twice = high + high;
    float sum = value + low + fabsf(low - value);

    return (sum + twice - fabsf(twice - sum)) * 0.25f;
}

static __inline__ float Wrap(float angle)
{
    return angle - floorf(angle * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
}

int func_L01_00FE50(Input *input)
{
    Vec3 target;
    Query query;
    Vec3 eye;
    Vec3 direction;
    Vec3 end;
    Vec3 delta;
    Vec3 moved;
    float yaw;
    float pitch;
    float reach;
    float limit;
    int tries;
    int skip;
    int hit;
    int clearAtOnce;
    const Matrix3 *axes;

    if (!func_L01_00EDA0()) {
        input->distance = D_L01_002D5BA0.maxDistance;
        return 1;
    }
    axes = &D_L01_002D5BA0.axes;
    AddScaled(&target, &D_L01_002D5BA0.target, &axes->row[1], 0.3f);
    skip = GetFlag(D_L01_002D5BA0.flags, 1) ^ 1;
    tries = 0;
    do {
        float maxDistance;
        float part;
        float ratio;
        float radius;
        float height;
        float scale;
        float length;
        float distance;
        float wide;
        float room;

        func_L01_00F9B0(input, &target);
        maxDistance = D_L01_002D5BA0.maxDistance;
        part = input->distance / maxDistance;
        radius = D_L01_002D5BA0.radius * part;
        height = (D_L01_002D5BA0.height - 0.3f) * part;
        ratio = D_L01_002D5BA0.nearRadius / D_L01_002D5BA0.farRadius;
        scale = ratio + (1.0f - ratio) * part;
        func_L01_00B538(&eye, &direction, &target, input->yaw, input->pitch, input->distance);
        func_L01_00EA58(&query.start, &end, &target, &eye, &direction, scale);
        query.target = target;
        query.end = end;
        query.nearRadius = D_L01_002D5BA0.nearRadius;
        query.farRadius = scale * D_L01_002D5BA0.farRadius;
        query.side = input->side;
        query.height = input->height;
        query.up = D_L01_002D5BA0.axes.row[1];
        query.sideLimit = D_L01_002D5BA0.sideLimit - 0.3f;
        query.heightLimit = D_L01_002D5BA0.heightLimit - 0.3f;
        query.value_60 = D_L01_002D5BA0.value_2A4;
        Cross(&query.right, &D_L01_002D5BA0.axes.row[1], &direction);
        Normalize(&query.right);
        query.motion = D_L01_002D5BA0.motion;
        hit = !skip && func_L01_016A08(&query, 0x1020, 0);
        clearAtOnce = !hit && !skip && tries == 0;
        end = query.end;
        input->side = query.side;
        input->height = query.height;
        if (!hit) {
            if (input->distance == maxDistance && !skip)
                break;
        } else {
            const Matrix3 *frame = &D_L01_002D5BA0.axes;
            float step;
            float turn;

            AddScaled(&eye, &end, &frame->row[1], D_L01_002D5BA0.upOffset);
            Subtract(&delta, &eye, &target);
            NormalizeSafe(&direction, &delta);
            AddScaled(&eye, &eye, &direction, D_L01_002D5BA0.forwardOffset);
            func_L01_00ADB8(&eye, &D_L01_002D5BA0.axes, &target, &yaw, &pitch, radius, height);
            step = Wrap(yaw - input->yaw);
            if (step < 0.0f) {
                if (D_L01_002D5BA0.yawDrift > 0.0f)
                    D_L01_002D5BA0.yawDrift = NoLessThanZero(D_L01_002D5BA0.yawDrift + step);
                if (D_L01_002D5BA0.yawSpeed > 0.0f)
                    D_L01_002D5BA0.yawSpeed = NoLessThanZero(D_L01_002D5BA0.yawSpeed + step);
            } else if (step > 0.0f) {
                if (D_L01_002D5BA0.yawDrift < 0.0f)
                    D_L01_002D5BA0.yawDrift = NoMoreThanZero(D_L01_002D5BA0.yawDrift + step);
                if (D_L01_002D5BA0.yawSpeed < 0.0f)
                    D_L01_002D5BA0.yawSpeed = NoMoreThanZero(D_L01_002D5BA0.yawSpeed + step);
            }
            input->yaw = yaw;
            if (fabsf(input->pitch - pitch) < 0.01745329238474369f) {
                func_L01_00B538(&eye, &direction, &target, input->yaw, input->pitch, input->distance);
                func_L01_00EA58(&query.start, &end, &target, &eye, &direction, scale);
            } else {
                turn = pitch - input->pitch;
                if (turn < 0.0f && D_L01_002D5BA0.pitchSpeed > 0.0f)
                    D_L01_002D5BA0.pitchSpeed = NoLessThanZero(D_L01_002D5BA0.pitchSpeed + turn);
                else if (turn > 0.0f && D_L01_002D5BA0.pitchSpeed < 0.0f)
                    D_L01_002D5BA0.pitchSpeed = NoMoreThanZero(D_L01_002D5BA0.pitchSpeed + turn);
                input->pitch = pitch;
            }
        }
        Subtract(&delta, &end, &query.start);
        length = TakeLength(&delta);
        wide = D_L01_002D5BA0.farRadius * 0.9f;
        room = func_L01_00ECC8(&query.start, &delta, D_L01_002D5BA0.maxDistance, D_L01_002D5BA0.minDistance - 0.1f, wide, 0.1f);
        limit = room;
        if (limit < length) {
            distance = length - Min(length - limit, D_L01_002D5BA0.maxStep);
            input->blocked = 1;
        } else {
            reach = length + fabsf(Dot(&D_L01_002D5BA0.axis, &delta));
            length = distance = *Smaller(&reach, &limit);
        }
        if (!(distance < D_L01_002D5BA0.longDistance))
            D_L01_002D5BA0.state = 5;
        distance = Max(distance, D_L01_002D5BA0.minDistance);
        if (limit < length)
            input->timer = 0.0f;
        AddScaled(&end, &query.start, &delta, distance);
        Subtract(&moved, &end, &target);
        func_L01_00E988(&moved, &moved, &direction, scale);
        input->distance = Clamp(Length(&moved), D_L01_002D5BA0.minDistance, maxDistance);
        if (!GetFlag(D_L01_002D5BA0.flags, 9) || !hit)
            break;
        skip = GetFlag(D_L01_002D5BA0.flags, 1) ^ 1;
    } while (++tries < 16);
    return 1;
}
