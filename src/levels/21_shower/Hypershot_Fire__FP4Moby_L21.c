/* Hypershot_Fire__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the firing animation onto the moby and marks it as firing.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_17CB40.c.
 */
typedef struct Moby {
    char pad_00[0x45];
    unsigned char state; /* 0x45 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);

void Hypershot_Fire__FP4Moby(Moby *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.1f, 0, 1, 0.0f);
    self->state = 1;
}
