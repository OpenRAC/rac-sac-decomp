/* Timestep__18MoveToValidFirePosf -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers that the enemy has come near the target, after which it no longer has to be
 * on screen to fire.
 */

struct Moby;
struct Navigate;
struct FireProjectileLOS;
struct State;
struct MoveToValidFirePos;

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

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

extern float ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);

void Timestep__18MoveToValidFirePosf(MoveToValidFirePos *self, float dt)
{
    if (!self->skipScreenTest) {
        float distanceSq = ENEMYTARGET_GetTargetDist2DSq__FUiPC4VEC3(0, &self->machine->moby->pos);

        if (distanceSq < self->config->nearRange * self->config->nearRange)
            self->skipScreenTest = 1;
    }
}
