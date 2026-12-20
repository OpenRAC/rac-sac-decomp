/* ENEMYSHARED_ModifyJointsCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the modify-joints callback of an enemy moby to its state
 * machine. The state machine is found through the moby's holder object
 * and that object's vtable accessor.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Delete__t12ApeTFreeList1Z19ApeAnimChannelFloatP19ApeAnimChannelFloat.c.
 */

struct Moby;
struct StateMachine;

struct EnemyHolderVtbl {
    unsigned char pad_00[8];
    short machineOffset;                                  /* 0x08 */
    unsigned char pad_0A[2];                              /* 0x0A */
    void *(*getMachine)(void *holder);                    /* 0x0C */
};

struct EnemyHolder {
    unsigned char pad_00[4];                              /* 0x00 */
    const struct EnemyHolderVtbl *vtbl;                   /* 0x04 */
};

extern void ModifyJointsCallback__12StateMachineP4Moby(struct StateMachine *receiver, struct Moby *moby);

void ENEMYSHARED_ModifyJointsCallback__FP4Moby(struct Moby *moby)
{
    struct EnemyHolder *holder = *(struct EnemyHolder **)((char *)moby + 0x58);
    const struct EnemyHolderVtbl *vtbl = holder->vtbl;
    struct StateMachine *machine;

    machine = (struct StateMachine *)vtbl->getMachine((char *)holder + vtbl->machineOffset);
    ModifyJointsCallback__12StateMachineP4Moby(machine, moby);
}
