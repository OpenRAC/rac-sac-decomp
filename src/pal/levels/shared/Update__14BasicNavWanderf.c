/* Update__14BasicNavWanderf -- 292 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks to the chosen point and waits there; when the wait time or the
 * alternative wait animation is over, walks or waits again at random.
 * The time step is not used.
 * The random choice is written out for both endings, as the retail code makes it twice.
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

extern float G_yClampDist;
extern int rand(void);
extern int MOBY_GetMobyAnim__FPC4Moby(const struct Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int checkLoop);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(struct Navigate *nav, struct Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern void MOBY_Moved__FP4Moby(struct Moby *moby);
extern void SetWaiting__14BasicNavWander(BasicNavWander *self);
extern void SetWalking__14BasicNavWander(BasicNavWander *self);

void Update__14BasicNavWanderf(BasicNavWander *self, float dt)
{
    struct Moby *moby = self->machine->moby;
    BasicNavWanderData *data = self->machine->data;
    int anim = MOBY_GetMobyAnim__FPC4Moby(moby);

    if (anim == self->config->walkAnim) {
        if (Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self->nav, moby, self->config->navParams, 0, G_yClampDist) == 0)
            SetWaiting__14BasicNavWander(self);
        MOBY_Moved__FP4Moby(moby);
    } else if (anim == self->config->waitAnim) {
        data->waitTime -= 1.0f / 25.0f;
        if (data->waitTime <= 0.0f) {
            if (rand() & 1)
                SetWalking__14BasicNavWander(self);
            else
                SetWaiting__14BasicNavWander(self);
        }
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        if (rand() & 1)
            SetWalking__14BasicNavWander(self);
        else
            SetWaiting__14BasicNavWander(self);
    }
}
