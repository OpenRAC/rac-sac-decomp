/* GetDesiredState__19WeaponAkimboPullOut -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the state while the weapon, its mode and its model are the
 * configured ones and the weapon state is 0 or 3; otherwise asks the state
 * machine for its default choice.
 * The flag that decides this is reduced to a byte before it is tested.
 */

struct Moby;

struct PLAYER {
    char pad_0[0x3B4];
    struct Moby *weapon;           /* 0x3B4 */
    char pad_3B8[0x20];
    int weaponId;                  /* 0x3D8 */
};

struct WeaponConfig {
    char pad_0[0x4];
    int weaponId;              /* 0x4 */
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
extern unsigned char WEAPON_GetCurrWeapState__FP6PLAYER(struct PLAYER *player);
extern struct WeaponState *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct WeaponState *GetDesiredState__19WeaponAkimboPullOut(struct WeaponState *self)
{
    struct PLAYER *player = self->machine->player;
    int done = 0;
    int weaponState = WEAPON_GetCurrWeapState__FP6PLAYER(player);

    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) != self->config->mode || player->weapon == 0
        || player->weaponId != self->config->weaponId || (weaponState != 3 && weaponState != 0))
        done = 1;
    if ((unsigned char)done)
        return GetDesiredStateDefault__12StateMachine(self->machine);
    return self;
}
