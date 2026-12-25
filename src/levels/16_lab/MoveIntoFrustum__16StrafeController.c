/* MoveIntoFrustum__16StrafeController -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends an enemy that has been off screen for a while to a point inside the view.
 * Returns 1 when it has to move, 0 when it can stay. The result of
 * Navigate_SetTargetPos is not used.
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
    VEC4 right;                         /* 0x00 */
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

typedef struct StrafeVtbl StrafeVtbl;

typedef struct StrafeConfig {
    float minDistance;                  /* 0x00 */
    float maxDistance;                  /* 0x04 */
    float screenMinDistance;            /* 0x08 */
    float screenMaxDistance;            /* 0x0C */
    float fireCosine;                   /* 0x10 */
    float fireDistance;                 /* 0x14 */
    VEC3 muzzle;                        /* 0x18 */
    int navigate[3];                    /* 0x24 */
    float turn[3];                      /* 0x30 */
    float stepLength;                   /* 0x3C */
    char pad_40[0x14];
    float arriveDistanceSq;             /* 0x54 */
    int arriveTime;                     /* 0x58 */
    char pad_5C[0x4];
    int minFireDelay;                   /* 0x60 */
    int maxFireDelay;                   /* 0x64 */
    char pad_68[0x4];
    int offScreenTime;                  /* 0x6C */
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

extern int GU_IsOnScreen__FPC4VEC3(const void *pos);
extern void GU_GetFirePos__FP4VEC2PC4VEC3ff(VEC2 *out, const void *pos, float minDistance, float maxDistance);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const struct Navigate *navigate, const VEC4 *pos, int strict, float radius);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *navigate, const void *pos, int now);

int MoveIntoFrustum__16StrafeController(StrafeController *self)
{
    Moby *moby = self->machine->moby;
    VEC2 fire;
    VEC4 pos;

    if (GU_IsOnScreen__FPC4VEC3(&moby->matrix.pos)) {
        self->offScreenTimer = self->config->offScreenTime;
        return 0;
    }
    if (self->offScreenTimer > 0) {
        return 0;
    }
    if (self->arriveTimer != 0) {
        GU_GetFirePos__FP4VEC2PC4VEC3ff(&fire, &moby->matrix.pos, self->config->screenMinDistance, self->config->screenMaxDistance);
    } else {
        GU_GetFirePos__FP4VEC2PC4VEC3ff(&fire, &moby->matrix.pos, self->config->minDistance, self->config->maxDistance);
        pos.x = fire.x;
        pos.z = fire.y;
        pos.y = moby->matrix.pos.y;
        pos.w = 1.0f;
        if (Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(self->navigate, &pos, 0, 0.75f)) {
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 0);
            return 1;
        }
        GU_GetFirePos__FP4VEC2PC4VEC3ff(&fire, &moby->matrix.pos, self->config->screenMinDistance, self->config->screenMaxDistance);
    }
    pos.x = fire.x;
    pos.z = fire.y;
    pos.y = moby->matrix.pos.y;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 1);
    return 1;
}
