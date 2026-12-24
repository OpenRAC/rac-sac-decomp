/* GetDesiredState__10LaserSweep -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Repeats the laser sweep once when its animation ends, then marks the attack as
 * finished and lets the state machine choose. While the active flag of the enemy's
 * data is clear, the state stored in that data at 0x2C is chosen instead.
 */

typedef struct State {
    int field_00;
} State;

typedef struct EnemyData {
    char pad_00[0x2C];
    State wait;                             /* 0x2C */
    char pad_30[0x50];
    unsigned char active;                   /* 0x80 */
    char pad_81[7];
    unsigned char finished;                 /* 0x88 */
    char pad_89;
    signed char sweeps;                     /* 0x8A */
} EnemyData;

typedef struct Moby {
    char pad_00[0x58];
    EnemyData *data;                        /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct StateMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*func)(void *self);               /* 0x04 */
} StateMethod;

typedef struct StateVTable {
    char pad_00[0x20];
    StateMethod begin;                      /* 0x20 */
} StateVTable;

typedef struct LaserSweep {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    const StateVTable *vtable;              /* 0x08 */
} LaserSweep;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__10LaserSweep(LaserSweep *self)
{
    Moby *moby = self->machine->moby;
    EnemyData *data = moby->data;

    if (!data->active) {
        return &data->wait;
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        data->sweeps++;
        if (data->sweeps >= 2) {
            data->finished = 1;
            return GetDesiredStateDefault__12StateMachine(self->machine);
        }
        self->vtable->begin.func((char *)self + self->vtable->begin.delta);
    }
    return (State *)self;
}
