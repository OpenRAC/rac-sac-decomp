/* CanActivate__16WeaponVacuumSuck -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The vacuum can start when the current weapon mode is the configured one and the
 * held weapon is in the configured phase. The result is kept as a one-byte truth value before it
 * is returned, which the retail code shows as an extra copy.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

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

/* The one-byte truth value of the original, kept as a single member. */
typedef struct Bool {
    unsigned char value;
} Bool;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);

int CanActivate__16WeaponVacuumSuck(WeaponVacuumSuck *self)
{
    PLAYER *player = self->context->player;
    Bool active;

    active.value = 0;
    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) == self->config->weaponMode) {
        if (player->weapon) {
            active.value = player->weapon->phase == self->config->weaponPhase;
        }
    }
    return active.value;
}
