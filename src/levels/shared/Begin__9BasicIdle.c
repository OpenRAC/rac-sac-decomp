/* Begin__9BasicIdle -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the idle animation and picks a random time until the next fidget.
 */

typedef struct Moby Moby;

typedef struct IdleContent {
    float timer;                /* 0x00 */
} IdleContent;

typedef struct StateMachine {
    char pad_00[0xC];
    IdleContent *content;                /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct IdleConfig {
    int idleAnim;               /* 0x00 */
    int fidgetAnim;             /* 0x04 */
    float minTime;              /* 0x08 */
    float maxTime;              /* 0x0C */
} IdleConfig;

typedef struct BasicIdle {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    const void *vtable;         /* 0x08 */
    IdleConfig *config;         /* 0x0C */
} BasicIdle;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int rand(void);

static __inline__ void RandomRange(float *out, float min, float max)
{
    float range = max - min;

    *out = min + range * (rand() * (1.0f / 2147483648.0f));
}

void Begin__9BasicIdle(BasicIdle *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->idleAnim, 0.125f, 0, 1, 0.0f);
    RandomRange(&self->machine->content->timer, self->config->minTime, self->config->maxTime);
}
