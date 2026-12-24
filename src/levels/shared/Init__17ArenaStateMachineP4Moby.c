/* Init__17ArenaStateMachineP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the enemy the state machine drives and initializes its two embedded members.
 */

struct Moby;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct MobyMover {
    int unk_00;
} MobyMover;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    struct Moby *moby;              /* 0x10 */
    SlowMotion slowMotion;          /* 0x14 */
    MobyMover mover;                /* 0x28 */
} ArenaStateMachine;

extern void func_L03_155800(SlowMotion *self);
extern void func_L03_155828(MobyMover *self);

void Init__17ArenaStateMachineP4Moby(ArenaStateMachine *self, struct Moby *moby)
{
    self->moby = moby;
    func_L03_155800(&self->slowMotion);
    func_L03_155828(&self->mover);
}
