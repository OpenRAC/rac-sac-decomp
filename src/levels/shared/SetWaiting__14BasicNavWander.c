/* SetWaiting__14BasicNavWander -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the wanderer: blends in the wait animation with a random wait time, or
 * at times the alternative wait animation when there is one and it is not
 * already playing.
 */

struct Moby;

struct Navigate;
struct Trigger;

struct NavigateParams;

typedef struct BasicNavWanderConfig {
    int walkAnim;                            /* 0x00 */
    int waitAnim;                            /* 0x04 */
    int altWaitAnim;                         /* 0x08 */
    const struct NavigateParams *navParams;  /* 0x0C */
    unsigned int minRadius;                  /* 0x10 */
    unsigned int maxRadius;                  /* 0x14 */
    float minWait;                           /* 0x18 */
    float maxWait;                           /* 0x1C */
} BasicNavWanderConfig;

typedef struct BasicNavWanderData {
    float waitTime;          /* 0x00 */
} BasicNavWanderData;

typedef struct StateMachine {
    char pad_00[0xC];
    BasicNavWanderData *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct BasicNavWander {
    int unk_00;
    StateMachine *machine;               /* 0x04 */
    const void *vtable;                  /* 0x08 */
    const BasicNavWanderConfig *config;  /* 0x0C */
    struct Navigate *nav;                /* 0x10 */
    const struct Trigger *trigger;       /* 0x14 */
} BasicNavWander;

extern int MOBY_GetMobyAnim__FPC4Moby(const struct Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

void SetWaiting__14BasicNavWander(BasicNavWander *self)
{
    struct Moby *moby = self->machine->moby;
    BasicNavWanderData *data = self->machine->data;

    if (self->config->altWaitAnim == -1 || (rand() & 1) || MOBY_GetMobyAnim__FPC4Moby(moby) == self->config->altWaitAnim) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->waitAnim, 0.125f, 0, 1, 0.0f);
        data->waitTime = RandomRange(self->config->minWait, self->config->maxWait);
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->altWaitAnim, 0.125f, 0, 1, 0.0f);
    }
}
