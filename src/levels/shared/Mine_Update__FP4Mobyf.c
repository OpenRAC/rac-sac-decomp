/* Mine_Update__FP4Mobyf -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a mine for its current state.
 */

typedef struct Moby {
    char pad0[0x45];
    unsigned char state;
} Moby;

extern void Mine_UpdateLaunch__FP4Moby(Moby *moby);
extern void Mine_WaitGround__FP4Moby(Moby *moby);
extern void Mine_Melee__FP4Moby(Moby *moby);
extern void Mine_UpdateSeek__FP4Moby(Moby *moby);
extern void Mine_UpdateBurning__FP4Moby(Moby *moby);

void Mine_Update__FP4Mobyf(Moby *moby, float dt)
{
    switch (moby->state) {
    case 0:
        Mine_UpdateLaunch__FP4Moby(moby);
        break;
    case 1:
        Mine_WaitGround__FP4Moby(moby);
        break;
    case 2:
        Mine_Melee__FP4Moby(moby);
        break;
    case 3:
        Mine_UpdateSeek__FP4Moby(moby);
        break;
    case 4:
        Mine_UpdateBurning__FP4Moby(moby);
        break;
    }
}
