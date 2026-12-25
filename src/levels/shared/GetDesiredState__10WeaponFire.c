/* GetDesiredState__10WeaponFire -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the state while the weapon, its mode and its model are the
 * configured ones; otherwise asks the state machine for its default choice
 * and starts this state again when that is the answer.
 * The flag that decides this is reduced to a byte before it is tested.
 */

struct Moby;

struct PLAYER {
    char pad_0[0x3B4];
    struct Moby *weapon;           /* 0x3B4 */
    char pad_3B8[0x20];
    int weaponId;                  /* 0x3D8 */
};

struct WeaponConfig {
    char pad_0[0x4];
    int weaponId;              /* 0x4 */
    int mode;                  /* 0x8 */
};

struct StateMachine {
    char pad_0[0x10];
    struct PLAYER *player;     /* 0x10 */
};

struct WeaponState;

struct StateVTable {
    char pad_0[0x20];
    short restartOffset;       /* 0x20 */
    short restartIndex;        /* 0x22 */
    void (*restart)(void *self); /* 0x24 */
};

struct WeaponState {
    char pad_0[0x4];
    struct StateMachine *machine; /* 0x4 */
    struct StateVTable *vtable; /* 0x8 */
    struct WeaponConfig *config;  /* 0xC */
};

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(struct PLAYER *player);
extern struct WeaponState *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct WeaponState *GetDesiredState__10WeaponFire(struct WeaponState *self)
{
    struct PLAYER *player = self->machine->player;
    int done = 0;

    if (WEAPON_GetCurrWeapMode__FP6PLAYER(player) != self->config->mode || player->weapon == 0
        || player->weaponId != self->config->weaponId)
        done = 1;
    if ((unsigned char)done) {
        struct WeaponState *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next == self)
            self->vtable->restart((char *)self + self->vtable->restartOffset);
        return next;
    }
    return self;
}
