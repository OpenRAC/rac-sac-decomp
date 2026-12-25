/* Begin__7CPChase -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the chase: blends to the run animation, starts the enemy controller,
 * begins in the attack phase (1) when the charge came before, else in the walking
 * phase (0), and picks a random time to the next charge.
 */

typedef struct Moby {
    char pad_00[0x54];
    struct PirateParams *params; /* 0x54 */
    struct PirateVars *vars;     /* 0x58 */
} Moby;

typedef struct PirateParams {
    char pad_00[0x34];
    Moby *controller;           /* 0x34 */
} PirateParams;

typedef struct ChaseData {
    float chargeTimer;          /* 0x00 */
    unsigned char phase;        /* 0x04 */
} ChaseData;

typedef struct FloatRange {
    float min;
    float max;
} FloatRange;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    ChaseData *data;            /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

typedef struct PirateVars {
    char pad_00[0xF4];
    State charge;               /* 0xF4 */
    char pad_FC[0x10];
    unsigned int chase;         /* 0x10C */
} PirateVars;

extern FloatRange D_L27_00242590;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int chase);
extern int rand(void);

static __inline__ float RandomInRange(const FloatRange *range)
{
    float min = range->min;
    float size = range->max - min;

    return min + size * (rand() * 4.65661287e-10f);
}

void Begin__7CPChase(State *self)
{
    ChaseData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    PirateVars *vars = moby->vars;
    PirateParams *params = moby->params;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
    EnemyController_StartChase__FP4MobyUi(params->controller, vars->chase);
    if (self->machine->previous == &vars->charge) {
        data->phase = 1;
    } else {
        data->phase = 0;
    }
    data->chargeTimer = RandomInRange(&D_L27_00242590);
}
