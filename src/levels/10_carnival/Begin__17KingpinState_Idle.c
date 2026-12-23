/* Begin__17KingpinState_Idle -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the idle state: clears its field in the state data and blends to the
 * first animation.
 */

typedef struct KingpinState {
    unsigned char pad_00[0x20];
    int field_20;              /* 0x20 */
} KingpinState;

typedef struct Moby {
    unsigned char pad_00[0x58];
    KingpinState *state;            /* 0x58 */
} Moby;

typedef struct KingpinMachine {
    unsigned char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} KingpinMachine;

typedef struct KingpinState_Idle {
    void *vtable;               /* 0x00 */
    KingpinMachine *owner;          /* 0x04 */
} KingpinState_Idle;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

void Begin__17KingpinState_Idle(KingpinState_Idle *self)
{
    Moby *moby = self->owner->moby;

    moby->state->field_20 = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.1f, 0, 1, 0.0f);
}
