/* HellaCopter_UpdateOrientation__FP4MobyPC4VEC3 -- 204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the helicopter smoothly towards the direction of its path and rebuilds its
 * matrix, keeping the position.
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

typedef VEC4 QUAT;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct HellaCopterState {
    VEC3 pathPos;                   /* 0x00 */
    QUAT rotation;                  /* 0x0C */
    float speed;                    /* 0x1C */
    float acceleration;             /* 0x20 */
    float turnSpeed;                /* 0x24 */
} HellaCopterState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    HellaCopterState *state;        /* 0x58 */
} Moby;

extern void HellaCopter_GetTargetPathQuaternion__FP4MobyP4QUATPC4VEC3(Moby *moby, QUAT *rotation,
    const VEC3 *target);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed,
    const QUAT *target, float strength, float damping);
extern void Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(MATRIX4 *matrix, const QUAT *rotation);

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void HellaCopter_UpdateOrientation__FP4MobyPC4VEC3(Moby *self, const VEC3 *target)
{
    HellaCopterState *state = self->state;
    QUAT wanted;
    VEC3 pos;

    SetIdentity(&wanted);
    HellaCopter_GetTargetPathQuaternion__FP4MobyP4QUATPC4VEC3(self, &wanted, target);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&state->rotation, &state->turnSpeed, &wanted,
                                             6.0f * (1.0f / 50.0f), 0.90483743f);
    CopyVector(&pos, &self->pos);
    Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT((MATRIX4 *)self, &state->rotation);
    CopyVector(&self->pos, &pos);
}
