/* GetDesiredState__18NightWatchmanMelee -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the swing, backs away when the target is too close; otherwise takes the
 * state the machine picks, restarting this one when it is picked again.
 */

struct NightWatchmanMelee;

typedef struct MeleeParams {
    char pad_00[0x0C];
    float delay;                            /* 0x0C */
} MeleeParams;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby;                      /* 0x10 */
} StateMachine;

typedef struct StateMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*call)(void *self);               /* 0x04 */
} StateMethod;

typedef struct StateVtbl {
    StateMethod unk_00[4];
    StateMethod begin;                      /* 0x20 */
    StateMethod unk_28[4];
    StateMethod end;                        /* 0x48 */
} StateVtbl;

typedef struct NightWatchmanMelee {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    const StateVtbl *vtbl;                  /* 0x08 */
    float timer;                            /* 0x0C */
    MeleeParams *params;                    /* 0x10 */
    void *backAway;                         /* 0x14 */
} NightWatchmanMelee;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern int TooClose__8BackAway(void *self);
extern void *GetDesiredStateDefault__12StateMachine(StateMachine *self);

void *GetDesiredState__18NightWatchmanMelee(NightWatchmanMelee *self)
{
    void *next;

    if (!MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1))
        return self;
    self->timer = self->params->delay;
    if (TooClose__8BackAway(self->backAway))
        return self->backAway;
    next = GetDesiredStateDefault__12StateMachine(self->machine);
    if (next == self) {
        self->vtbl->end.call((char *)self + self->vtbl->end.delta);
        self->vtbl->begin.call((char *)self + self->vtbl->begin.delta);
        return self;
    }
    return next;
}
