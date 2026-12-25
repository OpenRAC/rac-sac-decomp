/* End__11WeaponPunch -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the configuration asks for it, puts the held weapon back in mode 0 if it
 * is still in the punch's mode and that mode is an ordinary one (4 to 0xFD).
 */

typedef struct PunchConfig PunchConfig;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;                   /* 0x3B4 */
} PLAYER;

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

static __inline__ void ResetMode(Moby *moby)
{
    if (moby->mode >= 4) {
        if (moby->mode < 0xFE) {
            moby->mode = 0;
        }
    }
}

void End__11WeaponPunch(WeaponPunch *self)
{
    const WeaponPunchConfig *config = self->config;
    PLAYER *player = self->context->player;

    if (config->resetWeapon) {
        Moby *weapon = player->weapon;

        if (weapon && weapon->mode == config->weaponState) {
            ResetMode(weapon);
        }
    }
}
