/* Begin__16WeaponFireNoAnim -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the mode of the weapon model when the configuration asks for it.
 */

struct Moby {
    char pad_0[0x45];
    unsigned char mode;        /* 0x45 */
};

struct PLAYER {
    char pad_0[0x3B4];
    struct Moby *weapon;           /* 0x3B4 */
};

struct WeaponConfig {
    char pad_0[0x18];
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

static __inline__ void ResetMode(struct Moby *moby)
{
    if (moby != 0 && moby->mode >= 4 && moby->mode < 0xFE)
        moby->mode = 0;
}

void Begin__16WeaponFireNoAnim(struct WeaponState *self)
{
    struct PLAYER *player = self->machine->player;

    if (self->config->unk_18)
        ResetMode(player->weapon);
}
