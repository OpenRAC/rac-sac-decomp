/* GetDesiredState__19RoboJumpFromChamber -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the jump until it is marked as done, then asks for
 * the following state held in the content block.
 */

typedef struct State State;

typedef struct {
    char pad_00[5];
    unsigned char done;         /* 0x05 */
} JumpStatus;

typedef struct {
    char pad_00[0x58];
    char *content;              /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0xC];
    JumpStatus *status;         /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
};

State *GetDesiredState__19RoboJumpFromChamber(State *self)
{
    StateMachine *machine = self->machine;
    char *content = machine->moby->content;

    if (machine->status->done) {
        return (State *)(content + 0x38);
    }
    return self;
}
