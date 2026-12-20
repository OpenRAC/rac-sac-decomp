/* ENEMYTARGET_RemoveTarget__FPC4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the first enemy-target slot that refers to the given moby.
 * The slot table holds 16 entries of 0x64 bytes each; the target
 * pointer is at offset 0x5C of each entry.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0287D0.c.
 */

struct Moby;

struct EnemyTargetSlot {
    char pad_00[0x5C];
    struct Moby *target;            /* 0x5C */
    char pad_60[4];
};

extern struct EnemyTargetSlot D_L01_0031AB40[];

void ENEMYTARGET_RemoveTarget__FPC4Moby(const struct Moby *moby)
{
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (D_L01_0031AB40[i].target == moby) {
            D_L01_0031AB40[i].target = 0;
            return;
        }
    }
}
