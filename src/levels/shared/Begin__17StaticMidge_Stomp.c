/* Begin__17StaticMidge_Stomp -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the stomp: spawns the static trail, begins the chase at double speed
 * and stops the chase slot still held at the controller.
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

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} AnimState;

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

extern void StaticTrail_Spawn__FP4Moby(Moby *moby);
extern void Begin__10BasicChase(Stomp *self);
extern void EnemyController_StopChase__FP4MobyUi(Moby *controller, unsigned int slot);

void Begin__17StaticMidge_Stomp(Stomp *self)
{
    Moby *moby = self->machine->moby;
    MidgeContent *content = moby->state;
    MidgeParams *params = moby->params;
    Moby *controller;

    self->finished = 0;
    self->phase = 1;
    moby->mode = 1;
    StaticTrail_Spawn__FP4Moby(moby);
    Begin__10BasicChase(self);
    moby->anim->speed = self->config->speed * 2.0f;
    content->unk_3F0 = 1;
    controller = params->controller;
    if (GetChaseSlot(controller, content->slot)->flags & 1) {
        EnemyController_StopChase__FP4MobyUi(controller, content->slot);
    }
    self->unk_30 = 0;
}
