/* Begin__22HenchbotCarnival_Death -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives back the attack slot the henchbot held and changes its flags for the
 * death sequence.
 */

typedef struct Slot {
    char pad_00[0x1A];
    unsigned short flags; /* 0x1A */
    char pad_1C[0x4];
} Slot;

typedef struct SlotGroup {
    Slot slots[12];
    char pad_180[0x14];
    unsigned char used; /* 0x194 */
} SlotGroup;

typedef struct Controller {
    char pad_00[0x58];
    SlotGroup *group; /* 0x58 */
} Controller;

typedef struct Navigate {
    char pad_00[0x3C];
    Controller *controller; /* 0x3C */
} Navigate;

typedef struct BotState {
    char pad_00[0x54];
    int slot; /* 0x54 */
} BotState;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate; /* 0x54 */
    BotState *state;    /* 0x58 */
    char pad_5C[0x8];
    int flags;          /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void ReleaseSlot(SlotGroup *group, int index)
{
    Slot *slot = &group->slots[index];

    if (slot->flags & 1) {
        group->used--;
    }
    memset(slot, 0, sizeof(Slot));
}

void Begin__22HenchbotCarnival_Death(State *self)
{
    Moby *moby = self->machine->moby;
    BotState *state = moby->state;
    Navigate *navigate = moby->navigate;

    if (state->slot != 0xFF) {
        ReleaseSlot(navigate->controller->group, state->slot);
        state->slot = 0xFF;
        moby->flags &= ~0x10;
    }
    moby->flags |= 8;
}
