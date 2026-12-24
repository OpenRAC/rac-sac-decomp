/* GetDesiredState__15JumpFromChamber -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the state to go to: the next one once the jump is finished, else this one.
 */

typedef struct JumpFromChamber {
    int field_00;
    struct StateMachine *machine;   /* 0x04 */
} JumpFromChamber;

typedef struct JumpData {
    char pad_00[5];
    unsigned char finished;         /* 0x05 */
} JumpData;

typedef struct ActorData {
    char pad_00[0x38];
    JumpFromChamber unk_38;         /* 0x38 */
} ActorData;

typedef struct Moby {
    char pad_00[0x58];
    ActorData *state;               /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x0C];
    JumpData *transient;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

JumpFromChamber *GetDesiredState__15JumpFromChamber(JumpFromChamber *self)
{
    JumpData *data = self->machine->transient;
    ActorData *state = self->machine->moby->state;

    if (data->finished)
        return &state->unk_38;
    return self;
}
