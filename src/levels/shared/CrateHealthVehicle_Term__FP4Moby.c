/* CrateHealthVehicle_Term__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the common crate content and forgets the power-up.
 */

struct Moby;

typedef struct CrateHealthVehicleState {
    char common_00[0x24];
    struct Moby *powerup;       /* 0x24 */
} CrateHealthVehicleState;

typedef struct Moby {
    char pad_00[0x58];
    CrateHealthVehicleState *state;     /* 0x58 */
} Moby;

extern void CrateShared_Term__FP4MobyP18CrateCommonContent(Moby *self, CrateHealthVehicleState *content);

void CrateHealthVehicle_Term__FP4Moby(Moby *self)
{
    CrateHealthVehicleState *state = self->state;

    CrateShared_Term__FP4MobyP18CrateCommonContent(self, state);
    state->powerup = 0;
}
