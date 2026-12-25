/* CanActivate__11WeaponPunch -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The punch can start when the player's current weapon mode and weapon state
 * are the ones named by the configuration. The result is kept as a one-byte truth value before it
 * is returned, which the retail code shows as an extra copy.
 */

typedef struct PLAYER PLAYER;
typedef struct PunchConfig PunchConfig;

typedef struct WeaponPunchConfig {
    int weaponMode;                 /* 0x00 */
    int weaponState;                /* 0x04 */
    unsigned int weaponBone;        /* 0x08 */
    unsigned int secondBone;        /* 0x0C */
    int resetWeapon;                /* 0x10 */
    const PunchConfig *punch;       /* 0x14 */
} WeaponPunchConfig;

typedef struct StateContext {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateContext;

typedef struct WeaponPunch {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[0x14];
    const WeaponPunchConfig *config; /* 0x1C */
} WeaponPunch;

/* The one-byte truth value of the original, kept as a single member. */
typedef struct Bool {
    unsigned char value;
} Bool;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);
extern unsigned char WEAPON_GetCurrWeapState__FP6PLAYER(PLAYER *player);

int CanActivate__11WeaponPunch(WeaponPunch *self)
{
    PLAYER *player = self->context->player;
    Bool active;

    active.value = 0;
    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) == self->config->weaponMode) {
        active.value = WEAPON_GetCurrWeapState__FP6PLAYER(player) == self->config->weaponState;
    }
    return active.value;
}
