/* GetDesiredState__11WeaponCatch -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the state until the catch animation is over or the weapon model is
 * gone, then asks the state machine for its default choice.
 */

struct Moby;
struct WeaponConfig;

struct PLAYER {
    char pad_0[0x3B4];
    struct Moby *weapon;           /* 0x3B4 */
};

struct StateMachine {
    char pad_0[0x10];
    struct PLAYER *player;     /* 0x10 */
};

struct WeaponState {
    char pad_0[0x4];
    struct StateMachine *machine; /* 0x4 */
    char pad_8[0x4];
    struct WeaponConfig *config;  /* 0xC */
};

extern int SECANIM_IsAnimDone__FP6PLAYER(struct PLAYER *player);
extern struct WeaponState *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct WeaponState *GetDesiredState__11WeaponCatch(struct WeaponState *self)
{
    if (SECANIM_IsAnimDone__FP6PLAYER(self->machine->player) || self->machine->player->weapon == 0)
        return GetDesiredStateDefault__12StateMachine(self->machine);
    return self;
}
