/* EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvars -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the attackers around the position of the current target, taken at the
 * eased height of the player.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct PLAYER {
    char pad_000[0x1D4];
    float easedHeight;                      /* 0x1D4 */
} PLAYER;

typedef struct EnemyControllerContent {
    char pad_000[0x18C];
    unsigned int target;                    /* 0x18C */
} EnemyControllerContent;

typedef struct EnemyControllerPvars EnemyControllerPvars;

extern PLAYER *g_pActivePlayer;
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, void *pos);
extern void EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(EnemyControllerContent *self, EnemyControllerPvars *pvars, const VEC4 *pos);

void EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvars(EnemyControllerContent *self, EnemyControllerPvars *pvars)
{
    VEC4 pos;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(self->target, &pos);
    pos.y = g_pActivePlayer->easedHeight;
    EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(self, pvars, &pos);
}
