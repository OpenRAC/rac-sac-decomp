/* CanActivate__24WeaponFireStreaming3Part -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the player holds a weapon that is in the mode and in the
 * state this firing state is configured for.
 */

/* A C++ bool result, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct PLAYER {
    char pad_000[0x3B4];
    void *weapon;        /* 0x3B4 */
} PLAYER;

typedef struct WeaponFireStreaming3PartConfig {
    unsigned int blend;       /* 0x00 */
    unsigned int startAnim;   /* 0x04 */
    unsigned int startNext;   /* 0x08 */
    unsigned int endAnim;     /* 0x0C */
    unsigned int endNext;     /* 0x10 */
    int mode;                 /* 0x14 */
    int weaponState;          /* 0x18 */
} WeaponFireStreaming3PartConfig;

typedef struct WeaponStateMachine {
    char pad_00[0x10];
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponFireStreaming3Part {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
    void *vtable;                /* 0x08 */
    WeaponFireStreaming3PartConfig *config;        /* 0x0C */
} WeaponFireStreaming3Part;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(PLAYER *player);

int CanActivate__24WeaponFireStreaming3Part(WeaponFireStreaming3Part *self)
{
    PLAYER *player = self->machine->player;
    Bool active = {0};

    if (player->weapon != 0 && WEAPON_GetCurrWeapMode__FP6PLAYER(player) == self->config->mode) {
        active.value = WEAPON_GetCurrWeapState__FP6PLAYER(player) == self->config->weaponState;
    }
    return active.value;
}
