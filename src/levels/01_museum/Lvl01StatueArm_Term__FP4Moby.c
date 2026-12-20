/* Lvl01StatueArm_Term__FP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the arm's state from its neighbour list and stops its positional
 * sound when the sound handle is still valid, then clears the handle.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/Level05Elevator_Term__FP4Moby.c.
 */

struct ArmLink {
    struct ArmLink *next_00;            /* 0x00 */
    unsigned char pad_04[0x10];
    struct ArmLink **prev_14;           /* 0x14 */
};

struct ArmState {
    unsigned char pad_00[4];
    struct ArmLink link_04;             /* 0x04 */
    unsigned char pad_1C[0x48];
    unsigned int handle_64;             /* 0x64 */
};

struct Moby {
    unsigned char pad_00[0x58];
    struct ArmState *state_58;          /* 0x58 */
};

extern unsigned int G_invalidSoundHandle;
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);

void Lvl01StatueArm_Term__FP4Moby(struct Moby *self)
{
    struct ArmState *state;
    struct ArmLink *link;

    state = self->state_58;
    link = &state->link_04;
    if (link->prev_14 != 0) {
        *link->prev_14 = link->next_00;
        if (link->next_00 != 0) {
            link->next_00->prev_14 = link->prev_14;
        }
        link->prev_14 = 0;
    }
    if (SOUND_IsHandleValid__FUi(state->handle_64)) {
        SOUND_StopPositionalSound__FUib(state->handle_64, 1);
        state->handle_64 = G_invalidSoundHandle;
    }
}
