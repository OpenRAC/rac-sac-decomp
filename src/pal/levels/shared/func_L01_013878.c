/* func_L01_013878 -- 928 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the camera's springs by one frame: its position follows the target
 * without overshooting, then its heading, pitch and distance do the same, or
 * jump to their targets when the camera is told to snap.
 * The rates of the springs are counted at 1/25 s, their decays still at 1/30 s.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct VectorSpring {
    VEC3 pos;                       /* 0x00 */
    float speed;                    /* 0x0C */
    VEC3 target;                    /* 0x10 */
} VectorSpring;

typedef struct FloatSpring {
    float pos;                      /* 0x00 */
    float speed;                    /* 0x04 */
    float target;                   /* 0x08 */
} FloatSpring;

typedef struct CameraDriver {
    char pad_000[0x40];
    unsigned long long flags;       /* 0x040 */
    char pad_048[0xA0];
    MATRIX3 matrix;                 /* 0x0E8 */
    VectorSpring pos;               /* 0x10C */
    FloatSpring heading;            /* 0x128 */
    FloatSpring pitch;              /* 0x134 */
    FloatSpring distance;           /* 0x140 */
    char pad_14C[0x234];
    QUAT targetRotation;            /* 0x380 */
    VEC3 targetPos;                 /* 0x390 */
    float targetHeading;            /* 0x39C */
    float targetPitch;              /* 0x3A0 */
    float targetDistance;           /* 0x3A4 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;

extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX3 *m, const QUAT *q);
extern float sqrtf(float x);

#define PI 3.14159274f

/* One frame of a critically damped spring at some offset from its rest; decay is exp(-rate)
 * for a rate counted at 1/30 s. */
static __inline__ float StepSpring(float *speed, float offset, float rate, float decay)
{
    float push = (*speed + offset * rate) * decay;
    float left = push + offset * decay;

    *speed = push - left * rate;
    return left;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > PI)
        angle -= 2.0f * PI;
    else if (angle < -PI)
        angle += 2.0f * PI;
    return angle;
}

static __inline__ void UpdateVectorSpring(VEC3 *pos, float *speed, const VEC3 *target, float rate,
                                          float decay)
{
    float x = target->x;
    float y = target->y;
    float z = target->z;
    float dx = pos->x - x;
    float dy = pos->y - y;
    float dz = pos->z - z;
    float length = sqrtf(dx * dx + dy * dy + dz * dz);
    float left = StepSpring(speed, length, rate, decay);

    if (left <= 0.0f) {
        *speed = 0.0f;
        pos->x = x;
        pos->y = y;
        pos->z = z;
    } else {
        float scale = left / length;

        pos->x = x + dx * scale;
        pos->y = y + dy * scale;
        pos->z = z + dz * scale;
    }
}

/* Steps an angle the short way round towards its target. */
static __inline__ float StepAngle(float angle, float *speed, float target, float rate, float decay)
{
    float offset = WrapAngle(angle - target);

    return WrapAngle(StepSpring(speed, offset, rate, decay) + target);
}

static __inline__ void UpdateAngleSpring(FloatSpring *spring, float rate, float decay)
{
    spring->pos = StepAngle(spring->pos, &spring->speed, spring->target, rate, decay);
}

static __inline__ void UpdateSpring(FloatSpring *spring, float rate, float decay)
{
    float target = spring->target;

    spring->pos = StepSpring(&spring->speed, spring->pos - target, rate, decay) + target;
}

static __inline__ void SnapSpring(FloatSpring *spring)
{
    spring->pos = spring->target;
    spring->speed = 0.0f;
}

static __inline__ unsigned char IsSnapping(const CameraDriver *driver)
{
    return (unsigned char)(driver->flags >> 9) & 1;
}

void func_L01_013878(void)
{
    Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&D_L01_002D5BA0.matrix,
                                            &D_L01_002D5BA0.targetRotation);
    D_L01_002D5BA0.pos.target = D_L01_002D5BA0.targetPos;
    D_L01_002D5BA0.heading.target = D_L01_002D5BA0.targetHeading;
    D_L01_002D5BA0.pitch.target = D_L01_002D5BA0.targetPitch;
    D_L01_002D5BA0.distance.target = D_L01_002D5BA0.targetDistance;
    UpdateVectorSpring(&D_L01_002D5BA0.pos.pos, &D_L01_002D5BA0.pos.speed,
                       &D_L01_002D5BA0.pos.target, 50.0f * (1.0f / 25.0f), 0.188875601f);
    if (IsSnapping(&D_L01_002D5BA0)) {
        SnapSpring(&D_L01_002D5BA0.heading);
        SnapSpring(&D_L01_002D5BA0.pitch);
        SnapSpring(&D_L01_002D5BA0.distance);
    } else {
        UpdateAngleSpring(&D_L01_002D5BA0.heading, 35.0f * (1.0f / 25.0f), 0.311403215f);
        UpdateSpring(&D_L01_002D5BA0.pitch, 60.0f * (1.0f / 25.0f), 0.135335281f);
        UpdateSpring(&D_L01_002D5BA0.distance, 30.0f * (1.0f / 25.0f), 0.36787945f);
    }
}
