/* Begin__11CPKnockback -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the knockback animation of the pirate and the knockback itself.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
    float start);
extern void Begin__14BasicKnockback(State *self);

void Begin__11CPKnockback(State *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->owner, 4, 0.125f, 0, 1, 0.0f);
    Begin__14BasicKnockback(self);
}
