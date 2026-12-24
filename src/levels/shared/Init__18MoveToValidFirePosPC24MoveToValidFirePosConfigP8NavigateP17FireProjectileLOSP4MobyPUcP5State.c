/* Init__18MoveToValidFirePosPC24MoveToValidFirePosConfigP8NavigateP17FireProjectileLOSP4MobyPUcP5State -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the behaviour its configuration, its navigation, its line of sight, the enemy
 * controller with the slot in it, and the state to fire from.
 */

struct Moby;
struct Navigate;
struct FireProjectileLOS;
struct State;
struct MoveToValidFirePos;

typedef struct MoveToValidFirePosConfig {
    float startRange;               /* 0x00 */
    float keepRange;                /* 0x04 */
    float minDot;                   /* 0x08 */
    char pad_0C[8];
    float nearRange;                /* 0x14 */
} MoveToValidFirePosConfig;

typedef struct StateMachine {
    char pad_00[4];
    struct MoveToValidFirePos *current; /* 0x04 */
    char pad_08[4];
    int *timer;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct MoveToValidFirePos {
    int field_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    struct Navigate *navigate;      /* 0x0C */
    const MoveToValidFirePosConfig *config; /* 0x10 */
    struct FireProjectileLOS *los;  /* 0x14 */
    struct Moby *controller;        /* 0x18 */
    unsigned char *slot;            /* 0x1C */
    struct State *fireState;        /* 0x20 */
    unsigned char skipScreenTest;          /* 0x24 */
} MoveToValidFirePos;

void Init__18MoveToValidFirePosPC24MoveToValidFirePosConfigP8NavigateP17FireProjectileLOSP4MobyPUcP5State(
    MoveToValidFirePos *self, const MoveToValidFirePosConfig *config, struct Navigate *navigate,
    struct FireProjectileLOS *los, struct Moby *controller, unsigned char *slot, struct State *fireState)
{
    self->skipScreenTest = 1;
    self->navigate = navigate;
    self->los = los;
    self->controller = controller;
    self->slot = slot;
    self->fireState = fireState;
    self->config = config;
}
