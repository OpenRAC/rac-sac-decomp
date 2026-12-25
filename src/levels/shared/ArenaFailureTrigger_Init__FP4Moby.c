/* ArenaFailureTrigger_Init__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the trigger's state and ends a challenge that was still running.
 */

typedef struct Moby {
    char pad_00[0x58];
    int *state; /* 0x58 */
} Moby;

extern unsigned char D_L03_00294A9C;

extern void ArenaFailureTrigger_EndChallenge__FP4MobyT0(Moby *self, Moby *challenge);

int ArenaFailureTrigger_Init__FP4Moby(Moby *self)
{
    *self->state = 0;
    if (D_L03_00294A9C) {
        ArenaFailureTrigger_EndChallenge__FP4MobyT0(self, 0);
    }
    return 1;
}
