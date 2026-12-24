/* IsPosValid__21MoveToValidFirePosLOSf -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the enemy can fire from where it stands: the target is in range and in
 * front of it, the enemy is on screen if it has to be, and the line of sight is clear.
 */

struct Navigate;

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct MoveToValidFirePosLOSConfig {
    float startRange;               /* 0x00 */
    float keepRange;                /* 0x04 */
    float minDot;                   /* 0x08 */
    char pad_0C[4];
    VEC3 offset;                    /* 0x10 */
    char pad_1C[4];
    unsigned char needsScreen;      /* 0x20 */
    unsigned char checkFlag;        /* 0x21 */
} MoveToValidFirePosLOSConfig;

struct MoveToValidFirePosLOS;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*func)(struct MoveToValidFirePosLOS *self, float range); /* 0x04 */
} VMethod;

typedef struct StateMachine {
    char pad_00[4];
    struct MoveToValidFirePosLOS *current; /* 0x04 */
    char pad_08[4];
    int *timer;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct MoveToValidFirePosLOS {
    int field_00;
    StateMachine *machine;          /* 0x04 */
    const VMethod *vtbl;            /* 0x08 */
    struct Navigate *navigate;      /* 0x0C */
    const MoveToValidFirePosLOSConfig *config; /* 0x10 */
} MoveToValidFirePosLOS;

extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int target, const VEC3 *pos, VEC2 *dir);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern int BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(Moby *moby, const VEC3 *offset, int flag);

int IsPosValid__21MoveToValidFirePosLOSf(MoveToValidFirePosLOS *self, float range)
{
    Moby *moby = self->machine->moby;
    VEC2 dir;

    if (ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, &moby->pos, &dir) > range)
        return 0;
    if (dir.x * moby->forward.x + dir.y * moby->forward.z < self->config->minDot)
        return 0;
    if (self->config->needsScreen && !GU_IsOnScreen__FPC4VEC3(&moby->pos))
        return 0;
    return BasicBehaviors_CheckLOS__FP4MobyPC4VEC3b(self->machine->moby, &self->config->offset, self->config->checkFlag);
}
