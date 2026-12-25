/* SexyBot_Update__FP4Mobyf -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the animation sequences of the robot: each requested mode plays its
 * animations one after the other, then the robot returns to its idle animation.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
} Moby;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int a, int b, float start);

void SexyBot_Update__FP4Mobyf(Moby *moby, float dt)
{
    switch (moby->mode) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 3:
        if (moby->phase == 0) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1, 0.0f);
            moby->phase = 1;
        } else if (moby->phase == 1) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, 0.0f);
                moby->phase = 2;
            }
        } else if (moby->phase == 2) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
                moby->mode = 7;
            }
        }
        break;
    case 2:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
        moby->mode = 7;
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
        moby->mode = 7;
        break;
    case 4:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
        moby->mode = 7;
        break;
    case 5:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
        moby->mode = 7;
        break;
    case 6:
        if (moby->phase == 0) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 8, 0.125f, 0, 1, 0.0f);
            moby->phase = 1;
        } else if (moby->phase == 1) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.125f, 0, 1, 0.0f);
                moby->phase = 2;
            }
        } else if (moby->phase == 2) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.125f, 0, 1, 0.0f);
                moby->mode = 7;
            }
        }
        break;
    case 7:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->mode = 0;
            moby->phase = 0;
        }
        break;
    }
}
