/* PostAnimCallback__10WeaponFireP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Outside first person, attaches the weapon model to the configured bone.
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
};

struct WeaponConfig {
    char pad_0[0x14];
    unsigned int bone;         /* 0x14 */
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

void PostAnimCallback__10WeaponFireP4Moby(struct WeaponState *self, struct Moby *moby)
{
    if (FIRSTPERSON_IsActive__FP6PLAYER(self->machine->player) == 0)
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(
            moby, &self->machine->player->weapon->matrix, self->config->bone, 1, 0);
}
