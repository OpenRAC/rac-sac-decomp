/* HighStakesGBRussian_Update__FP4Mobyf -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts another random idle animation each time the current one ends, then
 * updates the character's camera fade.
 */

typedef struct Moby Moby;

extern unsigned int D_L15_00259880[];

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void CameraFader_Update__FP4Moby(Moby *moby);

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

void HighStakesGBRussian_Update__FP4Mobyf(Moby *self, float dt)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        int pick = RandomInt(6);

        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, D_L15_00259880[pick], 0.125f, 0, 1, 0.0f);
    }
    CameraFader_Update__FP4Moby(self);
}
