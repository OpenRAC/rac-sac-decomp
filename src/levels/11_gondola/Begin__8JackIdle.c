/* Begin__8JackIdle -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the idle state: clears its field in the state data and blends to the
 * first animation.
 */

typedef struct JackState {
    unsigned char pad_00[0x120];
    int field_120;              /* 0x120 */
} JackState;

typedef struct Moby {
    unsigned char pad_00[0x58];
    JackState *state;            /* 0x58 */
} Moby;

typedef struct JackMachine {
    unsigned char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} JackMachine;

typedef struct JackIdle {
    void *vtable;               /* 0x00 */
    JackMachine *owner;          /* 0x04 */
} JackIdle;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

void Begin__8JackIdle(JackIdle *self)
{
    Moby *moby = self->owner->moby;

    moby->state->field_120 = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.15f, 0, 1, 0.0f);
}
