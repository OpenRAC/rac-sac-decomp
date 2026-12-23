/* JackOfAllTrades_GetNextAttackState__FP4Moby -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the next attack of the boss at random. The weights depend on the phase
 * of the fight; a repeated attack is made less likely or ruled out.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct HenchbotSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} HenchbotSlot;

typedef struct ControllerParams {
    char pad_00[8];
    Moby *henchbots;                /* 0x08 */
} ControllerParams;

typedef struct JackParams {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
    float weight_38[2];             /* 0x38 */
    float bombWeight[2];            /* 0x40 */
    float weight_48[2];             /* 0x48 */
    float weight_50[2];             /* 0x50 */
    float henchbotWeight[2];        /* 0x58 */
} JackParams;

typedef struct SubState {
    char pad_00[0xC];
} SubState;

typedef struct JackState {
    char pad_00[0x24];
    SubState *current;              /* 0x24 */
    char pad_28[0x30];
    unsigned char canLaunch;        /* 0x58 */
    char pad_59[0x2F];
    SubState state_88;              /* 0x88 */
    SubState state_94;              /* 0x94 */
    char pad_A0[0x18];
    SubState bombState;             /* 0xB8 */
    SubState henchbotState;         /* 0xC4 */
    SubState state_D0;              /* 0xD0 */
} JackState;

extern int rand(void);
extern int JackBomb_AllDead__Fv(void);

static __inline__ unsigned int CountHenchbots(const JackParams *params)
{
    HenchbotSlot *slots =
        ((ControllerParams *)params->controller->params)->henchbots->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0)
            count++;
    }
    return count;
}

SubState *JackOfAllTrades_GetNextAttackState__FP4Moby(Moby *self)
{
    JackState *state = self->state;
    JackParams *params = self->params;
    int phase;
    float a;
    float b;
    float c;
    float d;
    float e;
    float pick;

    if (state->current == &state->bombState)
        return &state->state_88;

    phase = params->controller->mode != 1;

    a = params->weight_38[phase];
    if (state->current == &state->state_94)
        a *= 0.5f;

    b = JackBomb_AllDead__Fv() ? params->bombWeight[phase] : 0.0f;

    c = params->weight_48[phase];
    if (state->current == &state->state_88)
        c *= 0.5f;

    d = state->current != &state->state_D0 ? params->weight_50[phase] : 0.0f;

    e = 0.0f;
    pick = a + b;
    if (state->current != &state->henchbotState && state->canLaunch) {
        const JackParams *config = self->params;

        if (CountHenchbots(config) < 8)
            e = config->henchbotWeight[phase];
    }

    pick += c;
    pick += d;
    pick += e;
    pick *= rand() * (1.0f / 2147483648.0f);

    pick -= a;
    if (pick <= 0.0f)
        return &state->state_94;
    pick -= b;
    if (pick <= 0.0f)
        return &state->bombState;
    pick -= c;
    if (pick <= 0.0f)
        return &state->state_88;
    pick -= d;
    if (pick <= 0.0f)
        return &state->state_D0;
    return &state->henchbotState;
}
