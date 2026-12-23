/* CrateAmmoSpawned_Init__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the common crate setup and sets one more crate flag in level 30.
 */

typedef struct CrateCommonContent {
    char pad_00[0xC];
    unsigned short flags; /* 0x0C */
} CrateCommonContent;

typedef struct Moby {
    char pad_00[0x58];
    CrateCommonContent *state; /* 0x58 */
} Moby;

extern int G_levelId;
extern void CrateShared_Init__FP4MobyP18CrateCommonContent(Moby *moby, CrateCommonContent *content);

int CrateAmmoSpawned_Init__FP4Moby(Moby *moby)
{
    CrateCommonContent *content = moby->state;

    CrateShared_Init__FP4MobyP18CrateCommonContent(moby, content);
    if (G_levelId == 30) {
        content->flags |= 0x1000;
    }
    return 1;
}
