/* ArenaMolotovManager_FindAvailableTrigger__FP4MobyPiP11TriggerLink -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the first available trigger and returns its index and link; the index
 * is -1 and the link empty when there is none.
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

typedef struct TriggerLink {
    struct Trigger *trigger;         /* 0x00 */
} TriggerLink;

void ArenaMolotovManager_FindAvailableTrigger__FP4MobyPiP11TriggerLink(Moby *self, int *index, TriggerLink *link)
{
    ManagerParams *params = self->params;
    ManagerState *state = self->state;
    unsigned int i;

    for (i = 0; i < state->count; i++) {
        if (params->triggers[i] == 0) {
            *index = -1;
            link->trigger = 0;
            break;
        }
        if (state->available[i]) {
            *index = i;
            link->trigger = params->triggers[i];
            state->available[i] = 0;
            break;
        }
    }
    if (i >= state->count) {
        *index = -1;
        link->trigger = 0;
    }
}
