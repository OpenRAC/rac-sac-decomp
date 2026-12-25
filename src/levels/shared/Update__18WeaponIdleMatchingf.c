/* Update__18WeaponIdleMatchingf -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base idle update and snaps the weapon's own animation to the time
 * of the player's arm animation.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;        /* 0x3B4 */
} PLAYER;

typedef struct WeaponStateMachine {
    char pad_00[0x10];
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponIdleMatching {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
} WeaponIdleMatching;

extern void Update__10WeaponIdlef(WeaponIdleMatching *self, float dt);
extern float SECANIM_GetAnimTime__FPC6PLAYER(const PLAYER *player);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void Update__18WeaponIdleMatchingf(WeaponIdleMatching *self, float dt)
{
    PLAYER *player;

    Update__10WeaponIdlef(self, dt);
    player = self->machine->player;
    MOBY_SnapMobyAnim__FP4MobyUif(player->weapon, 0, SECANIM_GetAnimTime__FPC6PLAYER(player));
}
