/* ENEMYTARGET_SetTargetAimOffsetY__FUif -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the height that is added to the position of a target when aiming at it.
 */

typedef struct Moby Moby;

typedef struct EnemyTarget {
    char pad_00[0x5C];
    Moby *moby;            /* 0x5C */
    float aimOffsetY;      /* 0x60 */
} EnemyTarget;             /* 0x64 */

extern EnemyTarget D_L01_0031AB40[];

void ENEMYTARGET_SetTargetAimOffsetY__FUif(unsigned int index, float offset)
{
    D_L01_0031AB40[index].aimOffsetY = offset;
}
