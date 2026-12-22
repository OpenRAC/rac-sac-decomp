/* End__15GadgetBotFollow -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the enemy controller that the gadget bot no longer chases its target.
 */

typedef struct Moby Moby;

typedef struct GadgetBotParams {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} GadgetBotParams;

typedef struct GadgetBotState {
    char pad_000[0x208];
    unsigned int enemyId;           /* 0x208 */
} GadgetBotState;

struct Moby {
    char pad_00[0x54];
    GadgetBotParams *params;        /* 0x54 */
    GadgetBotState *state;          /* 0x58 */
};

typedef struct EnemyBrain {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} EnemyBrain;

typedef struct GadgetBotFollow {
    char pad_00[4];
    EnemyBrain *brain;              /* 0x04 */
} GadgetBotFollow;

extern void EnemyController_StopChase__FP4MobyUi(Moby *controller, unsigned int enemyId);

void End__15GadgetBotFollow(GadgetBotFollow *self)
{
    Moby *moby = self->brain->moby;
    GadgetBotState *state = moby->state;
    unsigned int enemyId = state->enemyId;

    EnemyController_StopChase__FP4MobyUi(moby->params->controller, enemyId);
}
