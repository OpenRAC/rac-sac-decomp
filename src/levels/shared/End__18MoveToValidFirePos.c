/* End__18MoveToValidFirePos -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the enemy controller, if there is one, that this enemy no longer
 * chases its target.
 */

typedef struct Moby Moby;

typedef struct MoveToValidFirePos {
    char pad_00[0x18];
    Moby *controller;               /* 0x18 */
    unsigned char *enemyId;         /* 0x1C */
} MoveToValidFirePos;

extern void EnemyController_StopChase__FP4MobyUi(Moby *controller, unsigned int enemyId);

void End__18MoveToValidFirePos(MoveToValidFirePos *self)
{
    if (self->controller != 0) {
        EnemyController_StopChase__FP4MobyUi(self->controller, *self->enemyId);
    }
}
