/* CanActivate__19WeaponFireStreaming -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the player's weapon is in the mode and in the state that
 * this firing state is configured for.
 */

/* A C++ bool result, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct PLAYER PLAYER;

typedef struct WeaponConfig {
    unsigned int blend;  /* 0x00 */
    unsigned int anim;   /* 0x04 */
    int mode;            /* 0x08 */
    int weaponState;     /* 0x0C */
} WeaponConfig;

typedef struct WeaponStateMachine {
    char pad_00[0x10];
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponFireStreaming {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
    void *vtable;                /* 0x08 */
    WeaponConfig *config;        /* 0x0C */
} WeaponFireStreaming;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(PLAYER *player);

int CanActivate__19WeaponFireStreaming(WeaponFireStreaming *self)
{
    PLAYER *player = self->machine->player;
    Bool active = {0};

    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) == self->config->mode) {
        active.value = WEAPON_GetCurrWeapState__FP6PLAYER(player) == self->config->weaponState;
    }
    return active.value;
}
