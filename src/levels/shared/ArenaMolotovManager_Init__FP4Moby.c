/* ArenaMolotovManager_Init__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the triggers of the manager, resets each of them and marks it as
 * available; the remaining places are marked as not available.
 */

struct Trigger;

typedef struct ManagerParams {
    struct Trigger *triggers[5];     /* 0x00 */
} ManagerParams;

typedef struct ManagerState {
    unsigned char available[5];      /* 0x00 */
    unsigned int count;              /* 0x08 */
} ManagerState;

typedef struct Moby {
    char pad_00[0x54];
    ManagerParams *params;           /* 0x54 */
    ManagerState *state;             /* 0x58 */
} Moby;

extern void ArenaMolotovManager_ResetTrigger__FP7Trigger(struct Trigger *trigger);

int ArenaMolotovManager_Init__FP4Moby(Moby *self)
{
    ManagerState *state = self->state;
    ManagerParams *params = self->params;
    unsigned int i;

    for (state->count = 0; state->count < 5 && params->triggers[state->count] != 0; state->count++) {
        state->available[state->count] = 1;
        ArenaMolotovManager_ResetTrigger__FP7Trigger(params->triggers[state->count]);
    }
    for (i = state->count; i < 5; i++)
        state->available[i] = 0;
    return 1;
}
