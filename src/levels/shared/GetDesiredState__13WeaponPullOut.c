/* GetDesiredState__13WeaponPullOut -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the pull-out state while the weapon keeps the configured mode, its
 * animation plays and the weapon state is 0 or 3; otherwise returns the
 * machine's default choice.
 */

/* A C++ bool result, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct PLAYER {
    char pad_000[0x3B4];
    void *weapon;             /* 0x3B4 */
    char pad_3B8[0x20];
    unsigned int currentAnim; /* 0x3D8 */
} PLAYER;

typedef struct WeaponConfig {
    unsigned int blend;  /* 0x00 */
    unsigned int anim;   /* 0x04 */
    int mode;            /* 0x08 */
    unsigned int next;   /* 0x0C */
} WeaponConfig;

typedef struct WeaponStateMachine {
    char pad_00[0x10];
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponPullOut {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
    void *vtable;                /* 0x08 */
    WeaponConfig *config;        /* 0x0C */
} WeaponPullOut;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(PLAYER *player);
extern WeaponPullOut *GetDesiredStateDefault__12StateMachine(WeaponStateMachine *machine);

WeaponPullOut *GetDesiredState__13WeaponPullOut(WeaponPullOut *self)
{
    PLAYER *player = self->machine->player;
    Bool leave = {0};
    int weaponState = WEAPON_GetCurrWeapState__FP6PLAYER(player);

    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) != self->config->mode
        || player->weapon == 0
        || player->currentAnim != self->config->anim
        || (weaponState != 3 && weaponState != 0)) {
        leave.value = 1;
    }
    if (leave.value) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
