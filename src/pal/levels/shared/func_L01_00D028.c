/* func_L01_00D028 -- 1348 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the camera around its focus so that the point of interest stays in the
 * picture: the angle needed is worked out on the ground plane from the point's
 * direction, its radius and the field of view, and is limited in each frame.
 */

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct Spring {
    float value;                    /* 0x00 */
    float rate;                     /* 0x04 */
    float target;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    int mode;                       /* 0x10 */
} Spring;

typedef struct CameraFlags {
    unsigned char unk_0_0 : 5;
    unsigned char trackDisabled : 1; /* bit 5 */
    unsigned char unk_0_6 : 2;
    unsigned char unk_1;
    unsigned char unk_2_0 : 1;
    unsigned char trackPoint : 1;   /* bit 17 */
    unsigned char unk_2_2 : 6;
    unsigned char unk_3[5];
} __attribute__((aligned(8))) CameraFlags;

typedef struct CameraDriver {
    char pad_000[0x40];
    CameraFlags flags;              /* 0x040 */
    char pad_048[0x0C];
    VEC3 forward;                   /* 0x054 */
    VEC3 up;                        /* 0x060 */
    VEC3 side;                      /* 0x06C */
    Spring radius;                  /* 0x078 */
    Spring height;                  /* 0x08C */
    Spring azimuth;                 /* 0x0A0 */
    Spring elevation;               /* 0x0B4 */
    char pad_0C8[4];
    float distance;                 /* 0x0CC */
    float goalDistance;             /* 0x0D0 */
    char pad_0D4[0x98];
    VEC3 focus;                     /* 0x16C */
    char pad_178[0xDC];
    VEC3 point;                     /* 0x254 */
    float pointRadius;              /* 0x260 */
    float pointMargin;              /* 0x264 */
    char pad_268[0xEC];
    float azimuthSum;               /* 0x354 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;
extern float atan2f(float y, float x);
extern float sqrtf(float x);
extern float asinf(float x);
extern float CAMERA_GetFov__Fv(void);
extern void func_L01_00AA20(VEC3 *out, float azimuth, float elevation, float radius, float height);

static __inline__ unsigned char IsTracking(const CameraDriver *driver)
{
    return driver->flags.trackPoint;
}

static __inline__ unsigned char IsTrackingDisabled(const CameraDriver *driver)
{
    return driver->flags.trackDisabled;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

void func_L01_00D028(void)
{
    if (!IsTracking(&D_L01_002D5BA0))
        D_L01_002D5BA0.flags.trackDisabled = 0;
    if (!IsTrackingDisabled(&D_L01_002D5BA0) && IsTracking(&D_L01_002D5BA0)) {
        const VEC3 *forward = &D_L01_002D5BA0.forward;
        float radius = D_L01_002D5BA0.pointRadius;
        VEC3 focus;
        VEC3 offset;
        VEC3 toPoint;
        float scale;
        float radiusSquared;
        float x;
        float y;
        float distanceSquared;

        scale = D_L01_002D5BA0.distance / D_L01_002D5BA0.goalDistance;
        AddScaled(&focus, &D_L01_002D5BA0.focus, &D_L01_002D5BA0.up, 0.3f);
        func_L01_00AA20(&offset, D_L01_002D5BA0.azimuth.value, D_L01_002D5BA0.elevation.value,
                        D_L01_002D5BA0.radius.value * scale, (D_L01_002D5BA0.height.value - 0.3f) * scale);
        Subtract(&toPoint, &D_L01_002D5BA0.point, &focus);
        x = Dot(&toPoint, forward);
        y = Dot(&toPoint, &D_L01_002D5BA0.side);
        distanceSquared = (offset.x - x) * (offset.x - x) + (offset.y - y) * (offset.y - y);
        radiusSquared = radius * radius;
        if (!(distanceSquared <= 0.0001f)) {
            float opposite = D_L01_002D5BA0.azimuth.value - 3.1415927f;
            float angle = atan2f(y, x);
            float goal;
            float turn;
            float pointSquared;

            if (distanceSquared > radiusSquared) {
                float half = asinf(radius / sqrtf(distanceSquared));
                float view = CAMERA_GetFov__Fv() + D_L01_002D5BA0.pointMargin;
                float low = 0.0f;
                float high = 3.1415927f;
                float limit = *Clamp(&view, &low, &high);

                if (limit < half) {
                    goal = angle;
                } else {
                    float spare = limit - half;
                    float first = angle - spare;
                    float last = angle + spare;
                    float before = WrapAngle(opposite - first);
                    float after = WrapAngle(last - opposite);

                    if (before < 0.0f)
                        goal = first;
                    else if (after < 0.0f)
                        goal = last;
                    else
                        return;
                }
            } else {
                goal = angle;
            }
            turn = WrapAngle(goal - opposite) * 0.6f;
            if (turn < -420.0f * 3.1415927f / 180.0f * (1.0f / 25.0f))
                turn = -420.0f * 3.1415927f / 180.0f * (1.0f / 25.0f);
            else if (turn > 420.0f * 3.1415927f / 180.0f * (1.0f / 25.0f))
                turn = 420.0f * 3.1415927f / 180.0f * (1.0f / 25.0f);
            pointSquared = x * x + y * y;
            if (pointSquared < radiusSquared && radius >= 0.0101f)
                turn *= (sqrtf(pointSquared) - 0.01f) / (radius - 0.01f);
            D_L01_002D5BA0.azimuth.value += turn;
            D_L01_002D5BA0.azimuthSum += turn;
        }
    }
}
