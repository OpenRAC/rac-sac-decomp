/* RobotNinja_Spawn__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the ninja with its enemy controller; in mode 4 it also sets a moby flag.
 */

typedef struct {
    char pad_000[0x2D0];
    unsigned char controllerSlot;   /* 0x2D0 */
} NinjaState;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
} NinjaParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x0E];
    NinjaParams *params;            /* 0x54 */
    NinjaState *state;              /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;             /* 0x64 */
};

extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, void *navigate, float radius, float height);

void RobotNinja_Spawn__FP4Moby(Moby *self)
{
    NinjaParams *params = self->params;
    NinjaState *state = self->state;

    state->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, self, (void *)params, 0.25f, 0.5f);
    if (self->mode == 4) {
        self->flags |= 0x20;
    }
}
