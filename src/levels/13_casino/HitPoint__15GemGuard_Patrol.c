/* HitPoint__15GemGuard_Patrol -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the points the guard has reached: at some it stops and plays its idle
 * animation, at the seventh it starts its talk, at the others it walks on.
 */

typedef struct Moby Moby;

typedef struct GemGuardParams {
    char pad_00[0x68];
    Moby *partner;              /* 0x68 */
} GemGuardParams;

typedef struct GemGuardState {
    unsigned char numPoints;    /* 0x00 */
} GemGuardState;

struct Moby {
    char pad_00[0x54];
    GemGuardParams *params;     /* 0x54 */
    GemGuardState *state;       /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct PatrolConfig {
    unsigned int idleAnim;      /* 0x00 */
} PatrolConfig;

typedef struct GemGuard_Patrol {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    char pad_08[4];
    PatrolConfig *config;       /* 0x0C */
    char pad_10[0x14];
    unsigned char walking;      /* 0x24 */
} GemGuard_Patrol;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void GemGuard_StartTalk__FP4MobyT0(Moby *self, Moby *partner);

void HitPoint__15GemGuard_Patrol(GemGuard_Patrol *self)
{
    Moby *moby = self->machine->moby;
    GemGuardState *state = moby->state;
    GemGuardParams *params = moby->params;

    state->numPoints++;
    switch (state->numPoints) {
    case 2:
    case 4:
    case 6:
    case 9:
        self->walking = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->idleAnim, 0.125f, 0, 1, 0.0f);
        break;
    case 7:
        GemGuard_StartTalk__FP4MobyT0(moby, params->partner);
        break;
    case 1:
    case 3:
    case 5:
    case 10:
    case 11:
        self->walking = 1;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    }
}
