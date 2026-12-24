/* End__14CrossbowAttack -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the final boss fight controller that the suit is deactivating and sets
 * the matching flag of the boss.
 */

struct Moby;

typedef struct RoboRatchetParams {
    char pad_00[0x38];
    struct Moby *controller;    /* 0x38 */
} RoboRatchetParams;

typedef struct RoboRatchetState {
    char pad_00[0xFE];
    unsigned char field_FE;     /* 0xFE */
} RoboRatchetState;

typedef struct Moby {
    char pad_00[0x54];
    RoboRatchetParams *params;  /* 0x54 */
    RoboRatchetState *state;    /* 0x58 */
} Moby;

typedef struct AttackContext {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} AttackContext;

typedef struct CrossbowAttack {
    char pad_00[4];
    AttackContext *context;     /* 0x04 */
} CrossbowAttack;

extern void FinalBossFightController_NotifySuitDeactivating__FP4Moby(Moby *moby);

void End__14CrossbowAttack(CrossbowAttack *self)
{
    Moby *moby = self->context->moby;
    RoboRatchetState *state = moby->state;

    FinalBossFightController_NotifySuitDeactivating__FP4Moby(moby->params->controller);
    state->field_FE = 1;
}
