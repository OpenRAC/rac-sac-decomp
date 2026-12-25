/* Init__11WeaponPunchPC17WeaponPunchConfigP5StateT2 -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the weapon punch configuration and initialises the base punch with the
 * punch configuration it points to.
 */

typedef struct PLAYER PLAYER;
typedef struct State State;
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

extern void Init__5PunchPC11PunchConfigP5StateT2(WeaponPunch *self, const PunchConfig *config, State *first, State *second);

void Init__11WeaponPunchPC17WeaponPunchConfigP5StateT2(WeaponPunch *self, const WeaponPunchConfig *config, State *first, State *second)
{
    self->config = config;
    Init__5PunchPC11PunchConfigP5StateT2(self, config->punch, first, second);
}
