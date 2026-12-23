/* ENEMYTARGET_AddTarget__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a moby in the first free slot of the enemy targets and returns the
 * slot's index, or 0xFF when all are taken.
 */

struct Moby;

typedef struct EnemyTarget {
    char pad_00[0x5C];
    struct Moby *moby;          /* 0x5C */
    char pad_60[4];
} EnemyTarget;

extern EnemyTarget D_L01_0031AB40[16];

unsigned int ENEMYTARGET_AddTarget__FP4Moby(struct Moby *moby)
{
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (D_L01_0031AB40[i].moby == 0) {
            D_L01_0031AB40[i].moby = moby;
            return i;
        }
    }
    return 0xFF;
}
