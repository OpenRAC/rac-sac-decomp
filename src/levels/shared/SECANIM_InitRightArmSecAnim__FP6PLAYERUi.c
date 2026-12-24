/* SECANIM_InitRightArmSecAnim__FP6PLAYERUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the right-arm secondary animation slots of the player to 0xFFFF,
 * records the mode in the two mode words, then initialises the secondary
 * animation on the player's moby and adds it to that moby.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_06AF60.c.
 */

extern void ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(void *moby, void *sec, unsigned int mode);
extern void ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(void *moby, void *sec);

void SECANIM_InitRightArmSecAnim__FP6PLAYERUi(char *player, unsigned int mode)
{
    void *sec = player + 0x3C0;

    *(unsigned int *)(player + 0x3E0) = *(unsigned int *)(player + 0x3DC) =
        *(unsigned int *)(player + 0x3D8) = 0xffff;
    *(unsigned int *)(player + 0x3E4) = *(unsigned int *)(player + 0x3E8) = mode;
    ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(*(void **)(player + 0x260), sec, mode);
    ANIM_AddSecondary__FP4MobyP14ANIM_Secondary(*(void **)(player + 0x260), sec);
}
