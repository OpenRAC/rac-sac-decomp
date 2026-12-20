/* HoloKnuckleAkimbo_PostAnimCallback__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the animation finishes, when the controller state is 1 it hands
 * the moby and its two private tables to HoloKnuckles_DamagePostAnim.
 */

struct Moby;

extern void HoloKnuckles_DamagePostAnim__FP4MobyPP4MobyPUi(struct Moby *moby,
                                                            struct Moby **target,
                                                            unsigned int *state);

struct Moby {
    char pad_00[0x58];          /* 0x00 */
    char *priv;                 /* 0x58 */
};

void HoloKnuckleAkimbo_PostAnimCallback__FP4Moby(struct Moby *moby)
{
    char *priv;

    priv = moby->priv;
    if (*(int *)(priv + 0x4) == 1)
        HoloKnuckles_DamagePostAnim__FP4MobyPP4MobyPUi(moby,
                                                       (struct Moby **)(priv + 0x10),
                                                       (unsigned int *)(priv + 0x50));
}
