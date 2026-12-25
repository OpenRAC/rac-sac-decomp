/* KudzuEye_GetLemonTrigger__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reserves the first free lemon trigger of the kudzu eye and returns it, or 0
 * when all three are taken.
 */

struct Trigger;

typedef struct KudzuEyeParams {
    char pad_00[0x10];
    struct Trigger *lemonTriggers[3]; /* 0x10 */
} KudzuEyeParams;

typedef struct KudzuEyeState {
    char pad_000[0x1A9];
    unsigned char lemonTriggerUsed[3]; /* 0x1A9 */
} KudzuEyeState;

typedef struct Moby {
    char pad_00[0x54];
    KudzuEyeParams *params; /* 0x54 */
    KudzuEyeState *state; /* 0x58 */
} Moby;

extern Moby *D_L23_0020C574;

struct Trigger *KudzuEye_GetLemonTrigger__Fv(void)
{
    KudzuEyeState *state = D_L23_0020C574->state;
    unsigned int i;

    for (i = 0; i < 3; i++) {
        if (!state->lemonTriggerUsed[i]) {
            state->lemonTriggerUsed[i] = 1;
            return D_L23_0020C574->params->lemonTriggers[i];
        }
    }
    return 0;
}
