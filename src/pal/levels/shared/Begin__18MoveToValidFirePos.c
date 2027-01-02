/* Begin__18MoveToValidFirePos -- 112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts moving to a valid firing position: selects the
 * navigation mode, blends to the movement animation and starts the chase of
 * the target, if there is one.
 */

typedef struct Moby Moby;

typedef struct Navigate {
    int mode;                       /* 0x00 */
} Navigate;

typedef struct StateMachine {
    char pad_00[0xC];
    Navigate *navigate;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct MoveToValidFirePosConfig {
    char pad_00[0xC];
    unsigned int anim;              /* 0x0C */
} MoveToValidFirePosConfig;

typedef struct MoveToValidFirePos {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[8];
    MoveToValidFirePosConfig *config;  /* 0x10 */
    char pad_14[4];
    Moby *controller;               /* 0x18 */
    unsigned char *target;          /* 0x1C */
} MoveToValidFirePos;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int target);

void Begin__18MoveToValidFirePos(MoveToValidFirePos *self)
{
    self->machine->navigate->mode = 5;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    if (self->controller != 0) {
        EnemyController_StartChase__FP4MobyUi(self->controller, *self->target);
    }
}
