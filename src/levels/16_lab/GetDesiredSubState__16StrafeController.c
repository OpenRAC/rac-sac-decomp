/* GetDesiredSubState__16StrafeController -- 768 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the next state of an enemy that strafes round its target: fire when it faces the target
 * and has a clear shot, move back into the ring round the target when it is too near or too far,
 * wait while it may not fire yet, and otherwise move in front of the camera. When the camera looks
 * straight up or down the last position starts from values that were never set, as in the retail
 * code.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                          /* 0x00 */
    VEC4 up;                            /* 0x10 */
    VEC4 forward;                       /* 0x20 */
    VEC4 pos;                           /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                         /* 0x10 */
} StateMachine;

struct StrafeController;

typedef struct StrafeVtbl {
    char pad_00[0x80];
    short isShotClearOffset;            /* 0x80 */
    short pad_82;
    int (*isShotClear)(struct StrafeController *self); /* 0x84 */
} StrafeVtbl;

typedef struct StrafeConfig {
    float minDistance;                  /* 0x00 */
    float maxDistance;                  /* 0x04 */
    float screenMinDistance;            /* 0x08 */
    float screenMaxDistance;            /* 0x0C */
    float fireCosine;                   /* 0x10 */
    float fireDistance;                 /* 0x14 */
} StrafeConfig;

typedef struct StrafeController {
    int field_00;                       /* 0x00 */
    StateMachine *machine;              /* 0x04 */
    const StrafeVtbl *vtbl;             /* 0x08 */
    struct State *moveState;            /* 0x0C */
    struct State *waitState;            /* 0x10 */
    struct State *fireState;            /* 0x14 */
    struct Navigate *navigate;          /* 0x18 */
    VEC2 velocity;                      /* 0x1C */
    float turnSpeed;                    /* 0x24 */
    float turnAccel;                    /* 0x28 */
    int offScreenTimer;                 /* 0x2C */
    int fireTimer;                      /* 0x30 */
    int arriveTimer;                    /* 0x34 */
    int holdFire;                       /* 0x38 */
    const StrafeConfig *config;         /* 0x3C */
} StrafeController;

extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int target, const VEC3 *from, VEC2 *direction);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern float CAMDRIVER_GetDistance__Fv(void);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *navigate, const VEC3 *pos, int now);
extern int MoveIntoFrustum__16StrafeController(StrafeController *self);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int IsShotClear(StrafeController *self)
{
    return self->vtbl->isShotClear((StrafeController *)((char *)self + self->vtbl->isShotClearOffset));
}

/* Gives the ground part of a direction the wanted length; the result stays as it is when that part
 * is almost zero. scale holds the squared length first and the factor afterwards.
 */
static __inline__ void SetLengthXZ(VEC3 *out, const VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.5367431640625e-7f)) {
        scale = length / Sqrt(scale);
        out->x = scale * v->x;
        out->z = scale * v->z;
    }
}

/* A point at a signed distance from another one along a ground direction. */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC2 *direction, float distance)
{
    out->x = from->x + direction->x * distance;
    out->z = from->z + direction->y * distance;
}

struct State *GetDesiredSubState__16StrafeController(StrafeController *self)
{
    Moby *moby;
    VEC2 direction;
    VEC3 pos;
    float distance;
    float facing;
    int canFire;

    if (MoveIntoFrustum__16StrafeController(self)) {
        return self->moveState;
    }
    moby = self->machine->moby;
    distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, (VEC3 *)&moby->matrix.pos, &direction);
    facing = direction.x * moby->matrix.forward.x + direction.y * moby->matrix.forward.z;
    canFire = facing >= self->config->fireCosine && self->fireTimer == 0;
    if (canFire && (distance < self->config->fireDistance || self->arriveTimer != 0 || self->holdFire == 0)) {
        if (IsShotClear(self)) {
            return self->fireState;
        }
        return self->waitState;
    }
    if (distance < self->config->minDistance) {
        VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);
        float back = -self->config->minDistance - 0.1f;

        PointAlong(&pos, target, &direction, back);
        pos.y = moby->matrix.pos.y;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 1);
        return self->moveState;
    }
    if (distance <= self->config->maxDistance && canFire) {
        return self->fireState;
    }
    if (distance > self->config->maxDistance) {
        VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);
        float back = -self->config->maxDistance + 0.1f;

        PointAlong(&pos, target, &direction, back);
        pos.y = moby->matrix.pos.y;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 1);
        return self->moveState;
    }
    if (self->fireTimer > 0) {
        return self->waitState;
    } else {
        MATRIX4 *camera = CAMDRIVER_GetWorldMatrix__Fv();
        float ahead = CAMDRIVER_GetDistance__Fv() + (self->config->minDistance + self->config->maxDistance) * 0.5f;

        SetLengthXZ(&pos, (VEC3 *)&camera->forward, ahead);
        pos.x += camera->pos.x;
        pos.z += camera->pos.z;
        pos.y = moby->matrix.pos.y;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 1);
        return self->moveState;
    }
}
