/* Kingpin_AreNoGuardsLeftBehind__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether no living guard of the Kingpin is in the left-behind mode (2).
 *
 * Adapted from rac-sac-decomp src/levels/10_carnival/Kingpin_GetLivingGuardCount__FP4Moby.c.
 */

typedef struct Moby Moby;

typedef struct KingpinParams {
    char pad_00[8];
    Moby *guardGroup;               /* 0x08: its params list the guards */
} KingpinParams;

typedef struct KingpinState {
    char pad_00[0x98];
    unsigned char guardAlive[1];    /* 0x98: one flag per guard */
} KingpinState;

typedef struct GuardGroupParams {
    Moby *guards[1];                /* 0x00: one per guard */
} GuardGroupParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45: number of guards for the group */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    KingpinState *state;            /* 0x58 */
};

int Kingpin_AreNoGuardsLeftBehind__FP4Moby(Moby *self)
{
    KingpinParams *params = self->params;
    KingpinState *state = self->state;
    unsigned int count = params->guardGroup->mode;
    unsigned int i;

    for (i = 0; i < count; i++) {
        if (state->guardAlive[i] != 0) {
            GuardGroupParams *group = params->guardGroup->params;

            if (group->guards[i]->mode == 2) {
                return 0;
            }
        }
    }
    return 1;
}
