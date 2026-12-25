/* Begin__14BasicNavWander -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends in the walk animation and picks the first point to wander to.
 */

struct Moby;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct Navigate {
    VEC2 target;             /* 0x00 */
} Navigate;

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

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void GetWanderPos__14BasicNavWanderP4VEC2(BasicNavWander *self, VEC2 *pos);

void Begin__14BasicNavWander(BasicNavWander *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->walkAnim, 0.125f, 0, 1, 0.0f);
    GetWanderPos__14BasicNavWanderP4VEC2(self, &self->nav->target);
}
