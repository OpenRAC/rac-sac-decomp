/* End__15TakeDownAttempt -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the take-down attempt: clears the phase of the moby and the flag of the
 * suit part that was marked at the start.
 */

typedef struct SuitPart {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} SuitPart;                         /* 0x20 */

typedef struct Suit {
    char pad_00[0x58];
    SuitPart *parts;                /* 0x58 */
} Suit;

typedef struct KlunkParams {
    char pad_00[0x34];
    Suit *suit;                     /* 0x34 */
} KlunkParams;

typedef struct KlunkState {
    char pad_00[0x84];
    int part;                       /* 0x84 */
} KlunkState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    KlunkParams *params;            /* 0x54 */
    KlunkState *state;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

static __inline__ SuitPart *PartAt(Suit *suit, int index)
{
    return &suit->parts[index];
}

void End__15TakeDownAttempt(State *self)
{
    Moby *moby = self->machine->moby;
    KlunkParams *params;
    KlunkState *state;

    moby->phase = 0;
    params = moby->params;
    state = moby->state;
    if (params->suit) {
        SuitPart *part = PartAt(params->suit, state->part);

        part->flags &= ~0x10;
    }
}
