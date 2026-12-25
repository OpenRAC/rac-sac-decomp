/* CanActivate__16WeaponAkimboIdle -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The state can start when the current weapon has the configured mode, its
 * model exists and the player is not in weapon action 2.
 */

struct Moby;

struct PLAYER {
    char pad_0[0x368];
    int weaponAction;              /* 0x368 */
    char pad_36C[0x48];
    struct Moby *weapon;           /* 0x3B4 */
};

struct WeaponConfig {
    char pad_0[0x8];
    int mode;                  /* 0x8 */
};

struct StateMachine {
    char pad_0[0x10];
    struct PLAYER *player;     /* 0x10 */
};

struct WeaponState {
    char pad_0[0x4];
    struct StateMachine *machine; /* 0x4 */
    char pad_8[0x4];
    struct WeaponConfig *config;  /* 0xC */
};

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(struct PLAYER *player);

/* A C++ bool result, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

int CanActivate__16WeaponAkimboIdle(struct WeaponState *self)
{
    struct PLAYER *player = self->machine->player;
    Bool canActivate;

    canActivate.value = 0;
    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) == self->config->mode && player->weapon != 0)
        canActivate.value = player->weaponAction != 2;
    return canActivate.value;
}
