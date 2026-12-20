/* GetDesiredState__16StrafeController -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the strafe controller's check hook whether the sub-state applies;
 * if so returns the sub-state, otherwise the default desired state of
 * the owned state machine.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ENEMYSHARED_PostAnimCallback__FP4Moby.c.
 */

struct StrafeController;
struct StateMachine;

struct StrafeCheckVtbl {
    unsigned char pad_00[16];                             /* 0x00 */
    short offset;                                         /* 0x10 */
    unsigned int (*check)(void *self);                    /* 0x14 */
};

struct StrafeController {
    unsigned char pad_00[4];                              /* 0x00 */
    struct StateMachine *machine;                         /* 0x04 */
    const struct StrafeCheckVtbl *hook;                   /* 0x08 */
};

extern unsigned int GetDesiredStateDefault__12StateMachine(struct StateMachine *self);
extern unsigned int GetDesiredSubState__16StrafeController(struct StrafeController *self);

unsigned int GetDesiredState__16StrafeController(struct StrafeController *self)
{
    const struct StrafeCheckVtbl *hook = self->hook;

    if (hook->check((char *)self + hook->offset)) {
        return GetDesiredSubState__16StrafeController(self);
    }
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
