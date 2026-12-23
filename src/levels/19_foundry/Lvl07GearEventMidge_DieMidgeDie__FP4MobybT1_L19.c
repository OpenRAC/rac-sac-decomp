/* Lvl07GearEventMidge_DieMidgeDie__FP4MobybT1 -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays one of the two death animations of the midge. With skip set the
 * animation jumps to its end and the midge is marked for removal at once.
 */

typedef struct MidgeState {
    unsigned char dying;        /* 0x00 */
} MidgeState;

typedef struct Moby {
    char pad_00[0x58];
    MidgeState *state;          /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
    char pad_74[0x76 - 0x74];
    unsigned char drawDistance; /* 0x76 */
    unsigned char updateDistance; /* 0x77 */
} Moby;

extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Lvl07GearEventMidge_DieMidgeDie__FP4MobybT1(Moby *self, int second, int skip)
{
    MidgeState *state = self->state;

    if (!second) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 15, skip ? MOBY_GetMobyAnimDuration__FPC4MobyUi(self, 15) : 0.0f, 0, 1, 0.0f);
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 18, skip ? MOBY_GetMobyAnimDuration__FPC4MobyUi(self, 18) : 0.0f, 0, 1, 0.0f);
    }
    if (skip) {
        self->flags |= 0x10;
    }
    state->dying = 1;
}
