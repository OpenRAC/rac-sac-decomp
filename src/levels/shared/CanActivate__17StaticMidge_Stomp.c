/* CanActivate__17StaticMidge_Stomp -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the midge may stomp: it keeps going until its phase ends, and
 * otherwise starts at random once the controller allows it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47;
    struct AnimState *anim;     /* 0x48 */
    char pad_4C[0x8];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
} Moby;

typedef struct ChaseSlot {
    char pad_00[0x1A];
    unsigned short flags;       /* 0x1A */
    char pad_1C[0x4];
} ChaseSlot;

typedef struct MidgeParams {
    char pad_00[0x38];
    Moby *controller;           /* 0x38 */
} MidgeParams;

typedef struct MidgeContent {
    char pad_00[0x53];
    unsigned char slot;         /* 0x53 */
    char pad_54[0x39C];
    unsigned char unk_3F0;      /* 0x3F0 */
} MidgeContent;

static __inline__ ChaseSlot *GetChaseSlot(Moby *controller, unsigned int slot)
{
    return &((ChaseSlot *)controller->state)[slot];
}

typedef struct StateMachine {
    int unk_00;
    struct Stomp *current;      /* 0x04 */
    char pad_08[0x8];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct AlertBehavior {
    char pad_00[0x10];
    int level;                  /* 0x10 */
} AlertBehavior;

typedef struct AlertData {
    AlertBehavior *behavior;    /* 0x00 */
} AlertData;

typedef struct ChaseConfig {
    float speed;                /* 0x00 */
} ChaseConfig;

typedef struct Stomp {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x1C];
    AlertData *alert;           /* 0x24 */
    int unk_28;
    float delay;                /* 0x2C */
    int unk_30;                 /* 0x30 */
    ChaseConfig *config;        /* 0x34 */
    unsigned char finished;     /* 0x38 */
    char pad_39[0x3];
    int phase;                  /* 0x3C */
} Stomp;

extern int CanActivate__10BasicChase(Stomp *self);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern int rand(void);

/* A C++ bool result. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool CanChase(Stomp *self)
{
    Bool result;

    result.value = self->alert->behavior->level == 3 && CanActivate__10BasicChase(self);
    return result;
}

static __inline__ unsigned char IsChaseReady(Moby *controller, unsigned int slot)
{
    int flags = GetChaseSlot(controller, slot)->flags;

    return (flags >> 1) & 1;
}

int CanActivate__17StaticMidge_Stomp(Stomp *self)
{
    Moby *moby = self->machine->moby;
    MidgeParams *params = moby->params;
    MidgeContent *content = moby->state;

    if (!CanChase(self).value) {
        return 0;
    }
    if (self->machine->current == self) {
        if (!self->finished) {
            return 1;
        }
        if (self->phase != 0 && self->phase != 2) {
            return 1;
        }
    } else if (IsChaseReady(params->controller, content->slot) && self->delay == 0.0f) {
        self->delay = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 3.0f;
        return rand() * (1.0f / 2147483648.0f) < 0.25f;
    }
    return 0;
}
