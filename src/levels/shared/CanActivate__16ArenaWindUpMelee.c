/* CanActivate__16ArenaWindUpMelee -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the attack can start: its delay has run out and the target is near
 * enough and in front of the enemy.
 */

typedef struct VEC2 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x20];          /* 0x00 */
    VEC3 forward;               /* 0x20 */
    char pad_2C[0x04];          /* 0x2C */
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct WindUpConfig {
    char pad_00[0x34];          /* 0x00 */
    float maxDistance;          /* 0x34 */
    float minCosAngle;          /* 0x38 */
} WindUpConfig;

typedef struct StateMachine {
    char pad_00[0x10];          /* 0x00 */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct ArenaWindUpMelee {
    char pad_00[0x04];          /* 0x00 */
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x08];          /* 0x08 */
    const WindUpConfig *config; /* 0x10 */
    char pad_14[0x04];          /* 0x14 */
    float delay;                /* 0x18 */
} ArenaWindUpMelee;

extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int target, const VEC3 *from, VEC2 *dir);

int CanActivate__16ArenaWindUpMelee(ArenaWindUpMelee *self)
{
    Moby *moby = self->machine->moby;
    VEC2 dir;
    float distance = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, &moby->pos, &dir);

    return self->delay <= 0.0f
        && distance <= self->config->maxDistance
        && moby->forward.x * dir.x + moby->forward.z * dir.y >= self->config->minCosAngle;
}
