/* Begin__11BasicGetHit -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends in the hit animation, remembers the frame of the hit and clears the
 * knockback flag.
 */

struct Moby;

struct Navigate;
struct State;

typedef struct LaunchAnims {
    unsigned char anim[4];
} LaunchAnims;

typedef struct BasicGetHitData {
    char knockback[0x20];      /* 0x00 */
    struct Navigate *nav;      /* 0x20 */
    float unk_24;              /* 0x24 */
    LaunchAnims anims;         /* 0x28 */
    unsigned char inKnockback; /* 0x2C */
    unsigned char launchPhase; /* 0x2D */
} BasicGetHitData;

typedef struct StateMachine {
    char pad_00[0xC];
    BasicGetHitData *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct BasicGetHitConfig {
    unsigned int anim;       /* 0x00 */
    float minInterval;       /* 0x04 */
    int knockback[1];        /* 0x08 */
} BasicGetHitConfig;

typedef struct BasicGetHit {
    int unk_00;
    StateMachine *machine;            /* 0x04 */
    const void *vtable;               /* 0x08 */
    const BasicGetHitConfig *config;  /* 0x0C */
    struct State *next;               /* 0x10 */
    unsigned int lastHitFrame;        /* 0x14 */
} BasicGetHit;

extern unsigned int g_frameCount;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__11BasicGetHit(BasicGetHit *self)
{
    struct Moby *moby = self->machine->moby;
    BasicGetHitData *data = self->machine->data;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    self->lastHitFrame = g_frameCount;
    data->inKnockback = 0;
}
