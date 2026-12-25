/* PostAnimCallback__19WeaponAkimboPullOutP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Outside first person, attaches both weapon models to their hand bones.
 */

struct MATRIX4 {
    float element[4][4];
};

struct Moby {
    struct MATRIX4 matrix;     /* 0x00 */
};

struct PLAYER {
    char pad_0[0x3B4];
    struct Moby *weapon;           /* 0x3B4 */
    struct Moby *secondWeapon;     /* 0x3B8 */
};

struct WeaponConfig {
    char pad_0[0x10];
    unsigned int bone;         /* 0x10 */
    unsigned int secondBone;   /* 0x14 */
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

extern int FIRSTPERSON_IsActive__FP6PLAYER(struct PLAYER *player);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(
    struct Moby *moby, struct MATRIX4 *matrix, unsigned int bone, int flag, int absolute);

void PostAnimCallback__19WeaponAkimboPullOutP4Moby(struct WeaponState *self, struct Moby *moby)
{
    struct PLAYER *player = self->machine->player;

    if (FIRSTPERSON_IsActive__FP6PLAYER(player) == 0) {
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &player->weapon->matrix, self->config->bone, 1, 0);
        if (player->secondWeapon != 0)
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(
                moby, &player->secondWeapon->matrix, self->config->secondBone, 1, 0);
    }
}
