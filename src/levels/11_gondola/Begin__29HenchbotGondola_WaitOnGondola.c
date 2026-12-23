/* Begin__29HenchbotGondola_WaitOnGondola -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the state by blending its moby to animation 2 over an eighth of a
 * second.
 */

typedef struct Moby Moby;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateOwner;

typedef struct State {
    char pad_00[4];
    StateOwner *owner;                      /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__29HenchbotGondola_WaitOnGondola(State *self)
{
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->owner->moby, 2, 0.125f, 0, 1, 0.0f);
}
