/* ExpatShared_InitIdleAnim__FP4Mobyf -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an idle animation: one time in three the first variation, otherwise the
 * second.
 */

typedef struct Moby Moby;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
    float start);

/* A random number from 0 to n - 1. */
static __inline__ int Rand(int n)
{
    return rand() % n;
}

void ExpatShared_InitIdleAnim__FP4Mobyf(Moby *self, float blend)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, Rand(3) == 1 ? 1 : 0x12, blend, 0, 1, 0.0f);
}
