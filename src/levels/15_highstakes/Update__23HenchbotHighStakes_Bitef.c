/* Update__23HenchbotHighStakes_Bitef -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the target id of the bite, then runs the update shared by all melee attacks.
 */

typedef struct Moby Moby;

typedef struct HenchbotState {
    char pad_00[0x54];
    Moby *target;                   /* 0x54 */
} HenchbotState;

struct Moby {
    char pad_00[0x58];
    HenchbotState *state;           /* 0x58 */
};

typedef struct MeleeData {
    char pad_00[8];
    unsigned int targetId;          /* 0x08 */
} MeleeData;

typedef struct StateMachine {
    char pad_00[0xC];
    MeleeData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotHighStakes_Bite {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotHighStakes_Bite;

extern unsigned int GadgetBot_GetTargetId__FP4Moby(Moby *moby);
extern void Update__10BasicMeleef(HenchbotHighStakes_Bite *self, float dt);

void Update__23HenchbotHighStakes_Bitef(HenchbotHighStakes_Bite *self, float dt)
{
    unsigned int targetId = GadgetBot_GetTargetId__FP4Moby(self->machine->moby->state->target);

    self->machine->data->targetId = targetId;
    Update__10BasicMeleef(self, dt);
}
