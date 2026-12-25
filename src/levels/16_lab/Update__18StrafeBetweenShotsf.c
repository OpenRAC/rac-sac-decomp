/* Update__18StrafeBetweenShotsf -- 780 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Circles the target between two shots: keeps facing it, walks along the ring between
 * the near and far distance in steps, and asks for the next state on arrival.
 * The perpendicular direction is cleared before it is written, and the cosine is
 * limited to 1 twice. The result of setting the target position is not used.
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

typedef struct StrafeMemory {
    unsigned char goLeft;               /* 0x00 */
} StrafeMemory;

typedef struct StateMachine {
    char pad_00[0xC];
    StrafeMemory *memory;               /* 0x0C */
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

typedef struct StrafeBetweenShots {
    int field_00;                       /* 0x00 */
    StateMachine *machine;              /* 0x04 */
    int field_08;                       /* 0x08 */
    StrafeController *controller;       /* 0x0C */
} StrafeBetweenShots;

extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(void *matrix, float *speed, float *accel, unsigned int target, const void *spring);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(struct Navigate *navigate, VEC4 *pos, VEC2 *velocity, const void *params, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int target, const void *from, VEC2 *direction);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int target);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *navigate, const VEC3 *pos, int now);
extern struct State *GetDesiredSubState__16StrafeController(StrafeController *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float SinFromCos(const float *cosine)
{
    float firstLimit = 1.0f;
    const float *first = Min(cosine, &firstLimit);
    float secondLimit = 1.0f;
    const float *second = Min(cosine, &secondLimit);

    return sqrtf(1.0f - *first * *second);
}

static __inline__ void Perpendicular(VEC2 *out, const VEC2 *v)
{
    VEC2 result;

    memset(&result, 0, sizeof(result));
    result.x = -v->y;
    result.y = v->x;
    *out = result;
}

void Update__18StrafeBetweenShotsf(StrafeBetweenShots *self, float deltaTime)
{
    const StrafeConfig *config = self->controller->config;
    Moby *moby = self->machine->moby;
    struct Navigate *navigate = self->controller->navigate;
    VEC2 direction;
    VEC3 pos;
    float distance;
    float radius;
    float step;
    int moving;

    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(moby, &self->controller->turnSpeed, &self->controller->turnAccel, 0, config->turn);
    radius = config->maxDistance + (config->maxDistance - config->minDistance) * 0.5f;
    distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, &moby->matrix.pos, &direction);
    step = (float)self->controller->fireTimer * config->stepLength;
    pos.x = ((VEC2 *)navigate)->x;
    pos.z = ((VEC2 *)navigate)->y;
    pos.y = moby->matrix.pos.y;
    if (fabsf(distance - radius) >= step) {
        VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);

        pos.x = target->x + direction.x * -radius;
        pos.z = target->z + direction.y * -radius;
    } else {
        float cosine = (distance * distance + radius * radius - step * step) / (2.0f * distance * radius);
        float along = cosine * radius;
        VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);
        StrafeMemory *memory;
        float side;
        VEC2 across;
        VEC2 turned;
        MATRIX4 *camera;
        int onRight;

        pos.x = target->x + direction.x * -along;
        pos.z = target->z + direction.y * -along;
        memory = self->machine->memory;
        side = SinFromCos(&cosine) * radius;
        Perpendicular(&turned, &direction);
        across = turned;
        camera = CAMDRIVER_GetWorldMatrix__Fv();
        onRight = across.x * camera->right.x + across.y * camera->right.z > 0.0f;
        if ((onRight && !memory->goLeft) || (!onRight && memory->goLeft)) {
            side = -side;
        }
        pos.x += across.x * side;
        pos.z += across.y * side;
    }
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &pos, 1);
    moving = Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(navigate, &moby->matrix.pos, &self->controller->velocity, self->controller->config->navigate, 0);
    MOBY_Moved__FP4Moby(moby);
    if (!moving) {
        self->controller->fireTimer = 0;
        SetActiveState__12StateMachineP5State(self->machine, GetDesiredSubState__16StrafeController(self->controller));
    }
}
