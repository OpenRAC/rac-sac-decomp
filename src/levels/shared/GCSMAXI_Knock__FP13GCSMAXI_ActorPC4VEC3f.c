/* GCSMAXI_Knock__FP13GCSMAXI_ActorPC4VEC3f -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Knocks a heavy enemy ship about: sends its knock motor an impulse of a random
 * direction in the plane of its first two axes, five times the given strength.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct GCSENEMY_KnockMotor {
    char pad_00[4];
} GCSENEMY_KnockMotor;

typedef struct GCSMAXI_Actor {
    char pad_00[0x3C];
    VEC3 right;                     /* 0x3C */
    VEC3 up;                        /* 0x48 */
    char pad_54[0x3E0];
    GCSENEMY_KnockMotor knock;      /* 0x434 */
} GCSMAXI_Actor;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

extern void GCSENEMY_KnockMotorImpulse__FP31GCSENEMY_KnockMotorInstanceDataPC4VEC3(
    GCSENEMY_KnockMotor *motor, const VEC3 *impulse);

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

void GCSMAXI_Knock__FP13GCSMAXI_ActorPC4VEC3f(GCSMAXI_Actor *actor, const VEC3 *direction, float strength)
{
    MATRIX3 frame;
    VEC3 impulse;
    float push;
    float angle;
    float cosine;
    float sine;

    MakeLookAt(&frame, direction);
    push = strength * 5.0f;
    angle = (float)rand() * 2.925836239953128e-09f + -3.1415927410125732f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    impulse.x = actor->right.x * (cosine * push) + actor->up.x * (sine * push);
    impulse.y = actor->right.y * (cosine * push) + actor->up.y * (sine * push);
    impulse.z = actor->right.z * (cosine * push) + actor->up.z * (sine * push);
    GCSENEMY_KnockMotorImpulse__FP31GCSENEMY_KnockMotorInstanceDataPC4VEC3(&actor->knock, &impulse);
}
