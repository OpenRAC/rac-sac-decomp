/* Begin__8HatThrow -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hat throw: records its animation in the moby's state, blends
 * the moby into it and resets the phase.
 */

typedef struct MobyState {
    char pad_00[0x120];
    int anim;               /* 0x120 */
} MobyState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;    /* 0x46 */
    char pad_47[0x11];
    MobyState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct HatThrow {
    int unk_00;
    StateMachine *machine;  /* 0x04 */
} HatThrow;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__8HatThrow(HatThrow *self)
{
    Moby *moby = self->machine->moby;

    moby->state->anim = 9;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.15f, 0, 1, 0.0f);
    moby->phase = 0;
}
