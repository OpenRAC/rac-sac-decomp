/* EnemyController_IsAnyEnemyAttacking__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether one of the twelve enemies of the controller is attacking.
 * The address of the entry is tested as well, as in the original code.
 */

typedef struct EnemyControllerEntry {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A: 1 chasing, 2 attacking */
    char pad_1C[4];
} EnemyControllerEntry;

typedef struct EnemyControllerContent {
    EnemyControllerEntry entries[12];   /* 0x000 */
} EnemyControllerContent;

typedef struct Moby {
    char pad_00[0x58];
    EnemyControllerContent *state;  /* 0x58 */
} Moby;

int EnemyController_IsAnyEnemyAttacking__FP4Moby(Moby *self)
{
    EnemyControllerContent *state = self->state;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        EnemyControllerEntry *entry = &state->entries[i];

        if (entry != 0 && (entry->flags & 2))
            return 1;
    }
    return 0;
}
