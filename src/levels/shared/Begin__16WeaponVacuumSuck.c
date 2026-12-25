/* Begin__16WeaponVacuumSuck -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts animation 4 of the held weapon, then begins the base state.
 */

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
extern void Begin__24WeaponFireStreaming3Part(WeaponVacuumSuck *self);

void Begin__16WeaponVacuumSuck(WeaponVacuumSuck *self)
{
    MOBY_SnapMobyAnim__FP4MobyUif(self->context->player->weapon, 4, 0.0f);
    Begin__24WeaponFireStreaming3Part(self);
}
