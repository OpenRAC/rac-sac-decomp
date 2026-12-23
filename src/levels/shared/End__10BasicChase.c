/* End__10BasicChase -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the enemy controller, if there is one, that this enemy no longer
 * chases its target.
 */

typedef struct Moby Moby;

typedef struct BasicChase {
    char pad_00[0x1C];
    Moby *controller;               /* 0x1C */
    unsigned char *enemyId;         /* 0x20 */
} BasicChase;

extern void EnemyController_StopChase__FP4MobyUi(Moby *controller, unsigned int enemyId);

void End__10BasicChase(BasicChase *self)
{
    if (self->controller != 0) {
        EnemyController_StopChase__FP4MobyUi(self->controller, *self->enemyId);
    }
}
