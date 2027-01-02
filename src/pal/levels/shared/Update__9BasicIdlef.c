/* Update__9BasicIdlef -- 220 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the fidget animation once the idle timer runs out, and starts the state
 * again when that animation is done.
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

typedef struct BasicIdle BasicIdle;

typedef struct IdleVtable {
    char pad_00[0x20];
    short beginOffset;          /* 0x20 */
    short pad_22;
    void (*begin)(void *self);  /* 0x24 */
} IdleVtable;

struct BasicIdle {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    const IdleVtable *vtable;   /* 0x08 */
    IdleConfig *config;         /* 0x0C */
};

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

void Update__9BasicIdlef(BasicIdle *self, float dt)
{
    Moby *moby = self->machine->moby;
    IdleContent *content = self->machine->content;

    if (self->config->fidgetAnim != -1 && MOBY_GetMobyAnim__FPC4Moby(moby) == self->config->idleAnim) {
        content->timer -= 1.0f / 25.0f;
        if (content->timer <= 0.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->fidgetAnim, 0.125f, 0, 1, 0.0f);
        }
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        self->vtable->begin((char *)self + self->vtable->beginOffset);
    }
}
