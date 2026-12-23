/* DamLeak_CanBePlugged__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a leak is running and nothing plugs it yet.
 */

typedef struct LeakState {
    char pad_00[0x18];
    int plug;                       /* 0x18 */
} LeakState;

typedef struct Moby {
    char pad_00[0x58];
    LeakState *state;               /* 0x58 */
} Moby;

extern int DamLeak_IsLeaking__FP4Moby(Moby *self);

typedef struct Bool {
    unsigned char value;
} Bool;

int DamLeak_CanBePlugged__FP4Moby(Moby *self)
{
    LeakState *state = self->state;
    Bool result = {0};

    if (DamLeak_IsLeaking__FP4Moby(self)) {
        result.value = state->plug == 0;
    }
    return result.value;
}
