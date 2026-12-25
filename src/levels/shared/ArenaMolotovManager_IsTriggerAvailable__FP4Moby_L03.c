/* ArenaMolotovManager_IsTriggerAvailable__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether any trigger of the manager is available.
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

int ArenaMolotovManager_IsTriggerAvailable__FP4Moby(Moby *self)
{
    ManagerState *state = self->state;
    unsigned int i;

    for (i = 0; i < state->count; i++) {
        if (state->available[i])
            return 1;
    }
    return 0;
}
