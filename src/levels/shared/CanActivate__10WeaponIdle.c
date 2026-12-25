/* CanActivate__10WeaponIdle -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the player holds a weapon in the configured mode and is not
 * in weapon state 2.
 */

/* A C++ bool result, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct PLAYER {
    char pad_000[0x368];
    int weaponState;     /* 0x368 */
    char pad_36C[0x48];
    void *weapon;        /* 0x3B4 */
} PLAYER;

typedef struct WeaponConfig {
    unsigned int blend;  /* 0x00 */
    unsigned int anim;   /* 0x04 */
    int mode;            /* 0x08 */
    unsigned int bone;   /* 0x0C */
} WeaponConfig;

typedef struct WeaponStateMachine {
    char pad_00[0x10];
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponIdle {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
    void *vtable;                /* 0x08 */
    WeaponConfig *config;        /* 0x0C */
} WeaponIdle;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);

int CanActivate__10WeaponIdle(WeaponIdle *self)
{
    PLAYER *player = self->machine->player;
    Bool active = {0};

    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) == self->config->mode && player->weapon != 0) {
        active.value = player->weaponState != 2;
    }
    return active.value;
}
