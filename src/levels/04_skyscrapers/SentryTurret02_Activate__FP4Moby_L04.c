/* SentryTurret02_Activate__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Wakes an idle sentry turret and switches on the sirens linked to it.
 */

typedef struct StateMachine StateMachine;

typedef struct State {
    struct State *next;             /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
} State;

/* Temporary data of the idle state. */
typedef struct IdleData {
    unsigned char activated;        /* 0x00 */
} IdleData;

struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    IdleData *data;                 /* 0x0C */
    struct Moby *moby;              /* 0x10 */
};

typedef struct SentryTurret02Content {
    char pad_00[0x10];
    StateMachine machine;           /* 0x10 */
    State idle;                     /* 0x24 */
} SentryTurret02Content;

typedef struct TurretParams {
    int trigger;                    /* 0x00 */
    struct Moby *wave;              /* 0x04 */
    struct Moby *sirens[6];         /* 0x08 */
} TurretParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    TurretParams *params;           /* 0x54 */
    SentryTurret02Content *content; /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

extern void Siren_Activate__FP4Moby(Moby *moby);

static __inline__ void ActivateIdle(State *self)
{
    self->machine->data->activated = 1;
}

void SentryTurret02_Activate__FP4Moby(Moby *self)
{
    SentryTurret02Content *content = self->content;
    TurretParams *params = self->params;
    int i;

    if (content->machine.current == &content->idle) {
        ActivateIdle(&content->idle);
        self->flags &= ~0x400;
        self->flags &= ~0x10;
        self->flags &= ~0x20;
    }
    for (i = 0; i < 6; i++) {
        if (params->sirens[i] != 0)
            Siren_Activate__FP4Moby(params->sirens[i]);
    }
    self->mode = 1;
}
