/* TargetController_GetEntry__FP4MobyUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the target of the index-th used slot of the controller, or null when
 * fewer slots are in use.
 */

typedef struct Moby Moby;

typedef struct TargetEntry {
    Moby *target;               /* 0x00 */
    int unk_04;                 /* 0x04 */
} TargetEntry;

typedef struct TargetControllerState {
    TargetEntry entries[16];    /* 0x00 */
} TargetControllerState;

struct Moby {
    char pad_00[0x58];
    TargetControllerState *state;   /* 0x58 */
};

Moby *TargetController_GetEntry__FP4MobyUi(Moby *self, unsigned int index)
{
    TargetControllerState *state = self->state;
    unsigned int used = 0;
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (state->entries[i].target != 0 && used++ == index) {
            return state->entries[i].target;
        }
    }
    return 0;
}
