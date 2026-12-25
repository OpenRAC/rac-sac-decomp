/* Update__19StrafeTowardsTargetf -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks to the navigation target while facing the player, and starts the arrival
 * timer when a blocked enemy hardly moved in this frame.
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

typedef struct StrafeTowardsTarget {
    int field_00;                       /* 0x00 */
    StateMachine *machine;              /* 0x04 */
    int field_08;                       /* 0x08 */
    StrafeController *controller;       /* 0x0C */
} StrafeTowardsTarget;

extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(void *matrix, float *speed, float *accel, unsigned int target, const void *spring);
extern int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(struct Navigate *navigate, VEC4 *pos, VEC2 *velocity, const void *params, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Flatten(VEC2 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static __inline__ float DistanceSq2D(const VEC2 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->z;

    return dx * dx + dy * dy;
}

typedef struct Flag {
    unsigned char value;
} Flag;

static __inline__ Flag IsWithin(const VEC2 *a, const VEC4 *b, float distanceSq)
{
    Flag result;

    result.value = DistanceSq2D(a, b) <= distanceSq;
    return result;
}

void Update__19StrafeTowardsTargetf(StrafeTowardsTarget *self, float deltaTime)
{
    Moby *moby = self->machine->moby;
    struct Navigate *navigate;
    const StrafeConfig *config;
    VEC2 previous;

    Flatten(&previous, &moby->matrix.pos);
    config = self->controller->config;
    navigate = self->controller->navigate;
    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(moby, &self->controller->turnSpeed, &self->controller->turnAccel, 0, config->turn);
    if (Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(navigate, &moby->matrix.pos, &self->controller->velocity, self->controller->config->navigate, 0) == 2) {
        if (IsWithin(&previous, &moby->matrix.pos, config->arriveDistanceSq).value) {
            if (self->controller->arriveTimer == 0) {
                self->controller->arriveTimer = config->arriveTime;
            }
        }
    }
    MOBY_Moved__FP4Moby(moby);
    if (self->controller->arriveTimer > 0) {
        self->controller->arriveTimer--;
    }
}
