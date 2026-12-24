/* Begin__24DroneStrafeTowardsTarget -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends the drone into animation 6 unless it is already playing, then
 * starts strafing towards its target.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                                        int a, int b, float start);
extern void Begin__19StrafeTowardsTarget(State *self);

void Begin__24DroneStrafeTowardsTarget(State *self)
{
    Moby *moby = self->machine->moby;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) != 6)
        MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
    Begin__19StrafeTowardsTarget(self);
}
