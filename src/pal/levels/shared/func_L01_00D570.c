/* func_L01_00D570 -- 1260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the springs that carry the camera's radius, height, azimuth and
 * elevation to their targets, eases the camera back out to its wished distance
 * after a short wait. While the lag mode is on it keeps a lagging reference
 * within ten degrees of the azimuth and eases the azimuth towards it.
 */

typedef struct Spring {
    float value;                    /* 0x00 */
    float rate;                     /* 0x04 */
    float target;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    int mode;                       /* 0x10 */
} Spring;

typedef struct CameraFlags {
    unsigned char unk_0[2];
    unsigned char unk_2_0 : 2;
    unsigned char lagAllowed : 1;   /* bit 18 */
    unsigned char lagActive : 1;    /* bit 19 */
    unsigned char unk_2_4 : 4;
    unsigned char unk_3[5];
} __attribute__((aligned(8))) CameraFlags;

typedef struct CameraDriver {
    char pad_000[0x40];
    CameraFlags flags;              /* 0x040 */
    char pad_048[0x30];
    Spring radius;                  /* 0x078 */
    Spring height;                  /* 0x08C */
    Spring azimuth;                 /* 0x0A0 */
    Spring elevation;               /* 0x0B4 */
    char pad_0C8[4];
    float distance;                 /* 0x0CC */
    float goalDistance;             /* 0x0D0 */
    float inverseGoalDistance;      /* 0x0D4 */
    float distanceVelocity;         /* 0x0D8 */
    float distanceWait;             /* 0x0DC */
    char pad_0E0[0x6C];
    float lagAzimuth;               /* 0x14C */
    float lagVelocity;              /* 0x150 */
    char pad_154[0x80];
    float speed;                    /* 0x1D4 */
    char pad_1D8[0x0C];
    Spring lens;                    /* 0x1E4 */
    char pad_1F8[8];
    float lensValue;                /* 0x200 */
    char pad_204[0x150];
    float azimuthSum;               /* 0x354 */
    float elevationSum;             /* 0x358 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;
extern float sqrtf(float x);
extern float floorf(float x);
extern void func_L01_00A940(Spring *spring, float speed, float scale, float difference);
extern void func_L01_00A9D0(Spring *spring, float difference);

static __inline__ unsigned char IsLagAllowed(const CameraDriver *driver)
{
    return driver->flags.lagAllowed;
}

static __inline__ unsigned char IsLagActive(const CameraDriver *driver)
{
    return driver->flags.lagActive;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ float NormalizeAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

static __inline__ void UpdateSpring(Spring *spring, float speed, float scale)
{
    func_L01_00A940(spring, speed, scale, spring->target - spring->value);
}

static __inline__ float Difference(const Spring *spring)
{
    return spring->target - spring->value;
}

static __inline__ float Positive(float x)
{
    return (x + __builtin_fabsf(x)) * 0.5f;
}

static __inline__ void Damp(float *value, float *velocity, float target, float step, float decay)
{
    float offset = *value - target;
    float speed = (*velocity + offset * step) * decay;
    float next = speed + offset * decay;

    *value = next + target;
    *velocity = speed - next * step;
}

static __inline__ void DampAngle(float *value, float *velocity, float target, float step, float decay)
{
    float offset = WrapAngle(*value - target);
    float speed = (*velocity + offset * step) * decay;
    float next = speed + offset * decay;

    *velocity = speed - next * step;
    *value = WrapAngle(next + target);
}

void func_L01_00D570(void)
{
    float old;
    float base;
    float lag;

    UpdateSpring(&D_L01_002D5BA0.radius, D_L01_002D5BA0.speed, 1.0f);
    UpdateSpring(&D_L01_002D5BA0.height, D_L01_002D5BA0.speed, 1.0f);

    old = D_L01_002D5BA0.azimuth.value;
    func_L01_00A9D0(&D_L01_002D5BA0.azimuth, WrapAngle(Difference(&D_L01_002D5BA0.azimuth)));
    D_L01_002D5BA0.azimuthSum = WrapAngle(D_L01_002D5BA0.azimuthSum + (D_L01_002D5BA0.azimuth.value - old));

    old = D_L01_002D5BA0.elevation.value;
    func_L01_00A9D0(&D_L01_002D5BA0.elevation, Difference(&D_L01_002D5BA0.elevation));
    D_L01_002D5BA0.elevationSum += D_L01_002D5BA0.elevation.value - old;

    UpdateSpring(&D_L01_002D5BA0.lens, D_L01_002D5BA0.speed, 0.5f);
    D_L01_002D5BA0.lensValue = D_L01_002D5BA0.lens.value;

    base = D_L01_002D5BA0.height.value - 0.3f;
    D_L01_002D5BA0.goalDistance = sqrtf(D_L01_002D5BA0.radius.value * D_L01_002D5BA0.radius.value + base * base);
    D_L01_002D5BA0.inverseGoalDistance = 1.0f / D_L01_002D5BA0.goalDistance;
    if (D_L01_002D5BA0.distance < D_L01_002D5BA0.goalDistance) {
        D_L01_002D5BA0.distanceWait -= 1.0f;
        if (D_L01_002D5BA0.distanceWait <= 0.0f) {
            Damp(&D_L01_002D5BA0.distance, &D_L01_002D5BA0.distanceVelocity, D_L01_002D5BA0.goalDistance,
                 1.5f * (1.0f / 25.0f), 0.951229393f);
            D_L01_002D5BA0.distanceVelocity = Positive(D_L01_002D5BA0.distanceVelocity);
        }
    } else {
        D_L01_002D5BA0.distanceVelocity = 0.0f;
        D_L01_002D5BA0.distanceWait = 0.5f * 25.0f;
    }

    if (IsLagAllowed(&D_L01_002D5BA0)) {
        if (IsLagActive(&D_L01_002D5BA0)) {
            lag = NormalizeAngle(D_L01_002D5BA0.lagAzimuth - D_L01_002D5BA0.azimuth.value);
            if (lag < -0.17453294f)
                D_L01_002D5BA0.lagAzimuth = NormalizeAngle(D_L01_002D5BA0.azimuth.value - 0.17453294f);
            else if (lag > 0.17453294f)
                D_L01_002D5BA0.lagAzimuth = NormalizeAngle(D_L01_002D5BA0.azimuth.value + 0.17453294f);
            DampAngle(&D_L01_002D5BA0.azimuth.value, &D_L01_002D5BA0.lagVelocity, D_L01_002D5BA0.lagAzimuth,
                      8.0f * (1.0f / 25.0f), 0.765928328f);
        } else {
            D_L01_002D5BA0.lagVelocity = 0.0f;
            D_L01_002D5BA0.lagAzimuth = D_L01_002D5BA0.azimuth.value;
        }
    } else {
        D_L01_002D5BA0.lagAzimuth = D_L01_002D5BA0.azimuth.value;
    }
}
