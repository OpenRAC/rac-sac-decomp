/* Init__9NinjaSparP17AlertBehaviorDataP13EnemyBehaviorP4Moby -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the behaviors and the partner of the spar and marks its role as
 * not chosen yet.
 */

struct AlertBehaviorData;
struct EnemyBehavior;
struct Moby;

typedef struct NinjaSpar {
    char pad_00[0xC];
    struct AlertBehaviorData *alertBehavior; /* 0x0C */
    struct EnemyBehavior *enemyBehavior;    /* 0x10 */
    struct Moby *partner;                   /* 0x14 */
    int role;                               /* 0x18 */
} NinjaSpar;

void Init__9NinjaSparP17AlertBehaviorDataP13EnemyBehaviorP4Moby(NinjaSpar *self, struct AlertBehaviorData *alertBehavior, struct EnemyBehavior *enemyBehavior, struct Moby *partner)
{
    self->alertBehavior = alertBehavior;
    self->partner = partner;
    self->enemyBehavior = enemyBehavior;
    self->role = -1;
}
