/* PostAnimCallback__10WeaponIdleP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Outside the first-person view, copies the world matrix of the configured
 * hand bone into the weapon moby.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;

typedef struct PLAYER {
    char pad_000[0x3B4];
    MATRIX4 *weapon;     /* 0x3B4, the weapon moby, which starts with its matrix */
} PLAYER;

typedef struct WeaponIdleConfig {
    char pad_00[0x0C];
    unsigned int bone;   /* 0x0C */
} WeaponIdleConfig;

typedef struct WeaponStateMachine {
    char pad_00[0x10];
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponIdle {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
    void *vtable;                /* 0x08 */
    WeaponIdleConfig *config;        /* 0x0C */
} WeaponIdle;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag, int flag2);

void PostAnimCallback__10WeaponIdleP4Moby(WeaponIdle *self, Moby *moby)
{
    if (!FIRSTPERSON_IsActive__FP6PLAYER(self->machine->player)) {
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, self->machine->player->weapon, self->config->bone, 1, 0);
    }
}
