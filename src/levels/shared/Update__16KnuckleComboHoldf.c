/* Update__16KnuckleComboHoldf -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps through the animations of the held combo: the wind-up from the middle of
 * the first one, then the loop once the wind-up has ended. The last phase has its
 * own, empty case: the function tells it apart, but does nothing in it.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct KnuckleComboHold {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
    int phase;                      /* 0x0C */
} KnuckleComboHold;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);

void Update__16KnuckleComboHoldf(KnuckleComboHold *self, float elapsed)
{
    PLAYER *player = self->machine->player;

    switch (self->phase) {
    case 0:
        if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 0.5f) {
            self->phase = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x85, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
            self->phase = 2;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x86, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 2:
        break;
    }
}
