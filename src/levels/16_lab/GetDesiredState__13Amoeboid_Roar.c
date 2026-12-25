/* GetDesiredState__13Amoeboid_Roar -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the roar until its time is up, its animation has ended or the moby
 * named in the parameters has a mode other than 0, then takes the state the
 * machine chooses.
 * A roar without a time limit is restarted when it is chosen again.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct AmoeboidParams *params;  /* 0x54 */
} Moby;

typedef struct AmoeboidParams {
    char pad_00[0x54];
    Moby *unk_54;                   /* 0x54 */
} AmoeboidParams;

typedef struct AnimConfig {
    char pad_00[0xC];
    float duration;                 /* 0x0C */
    char pad_10[5];
    unsigned char timed;            /* 0x15 */
} AnimConfig;

typedef struct StateStatus {
    char pad_00[0x10];
    float time;                     /* 0x10 */
    unsigned char finished;         /* 0x14 */
} StateStatus;

typedef struct StateMachine {
    char pad_00[0xC];
    StateStatus *status;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct StateVtbl {
    char pad_00[0x20];
    short beginDelta;               /* 0x20 */
    short beginIndex;               /* 0x22 */
    void (*begin)(void *self);      /* 0x24 */
    char pad_28[0x20];
    short endDelta;                 /* 0x48 */
    short endIndex;                 /* 0x4A */
    void (*end)(void *self);        /* 0x4C */
} StateVtbl;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    StateVtbl *vtbl;                /* 0x08 */
    const AnimConfig *config;       /* 0x0C */
} State;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__13Amoeboid_Roar(State *self)
{
    const AnimConfig *config = self->config;
    StateStatus *status = self->machine->status;
    AmoeboidParams *params = self->machine->moby->params;

    if ((config->timed && config->duration <= status->time) || status->finished
        || (params->unk_54 != 0 && params->unk_54->mode != 0)) {
        State *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next == self && !self->config->timed) {
            self->vtbl->end((char *)self + self->vtbl->endDelta);
            self->vtbl->begin((char *)self + self->vtbl->beginDelta);
        }
        return next;
    }
    return self;
}
