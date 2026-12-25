/* Update__11WeaponPunchf -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base punch update. When the configuration asks for it, puts the held
 * weapon back in mode 0 (from modes 4 to 0xFD) once the player's animation has
 * reached the time given by the punch configuration.
 */

typedef struct PunchConfig {
    char pad_00[0x24];
    float resetTime;                /* 0x24 */
} PunchConfig;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x150];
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

extern void Update__5Punchf(WeaponPunch *self, float dt);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

static __inline__ void ResetMode(Moby *moby)
{
    if (moby->mode >= 4) {
        if (moby->mode < 0xFE) {
            moby->mode = 0;
        }
    }
}

void Update__11WeaponPunchf(WeaponPunch *self, float dt)
{
    PLAYER *player;

    Update__5Punchf(self, dt);
    player = self->context->player;
    if (self->config->resetWeapon) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= self->config->punch->resetTime) {
            Moby *weapon = player->weapon;

            if (weapon) {
                ResetMode(weapon);
            }
        }
    }
}
