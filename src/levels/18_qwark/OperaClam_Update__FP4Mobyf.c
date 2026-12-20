/* OperaClam_Update__FP4Mobyf -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the clam's state machine with the frame time, then damages
 * the breakables around the opera controller with zero time.
 */

struct Moby;

extern void Update__12StateMachinef(void *machine, float dt);
extern void OperaController_DamageBreakables__FP4Mobyf(struct Moby *moby, float dt);

struct Moby {
    unsigned char pad00[0x58];
    unsigned char *state;       /* 0x58: state machine owner, machine at +0x38 */
};

void OperaClam_Update__FP4Mobyf(struct Moby *self, float dt)
{
    Update__12StateMachinef(self->state + 0x38, dt);
    OperaController_DamageBreakables__FP4Mobyf(self, 0.0f);
}
