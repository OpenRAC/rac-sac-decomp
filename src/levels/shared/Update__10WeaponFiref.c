/* Update__10WeaponFiref -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the right arm animation enabled and starts the state again while the
 * weapon is still in the configured weapon state.
 */

struct PLAYER;

struct WeaponConfig {
    char pad_0[0x10];
    int weaponState;           /* 0x10 */
    char pad_14[0x4];
    int matchWeapon;           /* 0x18 */
};

struct StateMachine {
    char pad_0[0x10];
    struct PLAYER *player;     /* 0x10 */
};

struct WeaponState;

struct StateVTable {
    char pad_0[0x20];
    short restartOffset;       /* 0x20 */
    short restartIndex;        /* 0x22 */
    void (*restart)(void *self); /* 0x24 */
};

struct WeaponState {
    char pad_0[0x4];
    struct StateMachine *machine; /* 0x4 */
    struct StateVTable *vtable; /* 0x8 */
    struct WeaponConfig *config;  /* 0xC */
};

extern void SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(struct PLAYER *player);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(struct PLAYER *player);

void Update__10WeaponFiref(struct WeaponState *self, float deltaTime)
{
    struct PLAYER *player = self->machine->player;

    SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(player);
    if (self->config->matchWeapon && WEAPON_GetCurrWeapState__FP6PLAYER(player) == self->config->weaponState)
        self->vtable->restart((char *)self + self->vtable->restartOffset);
}
