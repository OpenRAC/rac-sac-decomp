/* GetDesiredState__18NefJumpFromChamber -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the jump as the wanted state until it is finished, then asks for the state
 * in which the boss waits for its suit.
 */

/* One behaviour of the boss; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct JumpMemory {
    char pad_00[5];
    unsigned char finished;                 /* 0x05 */
} JumpMemory;

typedef struct NefariousData {
    char pad_00[0x2C];
    State suitWait;                         /* 0x2C */
} NefariousData;

typedef struct Moby {
    char pad_00[0x58];
    NefariousData *data;                    /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpMemory *memory;                     /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

State *GetDesiredState__18NefJumpFromChamber(State *self)
{
    JumpMemory *memory = self->machine->memory;
    NefariousData *data = self->machine->moby->data;

    if (!memory->finished) {
        return self;
    }
    return &data->suitWait;
}
