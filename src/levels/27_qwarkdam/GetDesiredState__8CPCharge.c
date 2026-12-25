/* GetDesiredState__8CPCharge -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the default follow-up state once the charge has reached its last phase
 * and the animation is done, otherwise the charge itself.
 */

struct Moby;

typedef struct ChargeData {
    char pad_00[0xC];
    unsigned char phase;        /* 0x0C */
} ChargeData;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    ChargeData *data;           /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__8CPCharge(State *self)
{
    if (self->machine->data->phase == 2 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
