/* GetDesiredState__14WindFireAttack -- 96 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Goes to one state when the boss's suit is off; otherwise stays in this attack
 * until its time is over, then announces that the suit is shutting down and goes
 * to the other state.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct State {
    char pad_00[0x18];
} State;

typedef struct BossParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
} BossParams;

typedef struct BossState {
    char pad_00[0x20];
    State state_20;                  /* 0x20 */
    State state_38;                     /* 0x38 */
    char pad_50[0x84];
    unsigned char suitActive;       /* 0xD4 */
    int field_D8;                   /* 0xD8 */
} BossState;

struct Moby {
    char pad_00[0x54];
    BossParams *params;             /* 0x54 */
    BossState *state;               /* 0x58 */
};

typedef struct FlameSlot {
    Moby *wall;                     /* 0x00 */
    float time;                     /* 0x04 */
} FlameSlot;

typedef struct WindFireData {
    int frame;                      /* 0x000 */
    int time;                       /* 0x004 */
    const VEC3 *center;             /* 0x008 */
    unsigned char firing;           /* 0x00C */
    FlameSlot slots[10];            /* 0x010 */
    int field_60;                   /* 0x060 */
    int nextSlot;                   /* 0x064 */
    VEC2 turn;                      /* 0x068 */
    char vortex[0x2F4];             /* 0x070 */
    int field_364;                  /* 0x364 */
} WindFireData;

typedef struct StateContext {
    char pad_00[0xC];
    WindFireData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct WindFireAttack {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} WindFireAttack;

extern void FinalBossFightController_NotifySuitDeactivating__FP4Moby(Moby *controller);

State *GetDesiredState__14WindFireAttack(WindFireAttack *self)
{
    Moby *moby = self->context->moby;
    WindFireData *data = self->context->data;
    BossState *state = moby->state;
    BossParams *params = moby->params;

    if (!state->suitActive) {
        return &state->state_38;
    }
    if (data->time > 375) {
        FinalBossFightController_NotifySuitDeactivating__FP4Moby(params->controller);
        state->field_D8 = 0;
        return &state->state_20;
    }
    return (State *)self;
}
