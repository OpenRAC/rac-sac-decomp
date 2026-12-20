/* Arena5Guard_Update__FP4Mobyf -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the guard's arena state machine with the frame time, then
 * runs the camera fader update for the guard.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaClam_Update__FP4Mobyf.c.
 */

struct Moby;

extern void Update__17ArenaStateMachinef(void *machine, float dt);
extern void CameraFader_Update__FP4Moby(struct Moby *moby);

struct Moby {
    unsigned char pad00[0x58];
    unsigned char *state;       /* 0x58: arena state owner, machine at +0x48 */
};

void Arena5Guard_Update__FP4Mobyf(struct Moby *self, float dt)
{
    Update__17ArenaStateMachinef(self->state + 0x48, dt);
    CameraFader_Update__FP4Moby(self);
}
