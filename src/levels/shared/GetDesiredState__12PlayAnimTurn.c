/* GetDesiredState__12PlayAnimTurn -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the state until the animation or its time is over, then asks for the
 * default state; an untimed state that is chosen again is ended and restarted.
 */

typedef struct Moby Moby;

typedef struct PlayAnimTurnConfig {
    int unk_00;                             /* 0x00 */
    int anim;                               /* 0x04 */
    int turnAnim;                           /* 0x08 */
    float duration;                         /* 0x0C */
    int unk_10;                             /* 0x10 */
    unsigned char randomStart;              /* 0x14 */
    unsigned char timed;                    /* 0x15 */
    unsigned char turnFirst;                /* 0x16 */
} PlayAnimTurnConfig;

typedef struct PlayAnimTurnData {
    float x, z;                             /* 0x00 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    float time;                             /* 0x10 */
    unsigned char finished;                 /* 0x14 */
    unsigned char unk_15;                   /* 0x15 */
    unsigned char unk_16;                   /* 0x16 */
} PlayAnimTurnData;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct StateMachine {
    char pad_00[0x0C];
    PlayAnimTurnData *data;                 /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const VMethod *vtbl;                    /* 0x08 */
    const PlayAnimTurnConfig *config;       /* 0x0C */
} State;

extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__12PlayAnimTurn(State *self)
{
    const PlayAnimTurnConfig *config = self->config;
    PlayAnimTurnData *data = self->machine->data;

    if ((config->timed && data->time >= config->duration) || data->finished) {
        State *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next == self && !self->config->timed) {
            self->vtbl[9].func((char *)self + self->vtbl[9].delta);
            self->vtbl[4].func((char *)self + self->vtbl[4].delta);
        }
        return next;
    }
    return self;
}
