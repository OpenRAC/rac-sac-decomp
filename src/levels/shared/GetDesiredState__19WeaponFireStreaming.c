/* GetDesiredState__19WeaponFireStreaming -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the firing state while the weapon keeps the configured mode and
 * state; otherwise flags the player and returns the machine's default choice.
 */

/* A C++ bool result, one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct PLAYER {
    char pad_000[0x268];
    unsigned int flags;  /* 0x268 */
    char pad_26C[0x148];
    void *weapon;        /* 0x3B4 */
} PLAYER;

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
extern WeaponFireStreaming *GetDesiredStateDefault__12StateMachine(WeaponStateMachine *machine);

static __inline__ Bool ShouldLeave(WeaponFireStreaming *self, PLAYER *player)
{
    Bool leave = {0};

    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) != self->config->mode
        || player->weapon == 0
        || WEAPON_GetCurrWeapState__FP6PLAYER(player) != self->config->weaponState) {
        leave.value = 1;
    }
    return leave;
}

WeaponFireStreaming *GetDesiredState__19WeaponFireStreaming(WeaponFireStreaming *self)
{
    PLAYER *player = self->machine->player;

    if (ShouldLeave(self, player).value) {
        WeaponFireStreaming *next = GetDesiredStateDefault__12StateMachine(self->machine);

        player->flags |= 1;
        return next;
    }
    return self;
}
