/* GadgetBotCapacitor_StopTarget__FP4MobyUi -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the capacitor's arcs to one of its targets, gives them back to the pool
 * and marks the target as free.
 */

struct Electric_Data;

typedef struct CapacitorState {
    char pad_00[0xC];
    struct Moby *targets[3];            /* 0x0C */
    struct Electric_Data *arcs[3][3];   /* 0x18 */
    float unk_3C[3];                    /* 0x3C */
    char pad_48[0x24];
    int numTargets;                     /* 0x6C */
} CapacitorState;

typedef struct Moby {
    char pad_00[0x58];
    CapacitorState *state;              /* 0x58 */
} Moby;

extern void Electric_Stop__FP13Electric_Data(struct Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(struct Electric_Data *data);

void GadgetBotCapacitor_StopTarget__FP4MobyUi(Moby *moby, unsigned int target)
{
    CapacitorState *state = moby->state;
    unsigned int i;

    state->numTargets--;
    for (i = 0; i < 3; i++) {
        if (state->arcs[target][i]) {
            Electric_Stop__FP13Electric_Data(state->arcs[target][i]);
            Electric_FreePooledData__FP13Electric_Data(state->arcs[target][i]);
        }
    }
    state->unk_3C[target] = 1.0f;
    state->targets[target] = 0;
}
