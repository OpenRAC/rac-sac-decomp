/* Begin__8BackAway -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts backing away: clears five movement values, sets the timer and blends
 * to the configured animation.
 */

typedef struct Moby Moby;

typedef struct BackAwayConfig {
    unsigned int anim;                      /* 0x00 */
    int duration;                           /* 0x04 */
} BackAwayConfig;

typedef struct Navigate {
    char pad_00[8];
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    char pad_10[0xC];
    float field_1C;                         /* 0x1C */
    float field_20;                         /* 0x20 */
    float field_24;                         /* 0x24 */
} Navigate;

typedef struct StateMachine {
    char pad_00[0xC];
    int *timer;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct BackAway {
    int unk_00;
    StateMachine *machine;                  /* 0x04 */
    int unk_08;
    Navigate *navigate;                     /* 0x0C */
    const BackAwayConfig *config;           /* 0x10 */
} BackAway;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);

static __inline__ void Navigate_Stop(Navigate *navigate)
{
    navigate->field_1C = 0.0f;
    navigate->field_24 = 0.0f;
    navigate->field_20 = 0.0f;
    navigate->field_08 = 0.0f;
    navigate->field_0C = 0.0f;
}

void Begin__8BackAway(BackAway *self)
{
    int *timer = self->machine->timer;

    Navigate_Stop(self->navigate);
    *timer = self->config->duration;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->anim, 0.125f, 0, 1, 0.0f);
}
