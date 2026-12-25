/* CanActivate__19WeaponAkimboPullOut -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The state can start when the current weapon has the configured mode, its
 * model exists and the weapon is being drawn.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;                       /* 0x3B4 */
} PLAYER;

typedef struct WeaponConfig {
    char pad_00[8];
    int mode;                           /* 0x08 */
} WeaponConfig;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                     /* 0x10 */
} StateMachine;

typedef struct WeaponState {
    void *unk_00;
    StateMachine *machine;              /* 0x04 */
    void *unk_08;
    const WeaponConfig *config;         /* 0x0C */
} WeaponState;

extern int WEAPON_GetCurrWeapState__FP6PLAYER(PLAYER *player);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);

int CanActivate__19WeaponAkimboPullOut(WeaponState *self)
{
    int canActivate = 0;
    PLAYER *player = self->machine->player;
    int state = WEAPON_GetCurrWeapState__FP6PLAYER(player);
    int mode = WEAPON_GetCurrWeapMode__FP6PLAYER(player);

    if (mode == self->config->mode && player->weapon != 0 && (state == 3 || state == 0xFD))
        canActivate = 1;
    return canActivate;
}
