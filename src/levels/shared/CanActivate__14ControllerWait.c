/* CanActivate__14ControllerWait -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this wait is the running state and its chase reports status 2 or 3.
 */

typedef struct Controller {
    char pad_00[0x4];
    struct ControllerWait *active; /* 0x04 */
} Controller;

typedef struct ControllerWait {
    char pad_00[0x4];
    Controller *controller; /* 0x04 */
    char pad_08[0x4];
    struct Moby *enemy; /* 0x0C */
    const unsigned char *attack; /* 0x10 */
} ControllerWait;

extern int EnemyController_UpdateChase__FP4MobyUi(struct Moby *moby, unsigned int attack);

int CanActivate__14ControllerWait(ControllerWait *self)
{
    if (self->controller->active == self) {
        int status = EnemyController_UpdateChase__FP4MobyUi(self->enemy, *self->attack);

        return status == 2 || status == 3;
    }
    return 0;
}
