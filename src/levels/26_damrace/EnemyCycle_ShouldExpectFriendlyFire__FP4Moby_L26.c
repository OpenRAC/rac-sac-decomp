/* EnemyCycle_ShouldExpectFriendlyFire__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the vehicle object of the cycle whether its fire may hit its own side.
 */

typedef struct FriendlyFireMethod {
    short offset;                           /* 0x00 */
    short pad_02;
    int (*call)(void *self);                /* 0x04 */
} FriendlyFireMethod;

typedef struct EnemyCycleTable {
    char pad_00[0x18];
    FriendlyFireMethod shouldExpectFriendlyFire; /* 0x18 */
} EnemyCycleTable;

typedef struct EnemyCycle {
    char pad_00[0x90];
    const EnemyCycleTable *table;           /* 0x90 */
} EnemyCycle;

typedef struct Moby {
    char pad_00[0x58];
    EnemyCycle *state;                      /* 0x58 */
} Moby;

int EnemyCycle_ShouldExpectFriendlyFire__FP4Moby(Moby *self)
{
    EnemyCycle *cycle = self->state;
    const FriendlyFireMethod *method = &cycle->table->shouldExpectFriendlyFire;

    return method->call((char *)cycle + method->offset);
}
