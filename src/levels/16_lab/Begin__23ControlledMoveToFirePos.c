/* Begin__23ControlledMoveToFirePos -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the state's variables and starts the enemy's ranged attack unless it is
 * already running.
 */

typedef struct EnemyState {
    char pad_00[0x1A];
    unsigned short flags; /* 0x1A */
    char pad_1C[0x4];
} EnemyState;

typedef struct EnemyControllerState {
    EnemyState attacks[12]; /* 0x00 */
} EnemyControllerState;

typedef struct Moby {
    char pad_00[0x58];
    EnemyControllerState *state; /* 0x58 */
} Moby;

typedef struct FirePosVars {
    unsigned int anim; /* 0x00 */
    int unk_04; /* 0x04 */
    float turn; /* 0x08 */
    float turnSpeed; /* 0x0C */
    unsigned char facing; /* 0x10 */
} FirePosVars;

typedef struct Controller {
    char pad_00[0xC];
    FirePosVars *vars; /* 0x0C */
    Moby *moby; /* 0x10 */
} Controller;

typedef struct ControlledMoveToFirePos {
    char pad_00[0x4];
    Controller *controller; /* 0x04 */
    char pad_08[0x4];
    const struct MoveParams *params; /* 0x0C */
    struct Navigate *navigate; /* 0x10 */
    Moby *enemy; /* 0x14 */
    unsigned int *attack; /* 0x18 */
} ControlledMoveToFirePos;

extern void EnemyController_StartRanged__FP4MobyUi(Moby *moby, unsigned int attack);

static __inline__ int IsRangedActive(Moby *enemy, unsigned int attack)
{
    int flags = enemy->state->attacks[attack].flags;

    return (flags >> 5) & 1;
}

void Begin__23ControlledMoveToFirePos(ControlledMoveToFirePos *self)
{
    FirePosVars *vars = self->controller->vars;

    vars->unk_04 = 0;
    vars->turn = 0.0f;
    vars->turnSpeed = 0.0f;
    if (!IsRangedActive(self->enemy, *self->attack)) {
        EnemyController_StartRanged__FP4MobyUi(self->enemy, *self->attack);
    }
    vars->facing = 0;
}
