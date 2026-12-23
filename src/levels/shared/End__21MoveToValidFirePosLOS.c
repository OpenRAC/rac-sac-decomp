/* End__21MoveToValidFirePosLOS -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the enemy controller, if there is one, that this enemy no longer
 * chases its target.
 */

typedef struct Moby Moby;

typedef struct MoveToValidFirePosLOS {
    char pad_00[0x14];
    Moby *controller;               /* 0x14 */
    unsigned char *enemyId;         /* 0x18 */
} MoveToValidFirePosLOS;

extern void EnemyController_StopChase__FP4MobyUi(Moby *controller, unsigned int enemyId);

void End__21MoveToValidFirePosLOS(MoveToValidFirePosLOS *self)
{
    if (self->controller != 0) {
        EnemyController_StopChase__FP4MobyUi(self->controller, *self->enemyId);
    }
}
