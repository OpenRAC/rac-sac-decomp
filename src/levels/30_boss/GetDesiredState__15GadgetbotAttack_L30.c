/* GetDesiredState__15GadgetbotAttack -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the attack for the state at 0x38 when Klunk's flag at 0xFC
 * is clear or either of two flags of the gadgetbot is set, and otherwise stays.
 */

typedef struct State {
    char data[0x20];
} State;

typedef struct KlunkState {
    char pad_00[0x38];
    State next;                 /* 0x38 */
    char pad_58[0xA4];
    unsigned char unk_FC;       /* 0xFC */
} KlunkState;

typedef struct Moby {
    char pad_00[0x58];
    KlunkState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    Moby **gadgetbot;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GadgetbotAttack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} GadgetbotAttack;

State *GetDesiredState__15GadgetbotAttack(GadgetbotAttack *self)
{
    Moby **gadgetbot = self->machine->gadgetbot;
    KlunkState *state = self->machine->moby->state;

    if (!state->unk_FC) {
        return &state->next;
    }
    if ((*gadgetbot)->flags & 6) {
        return &state->next;
    }
    return (State *)self;
}
