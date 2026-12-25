/* ExpatShared_UpdateIdleAnim__FP4Mobyf -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes on to another idle animation, picked at random among the other two, when the
 * present one is over.
 */

typedef struct Moby Moby;

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
    float start);
extern void ExpatShared_InitIdleAnim__FP4Mobyf(Moby *self, float blend);

static __inline__ int FlipCoin(void)
{
    return rand() & 1;
}

void ExpatShared_UpdateIdleAnim__FP4Mobyf(Moby *self, float blend)
{
    unsigned int anim;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        anim = MOBY_GetMobyAnim__FPC4Moby(self);
        if (anim == 0) {
            ExpatShared_InitIdleAnim__FP4Mobyf(self, blend);
        } else {
            if (anim == 1)
                anim = FlipCoin() ? 0 : 0x12;
            else
                anim = FlipCoin() ^ 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, blend, 0, 1, 0.0f);
        }
    }
}
