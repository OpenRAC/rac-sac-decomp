/* KudzuEye_ReleaseLemonTrigger__FP7Trigger -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds which of the three lemon triggers of the eye is given and marks it as free.
 * As in the original code, the search result is not checked: a trigger that is not found
 * gives -1, and the byte in front of the array is cleared.
 */

typedef struct Trigger Trigger;

typedef struct KudzuEyeParams {
    char pad_00[0x10];
    Trigger *lemonTriggers[3];              /* 0x10 */
} KudzuEyeParams;

typedef struct KudzuEyeState {
    char pad_000[0x1A9];
    unsigned char lemonTriggerUsed[3];      /* 0x1A9 */
} KudzuEyeState;

typedef struct Moby {
    char pad_00[0x54];
    KudzuEyeParams *params;                 /* 0x54 */
    KudzuEyeState *state;                   /* 0x58 */
} Moby;

extern Moby *D_L23_0020C574;

static __inline__ int FindLemonTrigger(KudzuEyeParams *params, Trigger *trigger)
{
    int found = -1;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (params->lemonTriggers[i] == trigger) {
            found = i;
            break;
        }
    }
    return found;
}

void KudzuEye_ReleaseLemonTrigger__FP7Trigger(Trigger *trigger)
{
    KudzuEyeParams *params = D_L23_0020C574->params;
    KudzuEyeState *state = D_L23_0020C574->state;

    state->lemonTriggerUsed[FindLemonTrigger(params, trigger)] = 0;
}
