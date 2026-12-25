/* GetDesiredState__16WeaponVacuumSuck -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the base state for the next state, and starts animation 5 of the held
 * weapon when that call has just marked the firing as finished.
 */

typedef struct State State;
typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;                   /* 0x3B4 */
} PLAYER;

typedef struct VacuumSuckConfig {
    unsigned int anims[2];          /* 0x00 */
    unsigned int loopAnim;          /* 0x08 */
    char pad_0C[8];
    int weaponMode;                 /* 0x14 */
    int weaponPhase;                /* 0x18 */
} VacuumSuckConfig;

typedef struct StateContext {
    char pad_00[0xC];
    unsigned char *finished;        /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateContext;

typedef struct WeaponVacuumSuck {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[4];
    const VacuumSuckConfig *config; /* 0x0C */
} WeaponVacuumSuck;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern State *GetDesiredState__24WeaponFireStreaming3Part(WeaponVacuumSuck *self);

State *GetDesiredState__16WeaponVacuumSuck(WeaponVacuumSuck *self)
{
    unsigned char *finished = self->context->finished;
    unsigned char wasFinished = *finished;
    State *next = GetDesiredState__24WeaponFireStreaming3Part(self);

    if (!wasFinished && *finished) {
        Moby *weapon = self->context->player->weapon;

        if (weapon) {
            MOBY_SnapMobyAnim__FP4MobyUif(weapon, 5, 0.0f);
        }
    }
    return next;
}
