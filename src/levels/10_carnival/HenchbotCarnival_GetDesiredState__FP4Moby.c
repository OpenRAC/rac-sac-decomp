/* HenchbotCarnival_GetDesiredState__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state the henchbot wants next: idle by default, going to its
 * target when it hunts, and a charge or a bite when it may attack.
 */

typedef struct State {
    int unk_00;
    int unk_04;
    int unk_08;
} State;

typedef struct HenchbotState {
    char pad_00[0x50];
    int behavior;                   /* 0x50 */
    char pad_54[0x18];
    State idle;                     /* 0x6C */
    char pad_78[0xC];
    State goToTarget;               /* 0x84 */
    char pad_90[0x40];
    State chargeAttack;             /* 0xD0 */
    State bite;                     /* 0xDC */
} HenchbotState;

typedef struct Moby {
    char pad_00[0x58];
    HenchbotState *state;           /* 0x58 */
} Moby;

extern int CanActivate__29HenchbotCarnival_ChargeAttack(State *self);
extern int CanActivate__21HenchbotCarnival_Bite(State *self);

static __inline__ State *ChooseAttack(HenchbotState *state)
{
    if (CanActivate__29HenchbotCarnival_ChargeAttack(&state->chargeAttack))
        return &state->chargeAttack;
    if (CanActivate__21HenchbotCarnival_Bite(&state->bite))
        return &state->bite;
    return &state->goToTarget;
}

State *HenchbotCarnival_GetDesiredState__FP4Moby(Moby *self)
{
    HenchbotState *state = self->state;
    State *next = &state->idle;

    switch (state->behavior) {
    case 3:
        next = ChooseAttack(state);
        break;
    case 2:
        next = &state->goToTarget;
        break;
    }
    return next;
}
