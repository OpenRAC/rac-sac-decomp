/* GetDesiredState__18BasicActivatedIdle -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks for the next state once the enemy is activated and, if it has to, has
 * played its animation to the end; until then for the running one.
 */

typedef struct Moby Moby;

typedef struct IdleData {
    unsigned char activated; /* 0x00 */
} IdleData;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x04];
    State *active;         /* 0x04 */
    char pad_08[0x04];
    IdleData *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BasicActivatedIdleConfig {
    unsigned int anim;      /* 0x00 */
    unsigned char waitAnim; /* 0x04 */
} BasicActivatedIdleConfig;

typedef struct BasicActivatedIdle {
    char pad_00[0x04];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x04];
    const BasicActivatedIdleConfig *config; /* 0x0C */
    State *nextState;                       /* 0x10 */
} BasicActivatedIdle;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

State *GetDesiredState__18BasicActivatedIdle(BasicActivatedIdle *self)
{
    Moby *moby = self->machine->moby;
    IdleData *data = self->machine->data;

    if (data->activated) {
        if (!self->config->waitAnim || MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            return self->nextState;
        }
    }
    return self->machine->active;
}
