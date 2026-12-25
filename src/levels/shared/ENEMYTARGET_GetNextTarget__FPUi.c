/* ENEMYTARGET_GetNextTarget__FPUi -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the shared target cursor to the next record that holds a moby,
 * wrapping at the end of the table. Returns the moby and optionally the index of
 * its record, or 0 when no record is in use.
 */

typedef struct Moby Moby;

typedef struct EnemyTarget {
    char pad_00[0x5C];
    Moby *moby;            /* 0x5C */
    float aimOffsetY;      /* 0x60 */
} EnemyTarget;             /* 0x64 */

extern EnemyTarget D_L01_0031AB40[];

/* The record found last, and the end of the table. */
extern EnemyTarget *D_L01_0024D614;
extern EnemyTarget *D_L01_0024D618;

Moby *ENEMYTARGET_GetNextTarget__FPUi(unsigned int *index)
{
    EnemyTarget *target = D_L01_0024D614;
    unsigned int tries = 0;

    do {
        target++;
        if (target == D_L01_0024D618) {
            target = D_L01_0031AB40;
        }
        if (target->moby != 0) {
            if (index != 0) {
                *index = target - D_L01_0031AB40;
            }
            D_L01_0024D614 = target;
            return target->moby;
        }
        tries++;
    } while (tries < 17);
    return 0;
}
