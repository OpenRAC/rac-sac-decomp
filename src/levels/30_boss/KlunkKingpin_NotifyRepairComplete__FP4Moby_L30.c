/* KlunkKingpin_NotifyRepairComplete__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the animation that follows the repair of the Kingpin suit.
 */

typedef struct StateMachine {
    char pad_00[0x14];
    int anim;                       /* 0x14 */
} StateMachine;

typedef struct KingpinState {
    char pad_00[0x44];
    StateMachine machine;           /* 0x44 */
} KingpinState;

typedef struct Moby {
    char pad_00[0x58];
    KingpinState *state;            /* 0x58 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);

static __inline__ void PlayAnim(Moby *self, int anim, float blend)
{
    self->state->machine.anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, blend, 0, 1, 0.0f);
}

void KlunkKingpin_NotifyRepairComplete__FP4Moby(Moby *self)
{
    PlayAnim(self, 17, 0.125f);
}
