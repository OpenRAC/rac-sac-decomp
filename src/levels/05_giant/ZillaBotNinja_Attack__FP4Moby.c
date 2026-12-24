/* ZillaBotNinja_Attack__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack of a ninja and sets how long it lasts.
 *
 * The retail code itself sets the timer and the mode in the first test, then tests the
 * mode and sets the timer again, with the same value in the first two branches.
 */

typedef struct NinjaState {
    char pad_00[0x79];
    unsigned char unk_79;
} NinjaState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0x11];
    NinjaState *state;      /* 0x58 */
    char pad_5C[0x14];
    float timer;            /* 0x70 */
} Moby;

extern float D_L05_00203880;
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void ZillaBotNinja_Attack__FP4Moby(Moby *self)
{
    NinjaState *state = self->state;

    if (state->unk_79) {
        self->timer = D_L05_00203880 * 1.5f;
        self->mode = 3;
    }
    if (self->mode == 3) {
        self->timer = D_L05_00203880 * 1.5f;
    } else if (self->mode == 4) {
        self->timer = D_L05_00203880 * 1.5f;
        self->mode = 3;
    } else {
        self->timer = D_L05_00203880;
        self->mode = 3;
    }
    state->unk_79 = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 6, MOBY_GetMobyAnim__FPC4Moby(self) == 11 ? 0.333f : 0.125f, 0, 1, 0.0f);
    self->phase = 1;
}
