/* PLAYER_SlerpForwardGainDamp__FP6PLAYER -- 948 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the player's heading toward the wanted one with a damped angular speed and
 * returns the angle that is left.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct PLAYER {
    char pad_000[0xF8];
    VEC4 forward;                   /* 0x0F8 */
    VEC4 targetForward;             /* 0x108 */
    float turnSpeed;                /* 0x118 */
    char pad_11C[0xC];
    float turnAccel;                /* 0x128 */
    float turnDecel;                /* 0x12C */
    float turnMaxSpeed;             /* 0x130 */
    char pad_134[0x18];
    float gain;                     /* 0x14C */
    float field_150;                /* 0x150 */
    float gainSpeed;                /* 0x154 */
    float gainAccel;                /* 0x158 */
    float gainDecel;                /* 0x15C */
    float gainMaxSpeed;             /* 0x160 */
    float forwardGain;              /* 0x164 */
    char pad_168[0x4];
    float turnSide;                 /* 0x16C */
} PLAYER;

extern float sqrtf(float x);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int n);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void GU_AccelDescel_Ang__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void func_L01_17C478(VEC4 *out, const VEC4 *from, const VEC4 *to, float angle);

static __inline__ void Normalize(VEC4 *v)
{
    float inv;

    inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

static __inline__ void NormalizeSafe(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (lengthSq < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(lengthSq);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

float PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *self)
{
    VEC4 nudged;
    float step;
    const VEC4 *from;
    float angle;
    float absAngle;
    float gain;

    Normalize(&self->forward);
    Normalize(&self->targetForward);
    angle = VEC_AngleBetweenVectors__FPC4VEC3T0b((VEC3 *)&self->forward, (VEC3 *)&self->targetForward, 1);
    from = &self->forward;
    absAngle = __builtin_fabsf(angle);
    if (absAngle < 0.017f || self->forwardGain <= 0.0001f) {
        self->gainSpeed = 0.0f;
        self->turnSpeed = 0.0f;
        return angle;
    }

    if (absAngle > 3.12413931f) {
        nudged.x = from->x + 0.001f;
        nudged.y = from->y + 0.001f;
        nudged.z = from->z + 0.001f;
        nudged.w = 0.0f;
        from = &nudged;
    }
    self->turnSide = -(self->forward.x * self->targetForward.z - self->forward.z * self->targetForward.x);

    gain = 1.0f;
    if (self->forwardGain < 1.0f) {
        gain = 0.1f;
        if (absAngle > 1.57079637f)
            gain = 0.3f;
    } else if (absAngle > 0.34906587f) {
        gain = 2.0f;
    }
    GU_AccelDescel__FPffT0fff(&self->gain, gain, &self->gainSpeed, self->gainAccel, self->gainDecel, self->gainMaxSpeed);
    gain = self->gain;

    step = 0.0f;
    GU_AccelDescel_Ang__FPffT0fff(&step, angle, &self->turnSpeed, gain * self->turnAccel, self->turnDecel, self->turnMaxSpeed);
    func_L01_17C478(&self->forward, from, &self->targetForward, step);
    self->forward.y = 0.0f;
    NormalizeSafe(&self->forward);
    return absAngle - __builtin_fabsf(step);
}
