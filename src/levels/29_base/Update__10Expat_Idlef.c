/* Update__10Expat_Idlef -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the idle animation, then runs the general idle state.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Expat_Idle {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} Expat_Idle;

extern void ExpatShared_UpdateIdleAnim__FP4Mobyf(Moby *moby, float blend);
extern void Update__9AlertIdlef(Expat_Idle *self, float dt);

void Update__10Expat_Idlef(Expat_Idle *self, float dt)
{
    ExpatShared_UpdateIdleAnim__FP4Mobyf(self->machine->moby, 0.3f);
    Update__9AlertIdlef(self, dt);
}
