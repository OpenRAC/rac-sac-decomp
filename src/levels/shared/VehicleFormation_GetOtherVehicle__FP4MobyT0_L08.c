/* VehicleFormation_GetOtherVehicle__FP4MobyT0 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first vehicle of a formation that is not the given one, or null.
 */

typedef struct FormationSlot {
    struct Moby *vehicle;           /* 0x00 */
    int side;                       /* 0x04 */
} FormationSlot;

typedef struct FormationState {
    FormationSlot slots[3];         /* 0x00 */
    int count;                      /* 0x18 */
} FormationState;

typedef struct Moby {
    char pad_00[0x58];
    FormationState *state;          /* 0x58 */
} Moby;

Moby *VehicleFormation_GetOtherVehicle__FP4MobyT0(Moby *self, Moby *vehicle)
{
    FormationState *state = self->state;
    int i;

    for (i = 0; i < state->count; i++) {
        if (state->slots[i].vehicle != vehicle)
            return state->slots[i].vehicle;
    }
    return 0;
}
