/* ExplosiveBee_Term__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the bee's particle groups, stops its sound and releases its
 * firecracker trail, if one is attached.
 */

struct PAR_Group;

typedef struct ExplosiveBeeState {
    char pad_00[0x64];
    unsigned int sound;       /* 0x64 */
    char groupA[0x1C];        /* 0x68: PAR_Group */
    char groupB[0x1C];        /* 0x84: PAR_Group */
    void *trail;              /* 0xA0 */
} ExplosiveBeeState;

typedef struct Moby {
    char pad_00[0x58];
    ExplosiveBeeState *state; /* 0x58 */
} Moby;

extern void PAR_DestroyGroup__FP9PAR_Group(struct PAR_Group *group);
extern void MOBY_StopSound__FUi(unsigned int sound);
extern void FIRECRACKER_ReleaseTrail__FP28FIRECRACKER_SortedTrailActor(void *trail);

void ExplosiveBee_Term__FP4Moby(Moby *self)
{
    ExplosiveBeeState *state;

    state = self->state;
    PAR_DestroyGroup__FP9PAR_Group((struct PAR_Group *)state->groupA);
    PAR_DestroyGroup__FP9PAR_Group((struct PAR_Group *)state->groupB);
    MOBY_StopSound__FUi(state->sound);
    if (state->trail != 0) {
        FIRECRACKER_ReleaseTrail__FP28FIRECRACKER_SortedTrailActor(state->trail);
        state->trail = 0;
    }
}
