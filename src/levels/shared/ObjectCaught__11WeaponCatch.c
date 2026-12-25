/* ObjectCaught__11WeaponCatch -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the catch animation has reached the moment at which the
 * weapon is in the hand.
 */

struct PLAYER;

struct WeaponConfig {
    char pad_0[0xC];
    float catchTime;           /* 0xC */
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

extern float SECANIM_GetAnimTime__FPC6PLAYER(const struct PLAYER *player);

int ObjectCaught__11WeaponCatch(struct WeaponState *self)
{
    return SECANIM_GetAnimTime__FPC6PLAYER(self->machine->player) >= self->config->catchTime;
}
