/* CanActivate__10WeaponFire -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The state can start when the current weapon has the configured mode and is
 * in the configured weapon state.
 */

struct PLAYER;

struct WeaponConfig {
    char pad_0[0x8];
    int mode;                  /* 0x8 */
    char pad_C[0x4];
    int weaponState;           /* 0x10 */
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
extern unsigned char WEAPON_GetCurrWeapState__FP6PLAYER(struct PLAYER *player);

/* A C++ bool result, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

int CanActivate__10WeaponFire(struct WeaponState *self)
{
    struct PLAYER *player = self->machine->player;
    Bool canActivate;

    canActivate.value = 0;
    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) == self->config->mode)
        canActivate.value = WEAPON_GetCurrWeapState__FP6PLAYER(player) == self->config->weaponState;
    return canActivate.value;
}
