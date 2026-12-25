/* GetDesiredState__17Amoeboid_SpewBaby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the state until the shot is finished or the moby named in the
 * parameters has a mode other than 0, then takes the state the machine chooses.
 * The state is restarted when it is chosen again.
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

typedef struct StateStatus {
    char pad_00[0xC];
    unsigned char finished;         /* 0x0C */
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
} State;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__17Amoeboid_SpewBaby(State *self)
{
    StateStatus *status = self->machine->status;
    AmoeboidParams *params = self->machine->moby->params;

    if (status->finished || (params->unk_54 != 0 && params->unk_54->mode != 0)) {
        State *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next == self) {
            self->vtbl->end((char *)self + self->vtbl->endDelta);
            self->vtbl->begin((char *)self + self->vtbl->beginDelta);
        }
        return next;
    }
    return self;
}
