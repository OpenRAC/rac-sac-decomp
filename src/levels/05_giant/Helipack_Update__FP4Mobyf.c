/* Helipack_Update__FP4Mobyf -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * State handler for the helipack moby: when the animation reports done, state 1
 * advances to 2 and state 3 returns to 0, each queuing the next blend animation.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_17BB98.c.
 */

typedef struct {
    char pad00[0x45];
    unsigned char state;    /* 0x45 */
} HelipackMoby;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(HelipackMoby *self, int flag);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(HelipackMoby *self, int a, int b, int c, float f, float g);

void Helipack_Update__FP4Mobyf(HelipackMoby *self, float unused)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1) != 0) {
            self->state = 2;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 4, 0, 1, 0.15000000596046448f, 0.0f);
        }
        break;
    case 2:
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1) != 0) {
            self->state = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0, 1, 0.15000000596046448f, 0.0f);
        }
        break;
    }
}
