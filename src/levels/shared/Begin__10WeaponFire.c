/* Begin__10WeaponFire -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the firing animation on the right arm and, when configured, resets
 * the mode of the weapon model.
 */

struct Moby {
    char pad_0[0x45];
    unsigned char mode;        /* 0x45 */
};

struct PLAYER {
    char pad_0[0x268];
    unsigned int animFlags;        /* 0x268 */
    char pad_26C[0x148];
    struct Moby *weapon;           /* 0x3B4 */
};

struct WeaponConfig {
    unsigned int animFlags;    /* 0x0 */
    unsigned int weaponId;     /* 0x4 */
    char pad_8[0x4];
    unsigned int anim;         /* 0xC */
    char pad_10[0x8];
    int unk_18;                /* 0x18 */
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

extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(
    struct PLAYER *player, unsigned int weaponId, unsigned int anim, unsigned int flags, float start, float blend);

static __inline__ void ResetMode(struct Moby *moby)
{
    if (moby != 0 && moby->mode >= 4 && moby->mode < 0xFE)
        moby->mode = 0;
}

void Begin__10WeaponFire(struct WeaponState *self)
{
    struct PLAYER *player = self->machine->player;

    SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(
        player, self->config->weaponId, self->config->anim, self->config->animFlags, 0.0f, 0.1f);
    player->animFlags |= 1;
    if (self->config->unk_18)
        ResetMode(player->weapon);
}
