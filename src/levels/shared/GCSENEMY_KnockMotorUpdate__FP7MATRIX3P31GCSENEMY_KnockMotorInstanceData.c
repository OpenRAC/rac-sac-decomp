/* GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the damped spring that brings an enemy's axis back upright after a knock,
 * and builds the enemy's frame around that axis. The axis is kept from tilting
 * more than its third component allows.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

/* One step of a damped spring, as the matrix that takes position and velocity. */
typedef struct SpringStep {
    float positionFromPosition;     /* 0x00 */
    float positionFromVelocity;     /* 0x04 */
    float velocityFromPosition;     /* 0x08 */
    float velocityFromVelocity;     /* 0x0C */
} SpringStep;

typedef struct GCSENEMY_KnockMotorConfig {
    char pad_00[8];
    SpringStep spring;              /* 0x08 */
} GCSENEMY_KnockMotorConfig;

typedef struct GCSENEMY_KnockMotorInstanceData {
    const GCSENEMY_KnockMotorConfig *config;    /* 0x00 */
    VEC3 axis;                      /* 0x04 */
    VEC3 velocity;                  /* 0x10 */
} GCSENEMY_KnockMotorInstanceData;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Builds a frame around a forward axis. */
static __inline__ void MakeLookAt(MATRIX3 *out, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&out->row[0], &out->row[1], forward);
    Copy(&out->row[2], forward);
}

/* The larger of two values, without a branch. */
static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ void Step(const SpringStep *spring, float *newPosition, float *newVelocity,
                            float position, float velocity)
{
    *newPosition = spring->positionFromPosition * position + spring->positionFromVelocity * velocity;
    *newVelocity = spring->velocityFromPosition * position + spring->velocityFromVelocity * velocity;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData(
    MATRIX3 *frame, GCSENEMY_KnockMotorInstanceData *motor)
{
    const SpringStep *spring = &motor->config->spring;
    float x;
    float y;
    float z;
    float scale;

    Step(spring, &x, &motor->velocity.x, motor->axis.x, motor->velocity.x);
    Step(spring, &y, &motor->velocity.y, motor->axis.y, motor->velocity.y);
    Step(spring, &z, &motor->velocity.z, motor->axis.z - 1.0f, motor->velocity.z);
    z = z + 1.0f;
    z = Max(z, 0.5f);
    scale = 1.0f / sqrtf(x * x + y * y + z * z);
    Set(&motor->axis, x * scale, y * scale, z * scale);
    MakeLookAt(frame, &motor->axis);
}
