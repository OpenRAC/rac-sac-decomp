/* Update__16WeaponVacuumSuckf -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base update, then switches the held weapon from animation 4 to
 * animation 3 once the player's arm plays the configured loop.
 */

typedef struct Moby Moby;

typedef struct ArmAnim {
    char pad_00[8];
    float time;                     /* 0x08 */
} ArmAnim;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;                   /* 0x3B4 */
    char pad_3B8[8];
    ArmAnim *armAnim;               /* 0x3C0 */
    char pad_3C4[0x14];
    unsigned int armAnimId;         /* 0x3D8 */
} PLAYER;

typedef struct VacuumSuckConfig {
    unsigned int anims[2];          /* 0x00 */
    unsigned int loopAnim;          /* 0x08 */
    char pad_0C[8];
    int weaponMode;                 /* 0x14 */
    int weaponPhase;                /* 0x18 */
} VacuumSuckConfig;

typedef struct StateContext {
    char pad_00[0xC];
    unsigned char *finished;        /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateContext;

typedef struct WeaponVacuumSuck {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[4];
    const VacuumSuckConfig *config; /* 0x0C */
} WeaponVacuumSuck;

extern void Update__24WeaponFireStreaming3Partf(WeaponVacuumSuck *self, float dt);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void Update__16WeaponVacuumSuckf(WeaponVacuumSuck *self, float dt)
{
    PLAYER *player = self->context->player;

    Update__24WeaponFireStreaming3Partf(self, dt);
    if (player->armAnimId == self->config->loopAnim && MOBY_GetMobyAnim__FPC4Moby(player->weapon) == 4) {
        MOBY_SnapMobyAnim__FP4MobyUif(player->weapon, 3, player->armAnim->time);
    }
}
