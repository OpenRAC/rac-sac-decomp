/* Begin__20CasinoGuard_PointGun -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the animation of the guard pointing its gun and fails the mission.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_PointGun {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} CasinoGuard_PointGun;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Level05CasinoController_MissionFailed__FP4Mobyb(Moby *moby, int shout);

void Begin__20CasinoGuard_PointGun(CasinoGuard_PointGun *self)
{
    Moby *moby = self->machine->moby;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x15, 0.125f, 0, 1, 0.0f);
    Level05CasinoController_MissionFailed__FP4Mobyb(moby, 1);
}
