/* Begin__25ControlledMoveToAttackPos -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the enemy's chase unless it is already running, clears the state's
 * variables and blends to the moving animation. As in the retail code the turn
 * speed is read back right after it was cleared, as the start value of the blend.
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

typedef struct Turn {
    float angle; /* 0x00 */
    float speed; /* 0x04 */
} Turn;

typedef struct AttackPosVars {
    int unk_00; /* 0x00 */
    Turn turn; /* 0x04 */
    unsigned int anim; /* 0x0C */
    int status; /* 0x10 */
} AttackPosVars;

typedef struct MoveParams {
    unsigned int moveAnim; /* 0x00 */
} MoveParams;

typedef struct Controller {
    char pad_00[0xC];
    AttackPosVars *vars; /* 0x0C */
    Moby *moby; /* 0x10 */
} Controller;

typedef struct ControlledMoveToAttackPos {
    char pad_00[0x4];
    Controller *controller; /* 0x04 */
    char pad_08[0x4];
    const MoveParams *params; /* 0x0C */
    struct Navigate *navigate; /* 0x10 */
    Moby *enemy; /* 0x14 */
    unsigned int *attack; /* 0x18 */
} ControlledMoveToAttackPos;

extern void EnemyController_StartChase__FP4MobyUi(Moby *moby, unsigned int attack);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ int IsChasing(Moby *enemy, unsigned int attack)
{
    return enemy->state->attacks[attack].flags & 1;
}

static __inline__ void ResetTurn(Turn *turn)
{
    turn->angle = 0.0f;
    turn->speed = 0.0f;
}

static __inline__ float GetTurnSpeed(Turn *turn)
{
    return turn->speed;
}

void Begin__25ControlledMoveToAttackPos(ControlledMoveToAttackPos *self)
{
    AttackPosVars *vars = self->controller->vars;
    Moby *moby = self->controller->moby;

    if (!IsChasing(self->enemy, *self->attack)) {
        EnemyController_StartChase__FP4MobyUi(self->enemy, *self->attack);
    }
    vars->status = 0;
    vars->unk_00 = 0;
    vars->anim = self->params->moveAnim;
    ResetTurn(&vars->turn);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, vars->anim, 0.125f, 0, 1, GetTurnSpeed(&vars->turn));
}
