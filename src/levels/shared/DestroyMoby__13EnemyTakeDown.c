/* DestroyMoby__13EnemyTakeDown -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the enemy taken down as gone and destroys its moby.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct EnemyMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} EnemyMachine;

typedef struct EnemyTakeDown {
    char pad_00[0x4];
    EnemyMachine *machine;      /* 0x04 */
} EnemyTakeDown;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void DestroyMoby__13EnemyTakeDown(EnemyTakeDown *self)
{
    EnemyMachine *machine = self->machine;
    Moby *moby = machine->moby;

    moby->flags |= 0x8;
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
