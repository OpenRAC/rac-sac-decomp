/* OperaLemur_Update__FP4Mobyf -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the lemur's state machine with the frame time, then applies
 * breakable damage for this object at a unit step.
 */

struct StateMachine;
struct Moby;

extern void Update__12StateMachinef(struct StateMachine *machine, float dt);
extern void OperaController_DamageBreakables__FP4Mobyf(struct Moby *moby, float dt);

struct Moby {
    char pad_00[0x58];
    char *f_58;                     /* 0x58 state machine block, machine at +0x38 */
};

void OperaLemur_Update__FP4Mobyf(struct Moby *self, float dt)
{
    Update__12StateMachinef((struct StateMachine *)(self->f_58 + 0x38), dt);
    OperaController_DamageBreakables__FP4Mobyf(self, 1.0f);
}
