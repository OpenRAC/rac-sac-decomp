/* GCSMINI_IdleStateUpdate__FPv -- 352 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame idle update of a small enemy on the mission screen: counts down its
 * shot timer, turns it smoothly towards its target and leaves the idle state when
 * field_248 turns negative or when the idle time runs out.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSMINI_AppearStateUpdate__FPv.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct GCSMINI_Actor {
    int f00;                                /* 0x00 */
    int state;                              /* 0x04 */
    float shotTimer;                        /* 0x08 */
    float idleTimer;                        /* 0x0C */
    char pad_10[0x6C];
    MATRIX3 matrix;                         /* 0x7C */
    char pad_A0[0x198];
    VEC3 aim;                               /* 0x238 */
    char pad_244[0x4];
    float field_248;                        /* 0x248 */
    char pad_24C[0x4];
    float aimSpeed;                         /* 0x250 */
} GCSMINI_Actor;

typedef struct StateInfo {
    int f00;                                /* 0x00 */
    int f04;                                /* 0x04 */
    void (*enter)(GCSMINI_Actor *self);     /* 0x08 */
    void (*leave)(GCSMINI_Actor *self);     /* 0x0C */
    int rest[3];                            /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;
} StateTable;

extern StateTable D_L24_0025C0E0;
extern VEC3 D_L24_003A2EC8;
extern MATRIX3 D_L24_003A30A8;
extern void GCSMINI_AimAtTarget__FP13GCSMINI_ActorPC4VEC3(GCSMINI_Actor *self, const VEC3 *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *current, float *speed,
    const VEC3 *target, float a, float b);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward,
    const VEC3 *upHint, const VEC3 *leftHint);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Builds the matrix that looks along a direction. */
static __inline__ void LookAlong(MATRIX3 *m, const VEC3 *forward, const VEC3 *up, const VEC3 *left)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->row[0], &m->row[1], forward, up, left);
    VEC_Copy(&m->row[2], forward);
}

static __inline__ void ChangeState(GCSMINI_Actor *self, int state)
{
    const StateInfo *info = &D_L24_0025C0E0.states[self->state];

    if (info->leave != 0) {
        info->leave(self);
    }
    self->state = state;
    info = &D_L24_0025C0E0.states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

void GCSMINI_IdleStateUpdate__FPv(GCSMINI_Actor *self)
{
    const MATRIX3 *camera = &D_L24_003A30A8;
    float time;

    self->shotTimer -= 1.0f;
    GCSMINI_AimAtTarget__FP13GCSMINI_ActorPC4VEC3(self, &D_L24_003A2EC8);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&self->matrix.row[2], &self->aimSpeed, &self->aim,
        5.0f * (1.0f / 25.0f), 0.8464817f);
    LookAlong(&self->matrix, &self->matrix.row[2], &camera->row[1], &self->matrix.row[0]);
    if (self->field_248 < 0.0f) {
        ChangeState(self, 2);
        return;
    }
    time = self->idleTimer - 1.0f;
    if (time <= 0.0f) {
        ChangeState(self, 4);
        return;
    }
    self->idleTimer = time;
}
