/* End__18HenchbotGoToTarget -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the chase of the henchbot at its enemy controller, if it has one.
 */

struct Moby;

typedef struct HenchbotGoToTarget {
    char pad_00[0x20];
    struct Moby *controller;    /* 0x20 */
    unsigned int slot;          /* 0x24 */
} HenchbotGoToTarget;

extern void EnemyController_StopChase__FP4MobyUi(struct Moby *controller, unsigned int slot);

void End__18HenchbotGoToTarget(HenchbotGoToTarget *self)
{
    if (self->controller != 0) {
        EnemyController_StopChase__FP4MobyUi(self->controller, self->slot);
    }
}
