/* ImmatureSpore_Explode__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the immature spore's burst animation the first time it is triggered.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_17BCC8.c.
 */

typedef struct ImmatureSporeMoby {
    char pad_00[0x46];
    unsigned char b_46;             /* 0x46 */
} ImmatureSporeMoby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(ImmatureSporeMoby *moby, unsigned int anim, float blend, int a, int b, float c);

void ImmatureSpore_Explode__FP4Moby(ImmatureSporeMoby *moby)
{
    if (moby->b_46 == 0) {
        moby->b_46 = 1;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, 0.0f);
    }
}
