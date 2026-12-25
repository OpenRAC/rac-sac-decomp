/* GetDesiredState__19StrafeTowardsTarget -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the question for the next state to the strafe controller.
 */

typedef struct StrafeVtbl {
    char pad_00[0x8];
    short offset;                       /* 0x08 */
    struct State *(*getDesiredState)(void *self); /* 0x0C */
} StrafeVtbl;

typedef struct StrafeController {
    char pad_00[0x8];
    const StrafeVtbl *vtbl;             /* 0x08 */
} StrafeController;

typedef struct StrafeTowardsTarget {
    char pad_00[0xC];
    StrafeController *controller;       /* 0x0C */
} StrafeTowardsTarget;

struct State *GetDesiredState__19StrafeTowardsTarget(StrafeTowardsTarget *self)
{
    StrafeController *controller = self->controller;

    return controller->vtbl->getDesiredState((char *)controller + controller->vtbl->offset);
}
