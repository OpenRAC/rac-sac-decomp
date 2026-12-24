/* IsPosValid__18MoveToValidFirePosf -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the enemy can fire from where it stands: always when the target is very
 * near, else when it is in range, in front of the enemy, on screen and in line of sight.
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

extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int target, const VEC3 *pos, VEC2 *dir);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern int CheckLOS__17FireProjectileLOS(struct FireProjectileLOS *los);

int IsPosValid__18MoveToValidFirePosf(MoveToValidFirePos *self, float range)
{
    Moby *moby = self->machine->moby;
    VEC2 dir;
    float distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, &moby->pos, &dir);

    if (distance < self->config->nearRange)
        return 1;
    if (distance > range)
        return 0;
    if (dir.x * moby->forward.x + dir.y * moby->forward.z < self->config->minDot)
        return 0;
    if (!self->skipScreenTest && !GU_IsOnScreen__FPC4VEC3(&moby->pos))
        return 0;
    return CheckLOS__17FireProjectileLOS(self->los) != 0;
}
