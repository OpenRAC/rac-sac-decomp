/* PostAnimCallback__13WeaponPullOutP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the player holds a weapon and is not in the first-person view, copies
 * the world matrix of the configured hand bone into the weapon moby.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;

typedef struct PLAYER {
    char pad_000[0x3B4];
    MATRIX4 *weapon;     /* 0x3B4, the weapon moby, which starts with its matrix */
} PLAYER;

typedef struct WeaponPullOutConfig {
    char pad_00[0x10];
    unsigned int bone;   /* 0x10 */
} WeaponPullOutConfig;

typedef struct WeaponStateMachine {
    char pad_00[0x10];
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponPullOut {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
    void *vtable;                /* 0x08 */
    WeaponPullOutConfig *config;        /* 0x0C */
} WeaponPullOut;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag, int flag2);

void PostAnimCallback__13WeaponPullOutP4Moby(WeaponPullOut *self, Moby *moby)
{
    PLAYER *player = self->machine->player;

    if (player != 0 && player->weapon != 0 && !FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, self->machine->player->weapon, self->config->bone, 1, 0);
    }
}
