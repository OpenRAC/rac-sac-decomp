/* AmoeboidSmall_AddController__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a small amoeboid with its enemy controller, destroying it when no
 * slot is free, and sets up its move to the attack position.
 */

typedef struct Moby {
    char pad_00[0x54];
    struct Navigate *navigate;              /* 0x54 */
    struct AmoeboidState *state;            /* 0x58 */
} Moby;

typedef struct Navigate {
    char pad_00[0x40];
    Moby *controller;                       /* 0x40 */
} Navigate;

typedef struct ControlledMoveToAttackPos {
    char pad_00[0x10];
} ControlledMoveToAttackPos;

typedef struct AmoeboidState {
    char pad_00[0x3C];
    unsigned int slot;                      /* 0x3C */
    char pad_40[0xA0];
    ControlledMoveToAttackPos moveToAttack; /* 0xE0 */
} AmoeboidState;

extern char D_L16_003B7528[];
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void Init__25ControlledMoveToAttackPosPC31ControlledMoveToAttackPosConfigP8NavigateP4MobyPUi(ControlledMoveToAttackPos *self, const void *config, Navigate *navigate, Moby *controller, unsigned int *slot);

void AmoeboidSmall_AddController__FP4Moby(Moby *self)
{
    Navigate *navigate = self->navigate;
    AmoeboidState *state = self->state;

    state->slot = EnemyController_Add__FP4MobyT0P8Navigateff(navigate->controller, self, navigate, 0.3f, 0.3f);
    if (state->slot == 0xFF) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
    Init__25ControlledMoveToAttackPosPC31ControlledMoveToAttackPosConfigP8NavigateP4MobyPUi(&state->moveToAttack, D_L16_003B7528, navigate, navigate->controller, &state->slot);
}
