/* ArenaAmoeboidSmall_AddController__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the small amoeboid with its enemy controller, if it has one, and flags
 * the moby. Returns whether it did.
 */

struct Moby;

typedef struct Navigate Navigate;

typedef struct ArenaSwarm {
    int unk_00;
} ArenaSwarm;

typedef struct AmoeboidSmallState {
    char pad_00[0x20];
    struct Moby *controller;        /* 0x20 */
    char pad_24[0x1C];
    unsigned int controllerId;      /* 0x40 */
    char pad_44[0xAC];
    ArenaSwarm swarm;               /* 0xF0 */
} AmoeboidSmallState;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;             /* 0x54 */
    AmoeboidSmallState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern unsigned int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern void SetEnemyControllerData__10ArenaSwarmP4MobyUi(ArenaSwarm *self, Moby *controller, unsigned int id);

int ArenaAmoeboidSmall_AddController__FP4Moby(Moby *self)
{
    AmoeboidSmallState *state = self->state;
    Navigate *navigate = self->navigate;

    if (state->controller == 0) {
        return 0;
    } else {
        state->controllerId = EnemyController_Add__FP4MobyT0P8Navigateff(state->controller, self, navigate, 0.4f, 0.4f);
        SetEnemyControllerData__10ArenaSwarmP4MobyUi(&state->swarm, state->controller, state->controllerId);
        self->flags |= 0x10;
        return 1;
    }
}
