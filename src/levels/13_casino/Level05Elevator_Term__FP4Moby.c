/* Level05Elevator_Term__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the object from its neighbour list and stops its positional sound
 * when the sound handle is still valid.
 *
 * Adapted from rac-sac-decomp src/levels/18_qwark/OperaDamQwark_Term__FP4Moby.c.
 */

struct ElevState {
    struct ElevState *next_00;          /* 0x00 */
    unsigned char pad_04[0x10];
    struct ElevState **prev_14;         /* 0x14 */
    unsigned char pad_18[4];
    unsigned int handle_1C;             /* 0x1C */
};

struct Object {
    unsigned char pad_00[0x58];
    struct ElevState *state_58;         /* 0x58 */
};

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);

void Level05Elevator_Term__FP4Moby(struct Object *object)
{
    struct ElevState *state;

    state = object->state_58;
    if (state->prev_14 != 0) {
        *state->prev_14 = state->next_00;
        if (state->next_00 != 0) {
            state->next_00->prev_14 = state->prev_14;
        }
        state->prev_14 = 0;
    }
    if (SOUND_IsHandleValid__FUi(state->handle_1C)) {
        SOUND_StopPositionalSound__FUib(state->handle_1C, 1);
    }
}
