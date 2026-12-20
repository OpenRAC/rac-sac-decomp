/* ClankVehicleTorpedo_Term__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the torpedo vehicle moby from its section, then destroys the
 * particle group held in its state block.
 */

struct Moby;
struct PAR_Group;

extern void VehicleSection_RemoveDynamicMoby__FP4Moby(struct Moby *self);
extern void PAR_DestroyGroup__FP9PAR_Group(struct PAR_Group *group);

typedef struct Moby {
    char pad_00[0x58];
    char *state;            /* 0x58 */
} Moby;

void ClankVehicleTorpedo_Term__FP4Moby(Moby *self)
{
    char *state = self->state;

    VehicleSection_RemoveDynamicMoby__FP4Moby((struct Moby *)self);
    PAR_DestroyGroup__FP9PAR_Group((struct PAR_Group *)(state + 0x10));
}
